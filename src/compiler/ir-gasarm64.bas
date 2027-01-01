''
'' IR interface for emitting AArch64 (ARM64) assembly, for the GNU assembler or clang
''
'' -gen gas64 selects this backend when the CPU is aarch64 (ir-gas64.bas is for x86_64 only).
''
'' - Every procedure is collected first as a list of machine instructions (A64INS) with
''   virtual registers, and is written out in _emitProcEnd(): then the live range of every
''   virtual register is known, a linear scan gives it a real register (or a stack slot),
''   and the size of the stack frame is known too.
''
'' - An instruction is a template text, for example "add %0x, %1x, %2x":
''     %0x %0w %0d %0s %0q      operand 0..3 as X, W, D, S or Q register
''     %I  the immediate        %S  the symbol name      %M  the memory operand
''     %N  the symbol name as part of another name
''     %C  the condition        %L  internal label
''   One template is one machine instruction: it reads all its operands before it writes
''   operand 0. So the result can share a register with an operand that ends there.
''
'' - Variables always live in memory, registers only hold the values of expressions.
''
'' - Values smaller than 64 bits are kept in the W register with the upper 32 bits zero,
''   8 and 16 bit ones are sign/zero extended to 32 bits, boolean is 0 or 1.
''
'' Registers:
''   x0-x7, v0-v7     arguments/results, only used around calls
''   x8               address of a big structure result
''   x9-x13, v16-v28  values that don't live across a call
''   x19-x28, v8-v15  values that live across a call (saved by the prolog)
''   x14-x16, v29-v31 loading/storing of spilled values, block copies
''   x17              offsets that don't fit into an instruction
''   x18              belongs to the platform, never used
''
'' Stack frame (x29 = frame pointer):
''   x29+16...        arguments passed on the stack
''   x29+0            saved x29, x30
''   x29-n            variables, temporary structures, spilled values
''                    saved x19-x28, v8-v15
''   sp+0...          arguments on the stack for the called procedures
''
'' Windows: the saved registers are stored before the last "sub sp", and a procedure with
'' variable arguments stores x0-x7 at x29+16, directly below the arguments on the stack.
'' So va_list is only a pointer. In these procedures no argument is passed in v registers.
''

#include once "fb.bi"
#include once "fbint.bi"
#include once "ir.bi"
#include once "rtl.bi"
#include once "flist.bi"
#include once "hash.bi"
#include once "lex.bi"
#include once "ir-private.bi"
#include once "crt/string.bi"

'' physical registers as operands of an instruction
const PREG      = &h40000000
const PREG_ZR   = PREG + 31
const PREG_FP   = PREG + 29
const NOREG     = -1

enum
	CLS_INT = 0
	CLS_FP
end enum

enum
	INS_DEF     = &h01  '' operand 0 is written
	INS_RW      = &h02  '' operand 0 is read and written
	INS_KEEP    = &h04  '' must not be removed, even if the result is unused
	INS_CALL    = &h08  '' changes all registers that aren't saved by the called procedure
	INS_MOV     = &h10  '' copies operand 1 to 0, same class and size
end enum

enum
	OP_TEXT = 0         '' template
	OP_MOVI             '' operand 0 = immediate
	OP_LEA              '' operand 0 = address of the memory operand
	OP_BR               '' conditional branch
	OP_LABEL
	OP_RAW              '' inline asm etc., text in ctx.txt()
end enum

enum
	MEM_NONE = 0
	MEM_FRAME           '' x29 + ofs
	MEM_REG             '' operand 3 + ofs
	MEM_SP              '' sp + ofs (outgoing arguments)
end enum

enum
	CC_EQ = 0, CC_NE, CC_HS, CC_LO, CC_MI, CC_PL, CC_VS, CC_VC
	CC_HI, CC_LS, CC_GE, CC_LT, CC_GT, CC_LE
	CC_CBZ, CC_CBNZ
end enum

type A64MEM
	kind        as integer
	breg        as integer
	ofs         as longint
end type

type A64INS
	op          as long
	flags       as long
	tmpl        as const zstring ptr
	r(0 to 3)   as long
	cond        as long
	memkind     as long
	size        as long                 '' size of the access/immediate in bytes
	label       as long                 '' internal label, 0 = use sym
	imm         as longint
	sym         as const zstring ptr
end type

type A64VREG
	rclass         as long
	first       as long
	last        as long
	reads       as long
	phys        as long                 '' number of the real register, or -1
	slot        as longint              '' stack slot, if spilled
end type

'' what an IRVREG of type REG is
type A64RMAP
	reg         as long                 '' virtual register
	ismem       as long                 '' it's a structure in the stack frame instead
	ofs         as longint
	dtype       as integer
end type

type A64TEXT
	p           as ubyte ptr
	length      as integer
	size        as integer
end type

type A64ARGSTATE
	ngrn        as integer              '' next x register
	nsrn        as integer              '' next v register
	stk         as longint              '' bytes on stack
	nofp        as integer              '' windows, variable arguments: no v registers, no HFAs
end type

enum
	ARG_GR = 0
	ARG_FR
	ARG_STACK
	ARG_SPLIT                           '' 16 byte structure in x7 and on the stack
end enum

type A64ARGLOC
	kind        as integer
	reg         as integer
	count       as integer              '' number of registers
	elemsize    as integer              '' ARG_FR: 4 or 8
	ofs         as longint              '' ARG_STACK
	size        as longint              '' size of the value
	isudt       as integer
	isref       as integer              '' structure passed as pointer to a copy
end type

type A64CTX
	body        as A64TEXT
	foot        as A64TEXT
	section     as string
	darwin      as integer
	win         as integer
	refptrs     as TSTRSET              '' windows: external variables used by this module
	labelcount  as integer

	'' current procedure
	inproc      as integer
	naked       as integer
	hasasm      as integer
	frame       as longint              '' bytes used below x29 at the moment
	framemax    as longint
	outmax      as longint              '' bytes for outgoing arguments
	framesize   as longint              '' final size, sp = x29 - framesize
	far         as integer              '' procedure too big for the range of b.cond
	scopelevel  as integer
	vararg      as A64ARGSTATE
	home        as integer              '' windows: x0-x7 are saved at x29+16
	vargr       as longint              '' end of the saved x0-x7
	varvr       as longint              '' end of the saved v0-v7

	'' debug info
	lnum        as integer
	filenum     as integer
	lastfile    as string
	filecount   as integer
end type

declare sub _emitVarIniEnd( byval sym as FBSYMBOL ptr )
declare function hLoad( byval v as IRVREG ptr ) as integer
declare function hLoadWide( byval v as IRVREG ptr ) as integer

dim shared as A64CTX ctx
dim shared as A64INS ptr insTB
dim shared as integer insCount, insMax
dim shared as A64VREG ptr vregTB
dim shared as integer vregCount, vregMax
dim shared as A64RMAP ptr rmapTB
dim shared as integer rmapMax
redim shared as string txtTB(0 to 15)
dim shared as integer txtCount
redim shared as longint scopeTB(0 to 63)
redim shared as string fileTB(0 to 15)

dim shared as const zstring ptr condTB(0 to 13) = _
{ _
	@"eq", @"ne", @"hs", @"lo", @"mi", @"pl", @"vs", @"vc", _
	@"hi", @"ls", @"ge", @"lt", @"gt", @"le" _
}

'' registers that can hold values, across calls and not
dim shared as byte intTempTB(0 to 4) = { 9, 10, 11, 12, 13 }
dim shared as byte fpTempTB(0 to 12) = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28 }

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' text output
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hPutMem( byref t as A64TEXT, byval s as const any ptr, byval length as integer )
	if( t.length + length > t.size ) then
		t.size = (t.length + length) * 2 + 65536
		t.p = reallocate( t.p, t.size )
	end if
	memcpy( t.p + t.length, s, length )
	t.length += length
end sub

private sub hPutZ( byref t as A64TEXT, byval s as const zstring ptr )
	hPutMem( t, s, len( *s ) )
end sub

private sub hPut( byref t as A64TEXT, byref s as string )
	hPutMem( t, strptr( s ), len( s ) )
end sub

'' A procedure or variable with the name of a register ("x1", "S2") must be quoted
private function hIsRegName( byval s as const zstring ptr ) as integer
	dim as integer c = s[0][0] or 32
	dim as integer d = s[0][1]
	if( (d >= asc( "0" )) and (d <= asc( "9" )) ) then
		select case( c )
		case asc( "b" ), asc( "d" ), asc( "h" ), asc( "p" ), asc( "q" ), asc( "s" ), _
		     asc( "v" ), asc( "w" ), asc( "x" ), asc( "z" )
			if( s[0][2] = 0 ) then
				return TRUE
			end if
			return (s[0][2] >= asc( "0" )) andalso (s[0][2] <= asc( "9" )) andalso (s[0][3] = 0)
		end select
		return FALSE
	end if
	if( len( *s ) > 4 ) then
		return FALSE
	end if
	select case( lcase( *s ) )
	case "sp", "wsp", "lr", "fp", "xzr", "wzr", "ip0", "ip1", "pc", "xr"
		function = TRUE
	case else
		function = FALSE
	end select
end function

private sub hPutSym( byref t as A64TEXT, byval s as const zstring ptr )
	if( hIsRegName( s ) ) then
		hPut( t, """" + *s + """" )
	else
		hPutZ( t, s )
	end if
end sub

'' hEscape() ends octal escapes with "", two strings side by side. The assembler of LLVM doesn't
'' accept that; always 3 digits are fine too: \12"" => \012
private function hAscii( byval s as const zstring ptr ) as string
	dim as string res
	dim as integer i = 0, n = 0
	if( s = NULL ) then
		return ""
	end if
	var length = len( *s )
	var p = cptr( const ubyte ptr, s )
	res = space( length * 2 )
	while( i < length )
		if( p[i] = asc( "\" ) ) then
			dim as integer digits = 0
			while( (digits < 3) and (p[i+1+digits] >= asc( "0" )) and (p[i+1+digits] <= asc( "7" )) )
				digits += 1
			wend
			res[n] = asc( "\" )
			n += 1
			i += 1
			if( digits = 0 ) then
				res[n] = p[i]
				n += 1
				i += 1
			else
				for j as integer = digits to 2
					res[n] = asc( "0" )
					n += 1
				next
				for j as integer = 1 to digits
					res[n] = p[i]
					n += 1
					i += 1
				next
			end if
		elseif( (p[i] = asc( """" )) and (p[i+1] = asc( """" )) ) then
			i += 2
		else
			res[n] = p[i]
			n += 1
			i += 1
		end if
	wend
	function = left( res, n )
end function

private sub hFreeText( byref t as A64TEXT )
	deallocate( t.p )
	t.p = NULL
	t.length = 0
	t.size = 0
end sub

'' line of the current procedure
private sub hBody( byref s as string )
	hPut( ctx.body, !"\t" + s + !"\n" )
end sub

'' line of the data part
private sub hFoot( byref s as string )
	hPut( ctx.foot, s + !"\n" )
end sub

private sub hSection( byref section as string )
	if( ctx.section = section ) then
		exit sub
	end if
	ctx.section = section
	if( ctx.darwin ) then
		select case( section )
		case ".data"
			hFoot( ".section __DATA,__data" )
		case ".rodata"
			hFoot( ".section __TEXT,__const" )
		case ".init_array"
			hFoot( ".section __DATA,__mod_init_func,mod_init_funcs" )
		case ".fini_array"
			hFoot( ".section __DATA,__mod_term_func,mod_term_funcs" )
		case else
			hFoot( ".section __DATA," + mid( section, 2 ) )
		end select
	elseif( ctx.win ) then
		if( section = ".rodata" ) then
			hFoot( $".section .rdata,""dr""" )
		elseif( (left( section, 6 ) = ".ctors") or (left( section, 6 ) = ".dtors") ) then
			hFoot( ".section " + section + $",""dw""" )
		elseif( section = "." + FB_INFOSEC_NAME ) then
			'' "n": the linker leaves it out
			hFoot( ".section " + section + $",""n""" )
		else
			hFoot( ".section " + section )
		end if
	elseif( left( section, 11 ) = ".init_array" ) then
		hFoot( ".section " + section + ",""aw"",%init_array" )
	elseif( left( section, 11 ) = ".fini_array" ) then
		hFoot( ".section " + section + ",""aw"",%fini_array" )
	else
		hFoot( ".section " + section )
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' instruction list
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hNewReg( byval rclass as integer ) as integer
	if( vregCount >= vregMax ) then
		vregMax = vregMax * 2 + 1024
		vregTB = reallocate( vregTB, vregMax * sizeof( A64VREG ) )
	end if
	with( vregTB[vregCount] )
		.rclass = rclass
		.first = -1
		.last = -1
		.reads = 0
		.phys = -1
		.slot = 0
	end with
	function = vregCount
	vregCount += 1
end function

'' (the pointer is only valid until the next hIns())
private function hIns _
	( _
		byval tmpl as const zstring ptr, _
		byval flags as integer = 0, _
		byval r0 as integer = NOREG, _
		byval r1 as integer = NOREG, _
		byval r2 as integer = NOREG, _
		byval r3 as integer = NOREG _
	) as A64INS ptr

	if( insCount >= insMax ) then
		insMax = insMax * 2 + 1024
		insTB = reallocate( insTB, insMax * sizeof( A64INS ) )
	end if

	var i = @insTB[insCount]
	insCount += 1

	i->op = OP_TEXT
	i->flags = flags
	i->tmpl = tmpl
	i->r(0) = r0
	i->r(1) = r1
	i->r(2) = r2
	i->r(3) = r3
	i->cond = 0
	i->memkind = MEM_NONE
	i->size = 8
	i->label = 0
	i->imm = 0
	i->sym = NULL

	function = i
end function

'' new integer/fp value = tmpl( a, b, c )
private function hInt _
	( _
		byval tmpl as const zstring ptr, _
		byval a as integer = NOREG, _
		byval b as integer = NOREG, _
		byval c as integer = NOREG _
	) as integer
	var r = hNewReg( CLS_INT )
	hIns( tmpl, INS_DEF, r, a, b, c )
	function = r
end function

private function hFp _
	( _
		byval tmpl as const zstring ptr, _
		byval a as integer = NOREG, _
		byval b as integer = NOREG, _
		byval c as integer = NOREG _
	) as integer
	var r = hNewReg( CLS_FP )
	hIns( tmpl, INS_DEF, r, a, b, c )
	function = r
end function

private function hIntImm _
	( _
		byval tmpl as const zstring ptr, _
		byval a as integer, _
		byval imm as longint _
	) as integer
	var r = hNewReg( CLS_INT )
	hIns( tmpl, INS_DEF, r, a )->imm = imm
	function = r
end function

private function hIntCond( byval tmpl as const zstring ptr, byval cond as integer, byval a as integer = NOREG, byval b as integer = NOREG ) as integer
	var r = hNewReg( CLS_INT )
	hIns( tmpl, INS_DEF, r, a, b )->cond = cond
	function = r
end function

private sub hMovImm( byval r as integer, byval value as longint, byval size as integer )
	var i = hIns( NULL, INS_DEF, r )
	i->op = OP_MOVI
	i->imm = value
	i->size = size
end sub

private function hNewLabel( ) as integer
	ctx.labelcount += 1
	function = ctx.labelcount
end function

private sub hEmitLabelNum( byval label as integer )
	var i = hIns( NULL, INS_KEEP )
	i->op = OP_LABEL
	i->label = label
end sub

private sub hBranch( byval cond as integer, byval label as integer, byval sym as FBSYMBOL ptr, byval r as integer = NOREG, byval size as integer = 8 )
	var i = hIns( NULL, INS_KEEP, NOREG, r )
	i->op = OP_BR
	i->cond = cond
	i->label = label
	i->size = size
	if( sym ) then
		i->sym = symbGetMangledName( sym )
	end if
end sub

private sub hJump( byval label as integer, byval sym as FBSYMBOL ptr )
	dim as A64INS ptr i = any
	if( sym ) then
		i = hIns( @"b %S", INS_KEEP )
		i->sym = symbGetMangledName( sym )
	else
		i = hIns( @"b %L", INS_KEEP )
		i->label = label
	end if
end sub

private sub hAlloca( byref ofs as longint, byval size as longint )
	ctx.frame += (size + 7) and (not 7ll)
	if( ctx.frame > ctx.framemax ) then
		ctx.framemax = ctx.frame
	end if
	ofs = -ctx.frame
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' types
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hIsFp( byval dtype as integer ) as integer
	function = (typeGetClass( dtype ) = FB_DATACLASS_FPOINT)
end function

private function hIsBool( byval dtype as integer ) as integer
	function = (typeGetDtAndPtrOnly( dtype ) = FB_DATATYPE_BOOLEAN)
end function

private function hIsSigned( byval dtype as integer ) as integer
	if( hIsBool( dtype ) or typeIsPtr( dtype ) ) then
		return FALSE
	end if
	function = typeIsSigned( dtype )
end function

'' always in memory?
private function hIsMemType( byval dtype as integer ) as integer
	select case( typeGetDtAndPtrOnly( dtype ) )
	case FB_DATATYPE_STRUCT, FB_DATATYPE_STRING, FB_DATATYPE_FIXSTR, FB_DATATYPE_VA_LIST
		function = TRUE
	case else
		function = FALSE
	end select
end function

private function hCountFloats _
	( _
		byval sym as FBSYMBOL ptr, _
		byref elemsize as integer _
	) as integer

	'' number of SINGLE or DOUBLE elements of a structure that consists only of them, otherwise -1
	dim as integer count = 0

	var fld = symbUdtGetFirstField( sym )
	while( fld )
		dim as integer n = any
		var dtype = typeGetDtAndPtrOnly( symbGetType( fld ) )

		if( symbIsRef( fld ) or symbFieldIsBitfield( fld ) ) then
			return -1
		end if

		select case( dtype )
		case FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE
			var size = typeGetSize( dtype )
			if( (elemsize <> 0) and (elemsize <> size) ) then
				return -1
			end if
			elemsize = size
			n = 1
		case FB_DATATYPE_STRUCT
			n = hCountFloats( fld->subtype, elemsize )
			if( n < 0 ) then
				return -1
			end if
		case else
			return -1
		end select

		if( symbGetArrayDimensions( fld ) > 0 ) then
			var elements = symbGetArrayElements( fld )
			if( elements > 4 ) then
				return -1
			end if
			n *= elements
		end if

		if( symbGetUDTIsUnion( sym ) or symbGetIsUnionField( fld ) ) then
			if( n > count ) then count = n
		else
			count += n
		end if

		fld = symbUdtGetNextField( fld )
	wend

	function = count
end function

'' "homogeneous floating-point aggregate": 1..4 SINGLEs or DOUBLEs, they are passed in v registers
private function hGetHFA( byval sym as FBSYMBOL ptr, byref elemsize as integer ) as integer
	elemsize = 0
	if( (sym = NULL) orelse (sym->lgt > 32) ) then
		return 0
	end if
	if( symbIsStruct( sym ) = FALSE ) then
		return 0
	end if
	var count = clngint( sym->lgt )
	if( hCountFloats( sym, elemsize ) <= 0 ) then
		return 0
	end if
	count \= elemsize
	if( (count < 1) or (count > 4) or (count * elemsize <> sym->lgt) ) then
		return 0
	end if
	function = count
end function

'' Used by symb-struct.bas: can this trivial structure be returned in registers?
function irGasArm64IsReturnedInRegs( byval sym as FBSYMBOL ptr ) as integer
	dim as integer elemsize = any
	function = (sym->lgt <= 16) orelse (hGetHFA( sym, elemsize ) > 0)
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' operands
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hSetReg( byval v as IRVREG ptr, byval r as integer )
	if( v->reg >= rmapMax ) then
		rmapMax = v->reg * 2 + 1024
		rmapTB = reallocate( rmapTB, rmapMax * sizeof( A64RMAP ) )
	end if
	with( rmapTB[v->reg] )
		.reg = r
		.ismem = FALSE
		.dtype = v->dtype
	end with
end sub

private sub hSetRegMem( byval v as IRVREG ptr, byval ofs as longint )
	hSetReg( v, NOREG )
	with( rmapTB[v->reg] )
		.ismem = TRUE
		.ofs = ofs
	end with
end sub

private function hIsGlobalVar( byval sym as FBSYMBOL ptr ) as integer
	function = (symbGetAttrib( sym ) and _
		(FB_SYMBATTRIB_COMMON or FB_SYMBATTRIB_PUBLIC or _
		 FB_SYMBATTRIB_EXTERN or FB_SYMBATTRIB_STATIC or _
		 FB_SYMBATTRIB_SHARED)) <> 0
end function

'' Can the symbol be in another module or library? Then its address is loaded from the GOT.
private function hIsExternal( byval sym as FBSYMBOL ptr ) as integer
	if( symbIsLabel( sym ) ) then
		function = FALSE
	elseif( ctx.win ) then
		'' Procedures of DLLs are called through a stub in the import library. Only variables
		'' can be too far away, and an IMPORT variable already is the pointer in the import table.
		function = symbIsVar( sym ) andalso (symbIsExtern( sym ) and (symbIsImport( sym ) = FALSE))
	elseif( symbIsProc( sym ) ) then
		function = not symbIsPrivate( sym )
	else
		function = (symbGetAttrib( sym ) and _
			(FB_SYMBATTRIB_COMMON or FB_SYMBATTRIB_PUBLIC or FB_SYMBATTRIB_EXTERN)) <> 0
	end if
end function

private sub hLoadAddr( byval r as integer, byval sym as FBSYMBOL ptr, byval ofs as longint )
	var s = symbGetMangledName( sym )
	if( hIsExternal( sym ) ) then
		if( ctx.darwin ) then
			hIns( @"adrp %0x, %S@GOTPAGE", INS_DEF, r )->sym = s
			hIns( @"ldr %0x, [%0x, %S@GOTPAGEOFF]", INS_RW, r )->sym = s
		elseif( ctx.win ) then
			'' pointer like the one gcc and clang use, the linker can fill it with an address in a DLL
			strsetAdd( @ctx.refptrs, *s, 0 )
			hIns( @"adrp %0x, .refptr.%N", INS_DEF, r )->sym = s
			hIns( @"ldr %0x, [%0x, :lo12:.refptr.%N]", INS_RW, r )->sym = s
		else
			hIns( @"adrp %0x, :got:%S", INS_DEF, r )->sym = s
			hIns( @"ldr %0x, [%0x, :got_lo12:%S]", INS_RW, r )->sym = s
		end if
	else
		if( ctx.darwin ) then
			hIns( @"adrp %0x, %S@PAGE", INS_DEF, r )->sym = s
			hIns( @"add %0x, %0x, %S@PAGEOFF", INS_RW, r )->sym = s
		else
			hIns( @"adrp %0x, %S", INS_DEF, r )->sym = s
			hIns( @"add %0x, %0x, :lo12:%S", INS_RW, r )->sym = s
		end if
	end if
	if( ofs <> 0 ) then
		var i = hIns( NULL, INS_DEF, r, NOREG, NOREG, r )
		i->op = OP_LEA
		i->memkind = MEM_REG
		i->imm = ofs
	end if
end sub

private function hSymAddr( byval sym as FBSYMBOL ptr, byval ofs as longint ) as integer
	var r = hNewReg( CLS_INT )
	hLoadAddr( r, sym, ofs )
	function = r
end function

private function hConstReg( byval value as longint, byval size as integer ) as integer
	var r = hNewReg( CLS_INT )
	hMovImm( r, value, size )
	function = r
end function

private sub hSetMem( byval i as A64INS ptr, byref m as A64MEM, byval ofs as longint, byval size as integer )
	i->memkind = m.kind
	i->r(3) = m.breg
	i->imm = m.ofs + ofs
	i->size = size
end sub

private function hFrameMem( byval ofs as longint ) as A64MEM
	dim as A64MEM m
	m.kind = MEM_FRAME
	m.breg = NOREG
	m.ofs = ofs
	function = m
end function

private function hRegMem( byval r as integer, byval ofs as longint = 0 ) as A64MEM
	dim as A64MEM m
	m.kind = MEM_REG
	m.breg = r
	m.ofs = ofs
	function = m
end function

private function hSpMem( byval ofs as longint ) as A64MEM
	dim as A64MEM m
	m.kind = MEM_SP
	m.breg = NOREG
	m.ofs = ofs
	function = m
end function

'' memory that a vreg stands for
private function hGetMem( byval v as IRVREG ptr ) as A64MEM
	select case as const( v->typ )
	case IR_VREGTYPE_VAR, IR_VREGTYPE_IDX, IR_VREGTYPE_PTR
		if( v->sym = NULL ) then
			if( v->vidx ) then
				return hRegMem( hLoadWide( v->vidx ), v->ofs )
			end if
			'' absolute address
			return hRegMem( hConstReg( v->ofs, 8 ) )
		end if

		if( hIsGlobalVar( v->sym ) ) then
			var breg = hSymAddr( v->sym, 0 )
			if( v->vidx ) then
				breg = hInt( @"add %0x, %1x, %2x", breg, hLoadWide( v->vidx ) )
			end if
			return hRegMem( breg, v->ofs )
		end if

		if( v->vidx ) then
			return hRegMem( hInt( @"add %0x, x29, %1x", hLoadWide( v->vidx ) ), v->ofs )
		end if
		return hFrameMem( v->ofs )

	case IR_VREGTYPE_REG
		with( rmapTB[v->reg] )
			if( .ismem ) then
				return hFrameMem( .ofs )
			end if

			'' value in a register whose memory is needed
			dim as longint ofs = any
			hAlloca( ofs, 8 )
			var m = hFrameMem( ofs )
			if( hIsFp( .dtype ) ) then
				if( typeGetSize( .dtype ) = 4 ) then
					hSetMem( hIns( @"str %1s, %M", INS_KEEP, NOREG, .reg ), m, 0, 4 )
				else
					hSetMem( hIns( @"str %1d, %M", INS_KEEP, NOREG, .reg ), m, 0, 8 )
				end if
			else
				hSetMem( hIns( @"str %1x, %M", INS_KEEP, NOREG, .reg ), m, 0, 8 )
			end if
			return m
		end with

	case IR_VREGTYPE_OFS
		return hRegMem( hSymAddr( v->sym, 0 ), v->ofs )

	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
	end select
end function

private sub hLea( byval r as integer, byref m as A64MEM )
	var i = hIns( NULL, INS_DEF, r )
	i->op = OP_LEA
	hSetMem( i, m, 0, 8 )
end sub

private function hMemAddr( byref m as A64MEM ) as integer
	if( (m.kind = MEM_REG) and (m.ofs = 0) ) then
		return m.breg
	end if
	var r = hNewReg( CLS_INT )
	hLea( r, m )
	function = r
end function

'' load from memory; wide: extend integers to 64 bits
private sub hLoadMemTo _
	( _
		byval r as integer, _
		byref m as A64MEM, _
		byval dtype as integer, _
		byval wide as integer, _
		byval ofs as longint = 0 _
	)

	dim as const zstring ptr t = any
	dim as integer size = typeGetSize( dtype )

	if( hIsFp( dtype ) ) then
		t = iif( size = 4, @"ldr %0s, %M", @"ldr %0d, %M" )
	else
		var issgn = hIsSigned( dtype )
		select case( size )
		case 1
			if( issgn ) then
				t = iif( wide, @"ldrsb %0x, %M", @"ldrsb %0w, %M" )
			else
				t = @"ldrb %0w, %M"
			end if
		case 2
			if( issgn ) then
				t = iif( wide, @"ldrsh %0x, %M", @"ldrsh %0w, %M" )
			else
				t = @"ldrh %0w, %M"
			end if
		case 4
			t = iif( issgn and wide, @"ldrsw %0x, %M", @"ldr %0w, %M" )
		case else
			t = @"ldr %0x, %M"
			size = 8
		end select
	end if

	hSetMem( hIns( t, INS_DEF, r ), m, ofs, size )
end sub

private function hLoadMem _
	( _
		byref m as A64MEM, _
		byval dtype as integer, _
		byval wide as integer, _
		byval ofs as longint = 0 _
	) as integer
	var r = hNewReg( iif( hIsFp( dtype ), CLS_FP, CLS_INT ) )
	hLoadMemTo( r, m, dtype, wide, ofs )
	function = r
end function

private sub hStoreMem( byval r as integer, byref m as A64MEM, byval dtype as integer, byval ofs as longint = 0 )
	dim as const zstring ptr t = any
	dim as integer size = typeGetSize( dtype )
	if( hIsFp( dtype ) ) then
		t = iif( size = 4, @"str %1s, %M", @"str %1d, %M" )
	else
		select case( size )
		case 1 : t = @"strb %1w, %M"
		case 2 : t = @"strh %1w, %M"
		case 4 : t = @"str %1w, %M"
		case else
			t = @"str %1x, %M"
			size = 8
		end select
	end if
	hSetMem( hIns( t, INS_KEEP, NOREG, r ), m, ofs, size )
end sub

'' bring an integer value into the form that the dtype needs (see the top of this file)
private function hNormalize( byval r as integer, byval dtype as integer, byval srcsize as integer ) as integer
	var issgn = hIsSigned( dtype )
	select case( typeGetSize( dtype ) )
	case 1
		function = hInt( iif( issgn, @"sxtb %0w, %1w", @"uxtb %0w, %1w" ), r )
	case 2
		function = hInt( iif( issgn, @"sxth %0w, %1w", @"uxth %0w, %1w" ), r )
	case 4
		if( srcsize = 8 ) then
			function = hInt( @"mov %0w, %1w", r )
		else
			function = r
		end if
	case else
		function = r
	end select
end function

'' extend to 64 bits
private function hWiden( byval r as integer, byval dtype as integer ) as integer
	if( (typeGetSize( dtype ) < 8) and hIsSigned( dtype ) ) then
		function = hInt( @"sxtw %0x, %1w", r )
	else
		function = r
	end if
end function

private function hImmValue( byval v as IRVREG ptr ) as longint
	var value = v->value.i
	if( hIsBool( v->dtype ) ) then
		return iif( value, 1, 0 )
	end if
	select case( typeGetSize( v->dtype ) )
	case 1
		function = iif( hIsSigned( v->dtype ), clngint( cbyte( value and &hFF ) ), value and &hFFll )
	case 2
		function = iif( hIsSigned( v->dtype ), clngint( cshort( value and &hFFFF ) ), value and &hFFFFll )
	case 4
		if( hIsSigned( v->dtype ) ) then
			function = *cptr( long ptr, @value )
		else
			function = *cptr( ulong ptr, @value )
		end if
	case else
		function = value
	end select
end function

private function hIsIntImm( byval v as IRVREG ptr ) as integer
	function = (v->typ = IR_VREGTYPE_IMM) andalso (hIsFp( v->dtype ) = FALSE)
end function

'' can fmov have it as immediate? +/- n/16 * 2^r, n = 16..31, r = -3..4
private function hIsFmovImm( byval value as double ) as integer
	var bits = *cptr( ulongint ptr, @value )
	if( bits and &h0000FFFFFFFFFFFFull ) then
		return FALSE
	end if
	var e = cint( (bits shr 52) and &h7FF ) - 1023
	function = (e >= -3) and (e <= 4)
end function

private function hLoadFpImm( byval value as double, byval dtype as integer ) as integer
	var r = hNewReg( CLS_FP )
	if( typeGetSize( dtype ) = 4 ) then
		dim as single s = value
		var bits = *cptr( ulong ptr, @s )
		if( bits = 0 ) then
			hIns( @"fmov %0s, wzr", INS_DEF, r )
		else
			hIns( @"fmov %0s, %1w", INS_DEF, r, hConstReg( bits, 4 ) )
		end if
	else
		var bits = *cptr( longint ptr, @value )
		if( bits = 0 ) then
			hIns( @"fmov %0d, xzr", INS_DEF, r )
		elseif( hIsFmovImm( value ) ) then
			static as string s
			if( txtCount > ubound( txtTB ) ) then
				redim preserve txtTB(0 to txtCount * 2 + 1)
			end if
			s = str( value )
			if( instr( s, "." ) = 0 ) then
				s += ".0"
			end if
			txtTB(txtCount) = s
			var i = hIns( @"fmov %0d, #%T", INS_DEF, r )
			i->imm = txtCount
			txtCount += 1
		else
			hIns( @"fmov %0d, %1x", INS_DEF, r, hConstReg( bits, 8 ) )
		end if
	end if
	function = r
end function

'' value of a vreg, in the form of its dtype
private function hLoadEx( byval v as IRVREG ptr, byval wide as integer ) as integer
	select case as const( v->typ )
	case IR_VREGTYPE_IMM
		if( hIsFp( v->dtype ) ) then
			return hLoadFpImm( v->value.f, v->dtype )
		end if
		return hConstReg( hImmValue( v ), iif( wide or (typeGetSize( v->dtype ) = 8), 8, 4 ) )

	case IR_VREGTYPE_OFS
		return hSymAddr( v->sym, v->ofs )

	case IR_VREGTYPE_REG
		with( rmapTB[v->reg] )
			if( .ismem ) then
				return hLoadMem( hFrameMem( .ofs ), v->dtype, wide )
			end if
			var r = .reg
			if( hIsFp( v->dtype ) ) then
				return r
			end if
			var size = typeGetSize( v->dtype )
			var regsize = typeGetSize( .dtype )
			if( size = 8 ) then
				if( regsize < 8 ) then
					r = hWiden( r, .dtype )
				end if
				return r
			end if
			if( (size <> regsize) or ((size < 4) and (hIsSigned( v->dtype ) <> hIsSigned( .dtype ))) ) then
				r = hNormalize( r, v->dtype, regsize )
			end if
			if( wide ) then
				r = hWiden( r, v->dtype )
			end if
			return r
		end with

	case else
		return hLoadMem( hGetMem( v ), v->dtype, wide )
	end select
end function

private function hLoad( byval v as IRVREG ptr ) as integer
	function = hLoadEx( v, FALSE )
end function

private function hLoadWide( byval v as IRVREG ptr ) as integer
	function = hLoadEx( v, TRUE )
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' memory blocks
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hCallName( byval s as const zstring ptr )
	hIns( @"bl %S", INS_CALL or INS_KEEP )->sym = s
end sub

'' name of a C function
private function hCName( byval s as const zstring ptr ) as const zstring ptr
	'' all names used are literals "_name"
	function = iif( env.underscoreprefix, s, s + 1 )
end function

private sub hMovTo( byval phys as integer, byval r as integer )
	hIns( @"mov %0x, %1x", INS_DEF or INS_MOV or INS_KEEP, phys, r )
end sub

const MAXINLINECOPY = 128

private sub hCopy( byref dst as A64MEM, byref src as A64MEM, byval bytes as longint )
	if( bytes <= 0 ) then
		exit sub
	end if

	if( bytes > MAXINLINECOPY ) then
		var d = hMemAddr( dst )
		var s = hMemAddr( src )
		hMovTo( PREG + 0, d )
		hMovTo( PREG + 1, s )
		hMovImm( PREG + 2, bytes, 8 )
		insTB[insCount-1].flags or= INS_KEEP
		hCallName( hCName( @"_memmove" ) )
		exit sub
	end if

	dim as longint ofs = 0
	while( bytes >= 16 )
		hSetMem( hIns( @"ldr q30, %M", INS_KEEP ), src, ofs, 16 )
		hSetMem( hIns( @"str q30, %M", INS_KEEP ), dst, ofs, 16 )
		ofs += 16
		bytes -= 16
	wend
	if( bytes >= 8 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_LONGINT, FALSE, ofs ), dst, FB_DATATYPE_LONGINT, ofs )
		ofs += 8
		bytes -= 8
	end if
	if( bytes >= 4 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_ULONG, FALSE, ofs ), dst, FB_DATATYPE_ULONG, ofs )
		ofs += 4
		bytes -= 4
	end if
	if( bytes >= 2 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_USHORT, FALSE, ofs ), dst, FB_DATATYPE_USHORT, ofs )
		ofs += 2
		bytes -= 2
	end if
	if( bytes >= 1 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_UBYTE, FALSE, ofs ), dst, FB_DATATYPE_UBYTE, ofs )
	end if
end sub

private sub hFill( byref dst as A64MEM, byval bytes as longint, byval fillchar as integer )
	dim as longint ofs = 0
	dim as integer r = PREG_ZR

	fillchar and= 255
	if( bytes >= 16 ) then
		hIns( @"movi v30.16b, #%I", INS_KEEP )->imm = fillchar
	end if
	if( (fillchar <> 0) and ((bytes and 15) <> 0) ) then
		r = hConstReg( cunsg( fillchar ) * &h0101010101010101ull, 8 )
	end if

	while( bytes >= 16 )
		hSetMem( hIns( @"str q30, %M", INS_KEEP ), dst, ofs, 16 )
		ofs += 16
		bytes -= 16
	wend
	if( bytes >= 8 ) then
		hStoreMem( r, dst, FB_DATATYPE_LONGINT, ofs )
		ofs += 8
		bytes -= 8
	end if
	if( bytes >= 4 ) then
		hStoreMem( r, dst, FB_DATATYPE_ULONG, ofs )
		ofs += 4
		bytes -= 4
	end if
	if( bytes >= 2 ) then
		hStoreMem( r, dst, FB_DATATYPE_USHORT, ofs )
		ofs += 2
		bytes -= 2
	end if
	if( bytes >= 1 ) then
		hStoreMem( r, dst, FB_DATATYPE_UBYTE, ofs )
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' arguments (AAPCS64, and the differences of Apple)
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hClassifyArg _
	( _
		byref l as A64ARGLOC, _
		byref st as A64ARGSTATE, _
		byval dtype as integer, _
		byval subtype as FBSYMBOL ptr, _
		byval isvararg as integer _
	)

	dim as integer align = 8

	l.isudt = hIsMemType( dtype )
	l.kind = ARG_GR
	l.reg = 0
	l.count = 1
	l.elemsize = 0
	l.ofs = 0
	l.isref = FALSE

	if( l.isudt ) then
		if( typeGetDtAndPtrOnly( dtype ) = FB_DATATYPE_VA_LIST ) then
			l.size = 32
		else
			l.size = symbCalcLen( dtype, subtype )
		end if
		l.kind = ARG_GR
		if( typeGetDtAndPtrOnly( dtype ) = FB_DATATYPE_STRUCT ) then
			var n = iif( st.nofp, 0, hGetHFA( subtype, l.elemsize ) )
			if( n > 0 ) then
				l.kind = ARG_FR
				l.count = n
			end if
			align = subtype->udt.natalign
		end if
		if( l.kind = ARG_GR ) then
			if( l.size > 16 ) then
				l.isref = TRUE
				align = 8
			else
				l.count = (l.size + 7) \ 8
			end if
		end if
	else
		l.size = typeGetSize( dtype )
		align = l.size
		if( hIsFp( dtype ) and (st.nofp = FALSE) ) then
			l.kind = ARG_FR
			l.elemsize = l.size
		end if
	end if

	'' Apple: the unnamed arguments are always on the stack
	if( (isvararg and ctx.darwin) = FALSE ) then
		if( l.kind = ARG_FR ) then
			if( st.nsrn + l.count <= 8 ) then
				l.reg = st.nsrn
				st.nsrn += l.count
				exit sub
			end if
			st.nsrn = 8
		else
			if( st.ngrn + l.count <= 8 ) then
				l.reg = st.ngrn
				st.ngrn += l.count
				exit sub
			end if
			if( st.nofp and (st.ngrn = 7) ) then
				l.kind = ARG_SPLIT
				l.reg = 7
				st.ngrn = 8
				st.stk = 8
				exit sub
			end if
			st.ngrn = 8
		end if
	end if

	l.kind = ARG_STACK
	var size = iif( l.isref, 8ll, l.size )
	if( ctx.darwin and (isvararg = FALSE) and ((l.isudt = FALSE) or (l.elemsize > 0)) ) then
		'' Apple: numbers and structures of floats aren't padded to 8 bytes, other structures are
		if( align < 1 ) then align = 1
		if( align > 8 ) then align = 8
	else
		align = 8
		size = (size + 7) and (not 7ll)
	end if
	st.stk = (st.stk + align - 1) and (not clngint( align - 1 ))
	l.ofs = st.stk
	st.stk += size
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' conversions
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

'' convert the value r from one dtype to another
private function hConvert( byval r as integer, byval sdtype as integer, byval ddtype as integer ) as integer
	var ssize = typeGetSize( sdtype )
	var dsize = typeGetSize( ddtype )

	'' bool := any, 0/1 := zero/non-zero
	if( hIsBool( ddtype ) ) then
		if( hIsBool( sdtype ) ) then
			return r
		end if
		if( hIsFp( sdtype ) ) then
			hIns( iif( ssize = 4, @"fcmp %1s, #0.0", @"fcmp %1d, #0.0" ), INS_KEEP, NOREG, r )
		else
			hIns( iif( ssize = 8, @"cmp %1x, #0", @"cmp %1w, #0" ), INS_KEEP, NOREG, r )
		end if
		return hIntCond( @"cset %0w, %C", CC_NE )
	end if

	'' any := bool, 0/-1 := 0/1
	if( hIsBool( sdtype ) ) then
		r = hInt( @"neg %0w, %1w", r )
		sdtype = FB_DATATYPE_LONG
		ssize = 4
	end if

	if( hIsFp( ddtype ) ) then
		if( hIsFp( sdtype ) ) then
			if( ssize = dsize ) then
				return r
			end if
			return hFp( iif( dsize = 4, @"fcvt %0s, %1d", @"fcvt %0d, %1s" ), r )
		end if
		if( hIsSigned( sdtype ) or (ssize < 4) ) then
			if( ssize = 8 ) then
				return hFp( iif( dsize = 4, @"scvtf %0s, %1x", @"scvtf %0d, %1x" ), r )
			end if
			return hFp( iif( dsize = 4, @"scvtf %0s, %1w", @"scvtf %0d, %1w" ), r )
		end if
		if( ssize = 8 ) then
			return hFp( iif( dsize = 4, @"ucvtf %0s, %1x", @"ucvtf %0d, %1x" ), r )
		end if
		return hFp( iif( dsize = 4, @"ucvtf %0s, %1w", @"ucvtf %0d, %1w" ), r )
	end if

	'' int := float, rounding to the nearest (even)
	if( hIsFp( sdtype ) ) then
		if( dsize = 8 ) then
			var i = hInt( iif( ssize = 4, @"fcvtns %0x, %1s", @"fcvtns %0x, %1d" ), r )
			if( hIsSigned( ddtype ) ) then
				return i
			end if
			'' values above the signed range need the unsigned conversion, negative ones the signed one
			var u = hInt( iif( ssize = 4, @"fcvtnu %0x, %1s", @"fcvtnu %0x, %1d" ), r )
			hIns( iif( ssize = 4, @"fcmp %1s, #0.0", @"fcmp %1d, #0.0" ), INS_KEEP, NOREG, r )
			return hIntCond( @"csel %0x, %1x, %2x, %C", CC_GE, u, i )
		end if
		if( dsize = 4 ) then
			if( hIsSigned( ddtype ) ) then
				return hInt( iif( ssize = 4, @"fcvtns %0w, %1s", @"fcvtns %0w, %1d" ), r )
			end if
			r = hInt( iif( ssize = 4, @"fcvtns %0x, %1s", @"fcvtns %0x, %1d" ), r )
			return hNormalize( r, ddtype, 8 )
		end if
		r = hInt( iif( ssize = 4, @"fcvtns %0w, %1s", @"fcvtns %0w, %1d" ), r )
		return hNormalize( r, ddtype, 4 )
	end if

	'' int := int
	if( dsize = 8 ) then
		return hWiden( r, sdtype )
	end if
	if( dsize = 4 ) then
		return hNormalize( r, ddtype, ssize )
	end if
	if( (ssize = dsize) and (hIsSigned( sdtype ) = hIsSigned( ddtype )) ) then
		return r
	end if
	function = hNormalize( r, ddtype, ssize )
end function

'' store a value into a vreg
private sub hStore( byval v as IRVREG ptr, byval r as integer )
	if( v->typ = IR_VREGTYPE_REG ) then
		hSetReg( v, r )
	else
		hStoreMem( r, hGetMem( v ), v->dtype )
	end if
end sub

private sub _setVregDataType( byval v as IRVREG ptr, byval dtype as integer, byval subtype as FBSYMBOL ptr )
	'' (a register keeps its own dtype in rmapTB(), hLoadEx() handles the difference)
	v->dtype = dtype
	v->subtype = subtype
end sub

private sub _emitConvert( byval v1 as IRVREG ptr, byval v2 as IRVREG ptr )
	'' integer extension of a memory operand can be done by the load
	if( (hIsFp( v1->dtype ) = FALSE) and (hIsFp( v2->dtype ) = FALSE) and _
	    (hIsBool( v1->dtype ) = FALSE) and (hIsBool( v2->dtype ) = FALSE) and _
	    (typeGetSize( v1->dtype ) = 8) ) then
		hStore( v1, hLoadWide( v2 ) )
	else
		hStore( v1, hConvert( hLoad( v2 ), v2->dtype, v1->dtype ) )
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' operations
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hIsAddImm( byval value as longint ) as integer
	function = ((value >= 0) and (value <= 4095)) orelse _
	           ((value > 0) and (value <= 4095ll * 4096) and ((value and 4095) = 0))
end function

'' immediate of and/orr/eor: here only one run of 1 bits, possibly rotated
private function hIsLogImm( byval value as ulongint, byval size as integer ) as integer
	if( size < 8 ) then
		value and= &hFFFFFFFFull
		value or= value shl 32
	end if
	if( (value = 0) or (value = not 0ull) ) then
		return FALSE
	end if
	if( size < 8 ) then
		value and= &hFFFFFFFFull
		if( (value and 1) and ((value shr 31) and 1) ) then
			value = (not value) and &hFFFFFFFFull
		end if
	elseif( (value and 1) and (value shr 63) ) then
		value = not value
	end if
	while( (value and 1) = 0 )
		value shr= 1
	wend
	function = ((value and (value + 1)) = 0)
end function

private function hLog2( byval value as ulongint ) as integer
	if( (value = 0) orelse ((value and (value - 1)) <> 0) ) then
		return -1
	end if
	dim as integer n = 0
	while( value > 1 )
		value shr= 1
		n += 1
	wend
	function = n
end function

private function hLoadFpAs( byval v as IRVREG ptr, byval dtype as integer ) as integer
	if( v->typ = IR_VREGTYPE_IMM ) then
		dim as double value = any
		if( hIsFp( v->dtype ) ) then
			value = v->value.f
			if( typeGetSize( v->dtype ) = 4 ) then
				value = csng( value )
			end if
		elseif( hIsSigned( v->dtype ) ) then
			value = hImmValue( v )
		else
			value = culngint( hImmValue( v ) )
		end if
		return hLoadFpImm( value, dtype )
	end if
	function = hConvert( hLoad( v ), v->dtype, dtype )
end function

'' type of an integer operation on two values, like in C
private sub hGetOpType( byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byref size as integer, byref issgn as integer )
	var s1 = typeGetSize( v1->dtype )
	var s2 = typeGetSize( v2->dtype )
	size = iif( (s1 = 8) or (s2 = 8), 8, 4 )
	issgn = TRUE
	if( (s1 = size) andalso (hIsSigned( v1->dtype ) = FALSE) ) then issgn = FALSE
	if( (s2 = size) andalso (hIsSigned( v2->dtype ) = FALSE) ) then issgn = FALSE
end sub

'' libm function with 1 or 2 arguments
private function hCallMath( byval fname as const zstring ptr, byval dtype as integer, byval a as integer, byval b as integer = NOREG ) as integer
	var t = iif( typeGetSize( dtype ) = 4, @"fmov %0s, %1s", @"fmov %0d, %1d" )
	hIns( t, INS_DEF or INS_KEEP or INS_MOV, PREG + 0, a )
	if( b <> NOREG ) then
		hIns( t, INS_DEF or INS_KEEP or INS_MOV, PREG + 1, b )
	end if
	hCallName( hCName( fname ) )
	var r = hNewReg( CLS_FP )
	hIns( t, INS_DEF or INS_MOV, r, PREG + 0 )
	function = r
end function

'' compares and returns the condition
private function hCompare( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr ) as integer
	if( hIsFp( v1->dtype ) or hIsFp( v2->dtype ) ) then
		dim as integer dtype = FB_DATATYPE_SINGLE
		if( (typeGetDtAndPtrOnly( v1->dtype ) = FB_DATATYPE_DOUBLE) or _
		    (typeGetDtAndPtrOnly( v2->dtype ) = FB_DATATYPE_DOUBLE) ) then
			dtype = FB_DATATYPE_DOUBLE
		end if
		var isdbl = (dtype = FB_DATATYPE_DOUBLE)
		var a = hLoadFpAs( v1, dtype )
		if( (v2->typ = IR_VREGTYPE_IMM) andalso hIsFp( v2->dtype ) andalso (v2->value.f = 0.0) ) then
			hIns( iif( isdbl, @"fcmp %1d, #0.0", @"fcmp %1s, #0.0" ), INS_KEEP, NOREG, a )
		else
			hIns( iif( isdbl, @"fcmp %1d, %2d", @"fcmp %1s, %2s" ), INS_KEEP, NOREG, a, hLoadFpAs( v2, dtype ) )
		end if
		'' these are false if one is a NaN, and the inverted ones are true
		select case as const( op )
		case AST_OP_EQ : return CC_EQ
		case AST_OP_NE : return CC_NE
		case AST_OP_GT : return CC_GT
		case AST_OP_GE : return CC_GE
		case AST_OP_LT : return CC_MI
		case else      : return CC_LS
		end select
	end if

	dim as integer size = any, issgn = any
	hGetOpType( v1, v2, size, issgn )
	var wide = (size = 8)
	var a = hLoadEx( v1, wide )

	if( hIsIntImm( v2 ) ) then
		var value = hImmValue( v2 )
		if( hIsAddImm( value ) ) then
			hIns( iif( wide, @"cmp %1x, #%I", @"cmp %1w, #%I" ), INS_KEEP, NOREG, a )->imm = value
		elseif( (value < 0) andalso (value > -16777216) andalso hIsAddImm( -value ) ) then
			hIns( iif( wide, @"cmn %1x, #%I", @"cmn %1w, #%I" ), INS_KEEP, NOREG, a )->imm = -value
		else
			hIns( iif( wide, @"cmp %1x, %2x", @"cmp %1w, %2w" ), INS_KEEP, NOREG, a, hConstReg( value, size ) )
		end if
	else
		hIns( iif( wide, @"cmp %1x, %2x", @"cmp %1w, %2w" ), INS_KEEP, NOREG, a, hLoadEx( v2, wide ) )
	end if

	select case as const( op )
	case AST_OP_EQ : function = CC_EQ
	case AST_OP_NE : function = CC_NE
	case AST_OP_GT : function = iif( issgn, CC_GT, CC_HI )
	case AST_OP_GE : function = iif( issgn, CC_GE, CC_HS )
	case AST_OP_LT : function = iif( issgn, CC_LT, CC_LO )
	case else      : function = iif( issgn, CC_LE, CC_LS )
	end select
end function

private function hFloatBop( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval ddtype as integer ) as integer
	dim as integer dtype = FB_DATATYPE_SINGLE
	dim as const zstring ptr t = any

	if( (typeGetDtAndPtrOnly( v1->dtype ) = FB_DATATYPE_DOUBLE) or _
	    (typeGetDtAndPtrOnly( v2->dtype ) = FB_DATATYPE_DOUBLE) ) then
		dtype = FB_DATATYPE_DOUBLE
	elseif( op = AST_OP_DIV ) then
		'' '/' is always done with DOUBLEs, except that SINGLE / SINGLE gives the same as SINGLE
		if( (hIsFp( v1->dtype ) and hIsFp( v2->dtype ) and (typeGetDtAndPtrOnly( ddtype ) = FB_DATATYPE_SINGLE)) = FALSE ) then
			dtype = FB_DATATYPE_DOUBLE
		end if
	end if

	var isdbl = (dtype = FB_DATATYPE_DOUBLE)
	var a = hLoadFpAs( v1, dtype )
	var b = hLoadFpAs( v2, dtype )

	select case as const( op )
	case AST_OP_ADD   : t = iif( isdbl, @"fadd %0d, %1d, %2d", @"fadd %0s, %1s, %2s" )
	case AST_OP_SUB   : t = iif( isdbl, @"fsub %0d, %1d, %2d", @"fsub %0s, %1s, %2s" )
	case AST_OP_MUL   : t = iif( isdbl, @"fmul %0d, %1d, %2d", @"fmul %0s, %1s, %2s" )
	case AST_OP_DIV   : t = iif( isdbl, @"fdiv %0d, %1d, %2d", @"fdiv %0s, %1s, %2s" )
	case AST_OP_ATAN2 : return hConvert( hCallMath( iif( isdbl, @"_atan2", @"_atan2f" ), dtype, a, b ), dtype, ddtype )
	case AST_OP_POW   : return hConvert( hCallMath( iif( isdbl, @"_pow", @"_powf" ), dtype, a, b ), dtype, ddtype )
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		t = @"fadd %0d, %1d, %2d"
	end select

	function = hConvert( hFp( t, a, b ), dtype, ddtype )
end function

private function hIntBop( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval ddtype as integer ) as integer
	dim as integer size = any, issgn = any, r = any
	dim as const zstring ptr t = any

	'' shifts only depend on the type of the lhs
	if( (op = AST_OP_SHL) or (op = AST_OP_SHR) ) then
		var bits = typeGetSize( v1->dtype ) * 8
		issgn = hIsSigned( v1->dtype )
		size = iif( bits = 64, 8, 4 )
		var wide = (size = 8)
		var a = hLoad( v1 )
		if( hIsIntImm( v2 ) ) then
			if( op = AST_OP_SHL ) then
				t = iif( wide, @"lsl %0x, %1x, #%I", @"lsl %0w, %1w, #%I" )
			elseif( issgn ) then
				t = iif( wide, @"asr %0x, %1x, #%I", @"asr %0w, %1w, #%I" )
			else
				t = iif( wide, @"lsr %0x, %1x, #%I", @"lsr %0w, %1w, #%I" )
			end if
			r = hIntImm( t, a, hImmValue( v2 ) and (bits - 1) )
		else
			var b = hLoad( v2 )
			if( bits < 32 ) then
				b = hIntImm( @"and %0w, %1w, #%I", b, bits - 1 )
			end if
			if( op = AST_OP_SHL ) then
				t = iif( wide, @"lsl %0x, %1x, %2x", @"lsl %0w, %1w, %2w" )
			elseif( issgn ) then
				t = iif( wide, @"asr %0x, %1x, %2x", @"asr %0w, %1w, %2w" )
			else
				t = iif( wide, @"lsr %0x, %1x, %2x", @"lsr %0w, %1w, %2w" )
			end if
			r = hInt( t, a, b )
		end if
	else
		hGetOpType( v1, v2, size, issgn )
		var wide = (size = 8)
		var a = hLoadEx( v1, wide )
		dim as integer b = NOREG
		dim as longint value = 0
		dim as integer isimm = hIsIntImm( v2 )

		r = NOREG
		if( isimm ) then
			value = hImmValue( v2 )
			select case as const( op )
			case AST_OP_ADD, AST_OP_SUB
				dim as integer issub = (op = AST_OP_SUB)
				if( (value < 0) and (value > -16777216) ) then
					value = -value
					issub = not issub
				end if
				if( hIsAddImm( value ) ) then
					if( issub ) then
						r = hIntImm( iif( wide, @"sub %0x, %1x, #%I", @"sub %0w, %1w, #%I" ), a, value )
					else
						r = hIntImm( iif( wide, @"add %0x, %1x, #%I", @"add %0w, %1w, #%I" ), a, value )
					end if
				end if
			case AST_OP_MUL
				var n = hLog2( value )
				if( n >= 0 ) then
					r = hIntImm( iif( wide, @"lsl %0x, %1x, #%I", @"lsl %0w, %1w, #%I" ), a, n )
				end if
			case AST_OP_INTDIV
				var n = hLog2( value )
				if( (n >= 0) and (issgn = FALSE) ) then
					r = hIntImm( iif( wide, @"lsr %0x, %1x, #%I", @"lsr %0w, %1w, #%I" ), a, n )
				end if
			case AST_OP_AND, AST_OP_OR, AST_OP_XOR
				if( hIsLogImm( value, size ) ) then
					select case( op )
					case AST_OP_AND : t = iif( wide, @"and %0x, %1x, #%U", @"and %0w, %1w, #%U" )
					case AST_OP_OR  : t = iif( wide, @"orr %0x, %1x, #%U", @"orr %0w, %1w, #%U" )
					case else       : t = iif( wide, @"eor %0x, %1x, #%U", @"eor %0w, %1w, #%U" )
					end select
					r = hIntImm( t, a, value )
					insTB[insCount-1].size = size
				end if
			end select
			if( r = NOREG ) then
				b = hConstReg( hImmValue( v2 ), size )
			end if
		else
			b = hLoadEx( v2, wide )
		end if

		if( r = NOREG ) then
			select case as const( op )
			case AST_OP_ADD
				r = hInt( iif( wide, @"add %0x, %1x, %2x", @"add %0w, %1w, %2w" ), a, b )
			case AST_OP_SUB
				r = hInt( iif( wide, @"sub %0x, %1x, %2x", @"sub %0w, %1w, %2w" ), a, b )
			case AST_OP_MUL
				r = hInt( iif( wide, @"mul %0x, %1x, %2x", @"mul %0w, %1w, %2w" ), a, b )
			case AST_OP_INTDIV, AST_OP_MOD
				if( issgn ) then
					t = iif( wide, @"sdiv %0x, %1x, %2x", @"sdiv %0w, %1w, %2w" )
				else
					t = iif( wide, @"udiv %0x, %1x, %2x", @"udiv %0w, %1w, %2w" )
				end if
				r = hInt( t, a, b )
				if( op = AST_OP_MOD ) then
					r = hInt( iif( wide, @"msub %0x, %1x, %2x, %3x", @"msub %0w, %1w, %2w, %3w" ), r, b, a )
				end if
			case AST_OP_AND
				r = hInt( iif( wide, @"and %0x, %1x, %2x", @"and %0w, %1w, %2w" ), a, b )
			case AST_OP_OR
				r = hInt( iif( wide, @"orr %0x, %1x, %2x", @"orr %0w, %1w, %2w" ), a, b )
			case AST_OP_XOR
				r = hInt( iif( wide, @"eor %0x, %1x, %2x", @"eor %0w, %1w, %2w" ), a, b )
			case AST_OP_EQV
				'' not (a xor b), for boolean 0/1
				r = hInt( iif( wide, @"eon %0x, %1x, %2x", @"eon %0w, %1w, %2w" ), a, b )
				if( hIsBool( ddtype ) ) then
					r = hIntImm( @"and %0w, %1w, #%I", r, 1 )
				end if
			case AST_OP_IMP
				'' (not a) or b
				r = hInt( iif( wide, @"orn %0x, %2x, %1x", @"orn %0w, %2w, %1w" ), a, b )
				if( hIsBool( ddtype ) ) then
					r = hIntImm( @"and %0w, %1w, #%I", r, 1 )
				end if
			case else
				errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
				r = a
			end select
		end if
	end if

	'' (size, issgn) => ddtype, without changing the value of booleans
	var optype = iif( size = 8, _
		iif( issgn, FB_DATATYPE_LONGINT, FB_DATATYPE_ULONGINT ), _
		iif( issgn, FB_DATATYPE_LONG, FB_DATATYPE_ULONG ) )
	if( hIsBool( ddtype ) ) then
		function = r
	else
		function = hConvert( r, optype, ddtype )
	end if
end function

private function hIsRelOp( byval op as integer ) as integer
	select case as const( op )
	case AST_OP_EQ, AST_OP_NE, AST_OP_GT, AST_OP_LT, AST_OP_GE, AST_OP_LE
		function = TRUE
	case else
		function = FALSE
	end select
end function

private function hBopValue( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval dtype as integer ) as integer
	if( (op = AST_OP_DIV) or hIsFp( v1->dtype ) or hIsFp( v2->dtype ) ) then
		function = hFloatBop( op, v1, v2, dtype )
	else
		function = hIntBop( op, v1, v2, dtype )
	end if
end function

private sub _emitBop _
	( _
		byval op as integer, _
		byval v1 as IRVREG ptr, _
		byval v2 as IRVREG ptr, _
		byval vr as IRVREG ptr, _
		byval label as FBSYMBOL ptr, _
		byval options as IR_EMITOPT _
	)

	var inverse = ((options and IR_EMITOPT_REL_DOINVERSE) <> 0)

	if( label ) then
		if( hIsRelOp( op ) ) then
			'' compare with 0?
			if( ((op = AST_OP_EQ) or (op = AST_OP_NE)) andalso hIsIntImm( v2 ) andalso (hIsFp( v1->dtype ) = FALSE) ) then
				if( hImmValue( v2 ) = 0 ) then
					var iszero = ((op = AST_OP_EQ) <> inverse)
					hBranch( iif( iszero, CC_CBZ, CC_CBNZ ), 0, label, hLoad( v1 ), typeGetSize( v1->dtype ) )
					exit sub
				end if
			end if
			hBranch( hCompare( op, v1, v2 ) xor iif( inverse, 1, 0 ), 0, label )
		else
			var r = hBopValue( op, v1, v2, FB_DATATYPE_LONGINT )
			hBranch( iif( inverse, CC_CBZ, CC_CBNZ ), 0, label, r, 8 )
		end if
		exit sub
	end if

	if( vr = NULL ) then
		vr = v1
	end if

	if( hIsRelOp( op ) ) then
		'' boolean 0/1, others 0/-1
		var cond = hCompare( op, v1, v2 ) xor iif( inverse, 1, 0 )
		if( hIsBool( vr->dtype ) ) then
			hStore( vr, hIntCond( @"cset %0w, %C", cond ) )
		elseif( hIsFp( vr->dtype ) ) then
			hStore( vr, hConvert( hIntCond( @"csetm %0w, %C", cond ), FB_DATATYPE_LONG, vr->dtype ) )
		elseif( typeGetSize( vr->dtype ) = 8 ) then
			hStore( vr, hIntCond( @"csetm %0x, %C", cond ) )
		else
			hStore( vr, hNormalize( hIntCond( @"csetm %0w, %C", cond ), vr->dtype, 4 ) )
		end if
	else
		hStore( vr, hBopValue( op, v1, v2, vr->dtype ) )
	end if
end sub

private sub _emitUop( byval op as integer, byval v1 as IRVREG ptr, byval vr as IRVREG ptr )
	dim as integer r = any

	if( vr = NULL ) then
		vr = v1
	end if

	var dtype = v1->dtype
	var a = hLoad( v1 )

	if( hIsFp( dtype ) ) then
		var isdbl = (typeGetSize( dtype ) = 8)
		select case as const( op )
		case AST_OP_NEG   : r = hFp( iif( isdbl, @"fneg %0d, %1d", @"fneg %0s, %1s" ), a )
		case AST_OP_ABS   : r = hFp( iif( isdbl, @"fabs %0d, %1d", @"fabs %0s, %1s" ), a )
		case AST_OP_SQRT  : r = hFp( iif( isdbl, @"fsqrt %0d, %1d", @"fsqrt %0s, %1s" ), a )
		case AST_OP_FLOOR : r = hFp( iif( isdbl, @"frintm %0d, %1d", @"frintm %0s, %1s" ), a )
		case AST_OP_FIX   : r = hFp( iif( isdbl, @"frintz %0d, %1d", @"frintz %0s, %1s" ), a )
		case AST_OP_FRAC
			r = hFp( iif( isdbl, @"frintz %0d, %1d", @"frintz %0s, %1s" ), a )
			r = hFp( iif( isdbl, @"fsub %0d, %1d, %2d", @"fsub %0s, %1s, %2s" ), a, r )
		case AST_OP_SIN   : r = hCallMath( iif( isdbl, @"_sin", @"_sinf" ), dtype, a )
		case AST_OP_ASIN  : r = hCallMath( iif( isdbl, @"_asin", @"_asinf" ), dtype, a )
		case AST_OP_COS   : r = hCallMath( iif( isdbl, @"_cos", @"_cosf" ), dtype, a )
		case AST_OP_ACOS  : r = hCallMath( iif( isdbl, @"_acos", @"_acosf" ), dtype, a )
		case AST_OP_TAN   : r = hCallMath( iif( isdbl, @"_tan", @"_tanf" ), dtype, a )
		case AST_OP_ATAN  : r = hCallMath( iif( isdbl, @"_atan", @"_atanf" ), dtype, a )
		case AST_OP_LOG   : r = hCallMath( iif( isdbl, @"_log", @"_logf" ), dtype, a )
		case AST_OP_EXP   : r = hCallMath( iif( isdbl, @"_exp", @"_expf" ), dtype, a )
		case else
			errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
			r = a
		end select
	else
		var wide = (typeGetSize( dtype ) = 8)
		select case as const( op )
		case AST_OP_NOT
			if( hIsBool( dtype ) ) then
				r = hIntImm( @"eor %0w, %1w, #%I", a, 1 )
			else
				r = hNormalize( hInt( iif( wide, @"mvn %0x, %1x", @"mvn %0w, %1w" ), a ), dtype, 4 )
			end if
		case AST_OP_NEG
			r = hNormalize( hInt( iif( wide, @"neg %0x, %1x", @"neg %0w, %1w" ), a ), dtype, 4 )
		case AST_OP_ABS
			hIns( iif( wide, @"cmp %1x, #0", @"cmp %1w, #0" ), INS_KEEP, NOREG, a )
			r = hIntCond( iif( wide, @"cneg %0x, %1x, %C", @"cneg %0w, %1w, %C" ), CC_LT, a )
			r = hNormalize( r, dtype, 4 )
		case AST_OP_SGN
			'' (a > 0) - (a < 0), as csinv: positive: 1, zero: 0, negative: -1
			hIns( iif( wide, @"cmp %1x, #0", @"cmp %1w, #0" ), INS_KEEP, NOREG, a )
			r = hIntCond( iif( wide, @"cset %0x, %C", @"cset %0w, %C" ), CC_NE )
			'' (64-bit values are always taken as signed, like in the rtlib and in astEval)
			if( hIsSigned( dtype ) or wide ) then
				r = hIntCond( iif( wide, @"csinv %0x, %1x, xzr, %C", @"csinv %0w, %1w, wzr, %C" ), CC_GE, r )
			end if
			r = hNormalize( r, dtype, 4 )
		case AST_OP_FIX, AST_OP_FLOOR
			r = a
		case AST_OP_FRAC
			r = hConstReg( 0, 8 )
		case else
			errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
			r = a
		end select
	end if

	if( typeGetDtAndPtrOnly( vr->dtype ) <> typeGetDtAndPtrOnly( dtype ) ) then
		r = hConvert( r, dtype, vr->dtype )
	end if
	hStore( vr, r )
end sub

private sub _emitStore( byval v1 as IRVREG ptr, byval v2 as IRVREG ptr )
	if( hIsMemType( v1->dtype ) ) then
		'' structure := structure
		dim as longint size = any
		if( typeGetDtAndPtrOnly( v1->dtype ) = FB_DATATYPE_VA_LIST ) then
			size = iif( ctx.darwin or ctx.win, 8, 32 )
		else
			size = symbCalcLen( v1->dtype, v1->subtype )
		end if
		if( v1->typ = IR_VREGTYPE_REG ) then
			dim as longint ofs = any
			hAlloca( ofs, size )
			hCopy( hFrameMem( ofs ), hGetMem( v2 ), size )
			hSetRegMem( v1, ofs )
		else
			var src = hGetMem( v2 )
			hCopy( hGetMem( v1 ), src, size )
		end if
		exit sub
	end if

	if( hIsMemType( v2->dtype ) ) then
		'' raw access to a structure that fits into a register
		if( v1->typ = IR_VREGTYPE_REG ) then
			hSetReg( v1, hLoadMem( hGetMem( v2 ), v1->dtype, FALSE ) )
		else
			hStoreMem( hLoadMem( hGetMem( v2 ), v1->dtype, FALSE ), hGetMem( v1 ), v1->dtype )
		end if
		exit sub
	end if

	'' zero to memory?
	if( (v2->typ = IR_VREGTYPE_IMM) and (v1->typ <> IR_VREGTYPE_REG) ) then
		dim as integer iszero = FALSE
		if( hIsFp( v2->dtype ) ) then
			iszero = (*cptr( longint ptr, @v2->value.f ) = 0)
		else
			iszero = (hImmValue( v2 ) = 0)
		end if
		if( iszero ) then
			dim as integer dtype = v1->dtype
			if( hIsFp( dtype ) ) then
				dtype = iif( typeGetSize( dtype ) = 4, FB_DATATYPE_ULONG, FB_DATATYPE_ULONGINT )
			end if
			hStoreMem( PREG_ZR, hGetMem( v1 ), dtype )
			exit sub
		end if
	end if

	var r = hLoad( v2 )
	if( hIsBool( v1->dtype ) = hIsBool( v2->dtype ) ) then
		'' (a smaller integer store doesn't need the truncation)
		if( hIsFp( v1->dtype ) or hIsFp( v2->dtype ) or _
		    (v1->typ = IR_VREGTYPE_REG) or (typeGetSize( v1->dtype ) > typeGetSize( v2->dtype )) ) then
			r = hConvert( r, v2->dtype, v1->dtype )
		end if
	end if
	hStore( v1, r )
end sub

private sub _emitSpillRegs( )
end sub

private sub _emitLoad( byval v1 as IRVREG ptr )
end sub

private sub _emitAddr( byval op as integer, byval v1 as IRVREG ptr, byval vr as IRVREG ptr )
	select case( op )
	case AST_OP_ADDROF
		if( v1->sym ) then
			if( symbIsLabel( v1->sym ) or symbIsProc( v1->sym ) ) then
				hStore( vr, hSymAddr( v1->sym, 0 ) )
				exit sub
			end if
		end if
		hStore( vr, hMemAddr( hGetMem( v1 ) ) )

	case AST_OP_DEREF
		hStore( vr, hLoadWide( v1 ) )
	end select
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' calls
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _emitPushArg _
	( _
		byval param as FBSYMBOL ptr, _
		byval vr as IRVREG ptr, _
		byval udtlen as longint, _
		byval level as integer, _
		byval lreg as IRVREG ptr _
	)

	'' Load the value now, before the following arguments are evaluated (they could change the
	'' variable). Constants can wait.
	select case( vr->typ )
	case IR_VREGTYPE_IMM, IR_VREGTYPE_OFS
	case else
		if( hIsMemType( vr->dtype ) = FALSE ) then
			var v = irhlAllocVreg( vr->dtype, vr->subtype )
			hSetReg( v, hLoad( vr ) )
			vr = v
		end if
	end select

	irhlEmitPushArg( param, vr, udtlen, level, lreg )
end sub

type A64ARG
	vr          as IRVREG ptr
	al         as A64ARGLOC
	dtype       as integer
	r           as integer              '' value
	m           as A64MEM               '' structure
	hidden      as integer              '' address of the result, for x8
end type

'' load a piece of a structure into a x register, without reading behind its end
private sub hLoadPiece( byval r as integer, byref m as A64MEM, byval ofs as longint, byval bytes as longint )
	select case( bytes )
	case 1 : hLoadMemTo( r, m, FB_DATATYPE_UBYTE, FALSE, ofs )
	case 2 : hLoadMemTo( r, m, FB_DATATYPE_USHORT, FALSE, ofs )
	case 4 : hLoadMemTo( r, m, FB_DATATYPE_ULONG, FALSE, ofs )
	case else : hLoadMemTo( r, m, FB_DATATYPE_ULONGINT, FALSE, ofs )
	end select
	insTB[insCount-1].flags or= INS_KEEP
end sub

private sub hStructToRegs( byref al as A64ARGLOC, byref m as A64MEM )
	for i as integer = 0 to al.count - 1
		if( al.kind = ARG_FR ) then
			hLoadMemTo( PREG + al.reg + i, m, iif( al.elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), FALSE, i * al.elemsize )
			insTB[insCount-1].flags or= INS_KEEP
		else
			hLoadPiece( PREG + al.reg + i, m, i * 8, al.size - i * 8 )
		end if
	next
end sub

'' structures of 3, 5, 6, 7 etc. bytes: copy, so that whole registers can be loaded
private function hNeedsPadding( byref al as A64ARGLOC ) as integer
	if( al.kind = ARG_FR ) then
		return FALSE
	end if
	select case( al.size and 7 )
	case 0, 1, 2, 4
		function = FALSE
	case else
		function = TRUE
	end select
end function

private function hIsVariadic( byval proc as FBSYMBOL ptr ) as integer
	var param = symbGetProcTailParam( proc )
	function = (param <> NULL) andalso (symbGetParamMode( param ) = FB_PARAMMODE_VARARG)
end function

private sub hDoCall _
	( _
		byval proc as FBSYMBOL ptr, _
		byval target as integer, _
		byval targetsym as FBSYMBOL ptr, _
		byval vr as IRVREG ptr, _
		byval level as integer _
	)

	dim as A64ARGSTATE st
	dim as integer argc = 0

	st.nofp = ctx.win andalso hIsVariadic( proc )

	'' collect the arguments, from left to right
	var node = cptr( IRCALLARG ptr, listGetTail( @irhl.callargs ) )
	while( node andalso (node->level = level) )
		argc += 1
		node = listGetPrev( node )
	wend

	var args = cptr( A64ARG ptr, callocate( (argc + 1) * sizeof( A64ARG ) ) )

	var onstack = symbProcReturnsOnStack( proc )

	for i as integer = 0 to argc - 1
		node = listGetTail( @irhl.callargs )
		with( args[i] )
			.vr = node->vr
			.dtype = node->vr->dtype
			dim as FBSYMBOL ptr subtype = node->vr->subtype
			dim as integer isvararg = FALSE

			if( node->param ) then
				isvararg = (node->param->param.mode = FB_PARAMMODE_VARARG)
				if( (isvararg = FALSE) and (hIsMemType( .dtype ) = FALSE) ) then
					dim as integer pdtype = any
					dim as FBSYMBOL ptr psubtype = any
					symbGetRealParamDtype( node->param, pdtype, psubtype )
					'' integers/floats of another size? (AST converts them already, except for rare cases)
					if( (hIsMemType( pdtype ) = FALSE) andalso (typeGetDtAndPtrOnly( pdtype ) <> FB_DATATYPE_VOID) ) then
						if( (typeGetSize( pdtype ) <> typeGetSize( .dtype )) or (hIsFp( pdtype ) <> hIsFp( .dtype )) ) then
							if( (hIsBool( pdtype ) = FALSE) and (hIsBool( .dtype ) = FALSE) ) then
								var v = irhlAllocVreg( pdtype, psubtype )
								hSetReg( v, hConvert( hLoad( .vr ), .dtype, pdtype ) )
								.vr = v
								.dtype = pdtype
							end if
						end if
					end if
				elseif( isvararg and (typeGetDtAndPtrOnly( .dtype ) = FB_DATATYPE_SINGLE) ) then
					var v = irhlAllocVreg( FB_DATATYPE_DOUBLE, NULL )
					hSetReg( v, hLoadFpAs( .vr, FB_DATATYPE_DOUBLE ) )
					.vr = v
					.dtype = FB_DATATYPE_DOUBLE
				end if
			elseif( onstack and (i = 0) ) then
				'' The address of the result is passed in x8, like in C. But if the structure has
				'' a constructor etc. it's a normal first argument, as the C backend does it.
				.hidden = symbCompIsTrivial( symbGetSubtype( proc ) )
			end if

			if( .hidden = FALSE ) then
				hClassifyArg( .al, st, .dtype, subtype, isvararg )
			end if
		end with
		listDelNode( @irhl.callargs, node )
	next

	st.stk = (st.stk + 15) and (not 15ll)
	if( st.stk > ctx.outmax ) then
		ctx.outmax = st.stk
	end if

	'' 1. everything that could need calls or temporary registers
	for i as integer = 0 to argc - 1
		with( args[i] )
			.r = NOREG
			if( .al.isudt ) then
				.m = hGetMem( .vr )
				if( .al.isref ) then
					dim as longint ofs = any
					hAlloca( ofs, .al.size )
					hCopy( hFrameMem( ofs ), .m, .al.size )
					.m = hFrameMem( ofs )
				elseif( hNeedsPadding( .al ) ) then
					dim as longint ofs = any
					hAlloca( ofs, .al.size )
					hCopy( hFrameMem( ofs ), .m, .al.size )
					.m = hFrameMem( ofs )
				end if
			elseif( .hidden or (.al.kind = ARG_STACK) or hIsFp( .dtype ) or (.vr->typ = IR_VREGTYPE_REG) ) then
				.r = hLoad( .vr )
			end if
		end with
	next

	'' 2. arguments on stack
	for i as integer = 0 to argc - 1
		with( args[i] )
			if( (.hidden = FALSE) and (.al.kind = ARG_SPLIT) ) then
				hCopy( hSpMem( 0 ), hRegMem( hMemAddr( .m ), 8 ), .al.size - 8 )
			elseif( (.hidden = FALSE) and (.al.kind = ARG_STACK) ) then
				if( .al.isref ) then
					hStoreMem( hMemAddr( .m ), hSpMem( .al.ofs ), FB_DATATYPE_ULONGINT )
				elseif( .al.isudt ) then
					hCopy( hSpMem( .al.ofs ), .m, .al.size )
				elseif( (typeGetSize( .dtype ) < 8) and (ctx.darwin = FALSE) and (hIsFp( .dtype ) = FALSE) ) then
					hStoreMem( .r, hSpMem( .al.ofs ), FB_DATATYPE_ULONGINT )
				else
					hStoreMem( .r, hSpMem( .al.ofs ), .dtype )
				end if
			end if
		end with
	next

	'' 3. arguments in registers
	for i as integer = 0 to argc - 1
		with( args[i] )
			if( .hidden ) then
				hMovTo( PREG + 8, .r )
			elseif( .al.kind <> ARG_STACK ) then
				var phys = PREG + .al.reg
				if( .al.kind = ARG_SPLIT ) then
					hLoadPiece( phys, .m, 0, 8 )
				elseif( .al.isref ) then
					hLea( phys, .m )
				elseif( .al.isudt ) then
					hStructToRegs( .al, .m )
				elseif( .al.kind = ARG_FR ) then
					hIns( iif( .al.size = 4, @"fmov %0s, %1s", @"fmov %0d, %1d" ), INS_DEF or INS_MOV, phys, .r )
				elseif( hIsFp( .dtype ) ) then
					'' (not INS_MOV, the registers are of different classes)
					hIns( iif( .al.size = 4, @"fmov %0w, %1s", @"fmov %0x, %1d" ), INS_DEF, phys, .r )
				elseif( .r <> NOREG ) then
					hMovTo( phys, .r )
				elseif( .vr->typ = IR_VREGTYPE_OFS ) then
					hLoadAddr( phys, .vr->sym, .vr->ofs )
				else
					hMovImm( phys, hImmValue( .vr ), iif( typeGetSize( .dtype ) = 8, 8, 4 ) )
				end if
			end if
		end with
	next

	deallocate( args )

	if( targetsym ) then
		hCallName( symbGetMangledName( targetsym ) )
	else
		hIns( @"blr %1x", INS_CALL or INS_KEEP, NOREG, target )
	end if

	'' result
	if( vr = NULL ) then
		exit sub
	end if

	if( hIsMemType( vr->dtype ) ) then
		dim as longint ofs = any
		dim as integer elemsize = 0
		var n = 0
		if( typeGetDtAndPtrOnly( vr->dtype ) = FB_DATATYPE_STRUCT ) then
			n = hGetHFA( vr->subtype, elemsize )
		end if
		if( n > 0 ) then
			hAlloca( ofs, n * elemsize )
			for i as integer = 0 to n - 1
				hStoreMem( PREG + i, hFrameMem( ofs ), iif( elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), i * elemsize )
			next
		else
			var size = symbCalcLen( vr->dtype, vr->subtype )
			hAlloca( ofs, size )
			hStoreMem( PREG + 0, hFrameMem( ofs ), FB_DATATYPE_ULONGINT )
			if( size > 8 ) then
				hStoreMem( PREG + 1, hFrameMem( ofs ), FB_DATATYPE_ULONGINT, 8 )
			end if
		end if
		hSetRegMem( vr, ofs )
		exit sub
	end if

	dim as integer r = any
	if( hIsFp( vr->dtype ) ) then
		r = hNewReg( CLS_FP )
		hIns( iif( typeGetSize( vr->dtype ) = 4, @"fmov %0s, %1s", @"fmov %0d, %1d" ), INS_DEF or INS_MOV, r, PREG + 0 )
	else
		r = hNewReg( CLS_INT )
		select case( typeGetSize( vr->dtype ) )
		case 1
			hIns( iif( hIsSigned( vr->dtype ), @"sxtb %0w, %1w", @"uxtb %0w, %1w" ), INS_DEF, r, PREG + 0 )
		case 2
			hIns( iif( hIsSigned( vr->dtype ), @"sxth %0w, %1w", @"uxth %0w, %1w" ), INS_DEF, r, PREG + 0 )
		case 4
			hIns( @"mov %0w, %1w", INS_DEF, r, PREG + 0 )
		case else
			hIns( @"mov %0x, %1x", INS_DEF or INS_MOV, r, PREG + 0 )
		end select
	end if
	hStore( vr, r )
end sub

private sub _emitCall _
	( _
		byval proc as FBSYMBOL ptr, _
		byval bytestopop as integer, _
		byval vr as IRVREG ptr, _
		byval level as integer _
	)
	hDoCall( proc, NOREG, proc, vr, level )
end sub

private sub _emitCallPtr _
	( _
		byval proc as FBSYMBOL ptr, _
		byval v1 as IRVREG ptr, _
		byval vr as IRVREG ptr, _
		byval bytestopop as integer, _
		byval level as integer _
	)
	if( (v1->typ = IR_VREGTYPE_OFS) and (v1->ofs = 0) ) then
		hDoCall( proc, NOREG, v1->sym, vr, level )
	else
		hDoCall( proc, hLoadWide( v1 ), NULL, vr, level )
	end if
end sub

private sub _emitLoadRes( byval v1 as IRVREG ptr, byval vr as IRVREG ptr )
	if( hIsMemType( v1->dtype ) ) then
		dim as A64ARGSTATE st
		dim as A64ARGLOC al
		hClassifyArg( al, st, v1->dtype, v1->subtype, FALSE )
		var m = hGetMem( v1 )
		'' (reading behind the end is fine: variables are padded to 8 bytes in the stack frame)
		hStructToRegs( al, m )
		exit sub
	end if

	var r = hLoad( v1 )
	if( hIsFp( v1->dtype ) ) then
		hIns( iif( typeGetSize( v1->dtype ) = 4, @"fmov %0s, %1s", @"fmov %0d, %1d" ), INS_DEF or INS_MOV, PREG + 0, r )
	else
		hMovTo( PREG + 0, r )
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' labels and jumps
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _emitLabel( byval label as FBSYMBOL ptr )
	if( ctx.inproc ) then
		var i = hIns( NULL, INS_KEEP )
		i->op = OP_LABEL
		i->sym = symbGetMangledName( label )
	end if
end sub

private sub _emitJumpPtr( byval v1 as IRVREG ptr )
	hIns( @"br %1x", INS_KEEP, NOREG, hLoadWide( v1 ) )
end sub

private sub _emitBranch( byval op as integer, byval label as FBSYMBOL ptr )
	assert( op = AST_OP_JMP )
	hJump( 0, label )
end sub

private sub _emitJmpTb _
	( _
		byval v1 as IRVREG ptr, _
		byval tbsym as FBSYMBOL ptr, _
		byval values as ulongint ptr, _
		byval labels as FBSYMBOL ptr ptr, _
		byval labelcount as integer, _
		byval deflabel as FBSYMBOL ptr, _
		byval bias as ulongint, _
		byval span as ulongint _
	)

	if( labelcount <= 0 ) then
		hJump( 0, deflabel )
		exit sub
	end if

	var tb = hNewLabel( )
	var r = hLoadWide( v1 )

	'' if( (value - bias) > span ) goto deflabel
	if( bias <> 0 ) then
		if( hIsAddImm( bias ) ) then
			r = hIntImm( @"sub %0x, %1x, #%I", r, bias )
		else
			r = hInt( @"sub %0x, %1x, %2x", r, hConstReg( bias, 8 ) )
		end if
	end if
	if( hIsAddImm( span ) ) then
		hIns( @"cmp %1x, #%I", INS_KEEP, NOREG, r )->imm = span
	else
		hIns( @"cmp %1x, %2x", INS_KEEP, NOREG, r, hConstReg( span, 8 ) )
	end if
	hBranch( CC_HI, 0, deflabel )

	'' goto table + table[value - bias]
	var t = hNewReg( CLS_INT )
	hIns( @"adr %0x, %L", INS_DEF, t )->label = tb
	var o = hInt( @"ldrsw %0x, [%1x, %2x, lsl #2]", t, r )
	hIns( @"br %1x", INS_KEEP, NOREG, hInt( @"add %0x, %1x, %2x", t, o ) )

	hEmitLabelNum( tb )
	dim as integer i = 0
	dim as ulongint value = 0
	do
		dim as FBSYMBOL ptr label = deflabel
		if( (i < labelcount) andalso (value = values[i]) ) then
			label = labels[i]
			i += 1
		end if
		var n = hIns( @".long %S - %L", INS_KEEP )
		n->sym = symbGetMangledName( label )
		n->label = tb

		if( value = span ) then
			exit do
		end if
		value += 1
	loop
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' memory operations, variable arguments
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _emitMem _
	( _
		byval op as integer, _
		byval v1 as IRVREG ptr, _
		byval v2 as IRVREG ptr, _
		byval bytes as longint, _
		byval fillchar as integer _
	)

	select case op
	case AST_OP_MEMFILL
		if( hIsIntImm( v2 ) ) then
			var size = hImmValue( v2 )
			if( (size >= 0) and (size <= MAXINLINECOPY * 2) ) then
				hFill( hRegMem( hLoadWide( v1 ) ), size, fillchar )
				exit sub
			end if
		end if
		var d = hLoadWide( v1 )
		var n = hLoadWide( v2 )
		hMovTo( PREG + 0, d )
		hMovImm( PREG + 1, fillchar and 255, 4 )
		hMovTo( PREG + 2, n )
		hCallName( hCName( @"_memset" ) )

	case AST_OP_MEMMOVE
		var d = hLoadWide( v1 )
		var s = hLoadWide( v2 )
		hCopy( hRegMem( d ), hRegMem( s ), bytes )
	end select
end sub

private sub hVaStart( byref ap as A64MEM )
	var r = hNewReg( CLS_INT )
	var ofs = 16 + ((ctx.vararg.stk + 7) and (not 7ll))
	if( ctx.home ) then
		ofs += ctx.vararg.ngrn * 8
	end if
	hLea( r, hFrameMem( ofs ) )
	hStoreMem( r, ap, FB_DATATYPE_ULONGINT )
	if( ctx.darwin or ctx.win ) then
		exit sub
	end if
	r = hNewReg( CLS_INT )
	hLea( r, hFrameMem( ctx.vargr ) )
	hStoreMem( r, ap, FB_DATATYPE_ULONGINT, 8 )
	r = hNewReg( CLS_INT )
	hLea( r, hFrameMem( ctx.varvr ) )
	hStoreMem( r, ap, FB_DATATYPE_ULONGINT, 16 )
	hStoreMem( hConstReg( -(8 - ctx.vararg.ngrn) * 8, 4 ), ap, FB_DATATYPE_LONG, 24 )
	hStoreMem( hConstReg( -(8 - ctx.vararg.nsrn) * 16, 4 ), ap, FB_DATATYPE_LONG, 28 )
end sub

private sub hVaArg( byref ap as A64MEM, byval vr as IRVREG ptr )
	dim as A64ARGSTATE st
	dim as A64ARGLOC al
	st.nofp = ctx.win
	hClassifyArg( al, st, vr->dtype, vr->subtype, FALSE )
	var size = iif( al.isref, 8ll, al.size )
	var addr = hNewReg( CLS_INT )

	if( ctx.darwin or ctx.win ) then
		hLoadMemTo( addr, ap, FB_DATATYPE_ULONGINT, FALSE )
		hStoreMem( hIntImm( @"add %0x, %1x, #%I", addr, (size + 7) and (not 7ll) ), ap, FB_DATATYPE_ULONGINT )
	else
		var stacklabel = hNewLabel( )
		var endlabel = hNewLabel( )
		var isfr = (al.kind = ARG_FR)
		var step_ = al.count * iif( isfr, 16, 8 )
		dim as longint tmpofs = 0

		if( isfr and (al.count > 1) ) then
			hAlloca( tmpofs, al.size )
		end if

		'' offs >= 0: no registers left
		var offs = hLoadMem( ap, FB_DATATYPE_LONG, TRUE, iif( isfr, 28, 24 ) )
		hIns( @"cmp %1w, #0", INS_KEEP, NOREG, offs )
		hBranch( CC_GE, stacklabel, NULL )
		var nxt = hIntImm( @"add %0w, %1w, #%I", offs, step_ )
		hStoreMem( nxt, ap, FB_DATATYPE_LONG, iif( isfr, 28, 24 ) )
		hIns( @"cmp %1w, #0", INS_KEEP, NOREG, nxt )
		hBranch( CC_GT, stacklabel, NULL )
		hIns( @"add %0x, %1x, %2x", INS_DEF, addr, hLoadMem( ap, FB_DATATYPE_ULONGINT, FALSE, iif( isfr, 16, 8 ) ), offs )
		if( tmpofs <> 0 ) then
			'' the elements are in separate registers, 16 bytes each
			var dt = iif( al.elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE )
			for i as integer = 0 to al.count - 1
				hStoreMem( hLoadMem( hRegMem( addr ), dt, FALSE, i * 16 ), hFrameMem( tmpofs ), dt, i * al.elemsize )
			next
			hLea( addr, hFrameMem( tmpofs ) )
		end if
		hJump( endlabel, NULL )

		hEmitLabelNum( stacklabel )
		hLoadMemTo( addr, ap, FB_DATATYPE_ULONGINT, FALSE )
		hStoreMem( hIntImm( @"add %0x, %1x, #%I", addr, (size + 7) and (not 7ll) ), ap, FB_DATATYPE_ULONGINT )
		hEmitLabelNum( endlabel )
	end if

	if( al.isref ) then
		addr = hLoadMem( hRegMem( addr ), FB_DATATYPE_ULONGINT, FALSE )
	end if

	if( al.isudt ) then
		dim as longint ofs = any
		hAlloca( ofs, al.size )
		hCopy( hFrameMem( ofs ), hRegMem( addr ), al.size )
		hSetRegMem( vr, ofs )
	else
		hStore( vr, hLoadMem( hRegMem( addr ), vr->dtype, FALSE ) )
	end if
end sub

private sub _emitMacro _
	( _
		byval op as integer, _
		byval v1 as IRVREG ptr, _
		byval v2 as IRVREG ptr, _
		byval vr as IRVREG ptr _
	)

	'' the address is needed several times
	var ap = hRegMem( hMemAddr( hGetMem( v1 ) ) )

	select case op
	case AST_OP_VA_START
		hVaStart( ap )
	case AST_OP_VA_ARG
		hVaArg( ap, vr )
	case AST_OP_VA_COPY
		hCopy( ap, hGetMem( v2 ), iif( ctx.darwin or ctx.win, 8, 32 ) )
	end select
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' inline asm
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _emitAsmLine( byval asmtokenhead as ASTASMTOK ptr )
	dim as string ln
	dim as integer scratch = 16

	var n = asmtokenhead
	while( n )
		select case( n->type )
		case AST_ASMTOK_TEXT
			ln += *n->text
		case AST_ASMTOK_SYMB
			if( symbIsVar( n->sym ) and (ctx.naked = FALSE) ) then
				'' A variable is a memory operand, as with the C backend: "ldr x0, a" becomes
				'' "ldr x0, [x29, #-16]". "ldr x0, [a]" is accepted too.
				dim as string address
				var isglobal = hIsGlobalVar( n->sym )
				var ofs = symbGetOfs( n->sym )
				if( (isglobal = FALSE) and (ofs >= -256) and (ofs < 256) ) then
					address = "x29, #" + str( ofs )
				else
					if( scratch > 17 ) then
						errReportEx( FB_ERRMSG_INTERNAL, "more than 2 variables in an asm line" )
						exit sub
					end if
					address = "x" + str( scratch )
					if( isglobal ) then
						hLoadAddr( PREG + scratch, n->sym, 0 )
						insTB[insCount-2].flags or= INS_KEEP
						insTB[insCount-1].flags or= INS_KEEP
					else
						hLea( PREG + scratch, hFrameMem( ofs ) )
						insTB[insCount-1].flags or= INS_KEEP
					end if
					scratch += 1
				end if
				if( right( rtrim( ln ), 1 ) = "[" ) then
					ln += address
				else
					ln += "[" + address + "]"
				end if
			else
				ln += *symbGetMangledName( n->sym )
			end if
		end select
		n = n->next
	wend

	if( txtCount > ubound( txtTB ) ) then
		redim preserve txtTB(0 to txtCount * 2 + 1)
	end if
	txtTB(txtCount) = ln
	var i = hIns( NULL, INS_CALL or INS_KEEP )
	i->op = OP_RAW
	i->imm = txtCount
	txtCount += 1
	ctx.hasasm = TRUE
end sub

private sub _emitComment( byval text as zstring ptr )
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' register allocation
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

'' remove instructions whose result isn't used, count the reads and find the live ranges
private sub hFindRanges( )
	'' count reads
	for i as integer = 0 to insCount - 1
		with( insTB[i] )
			for k as integer = 1 to 3
				if( (.r(k) >= 0) and (.r(k) < PREG) ) then
					vregTB[.r(k)].reads += 1
				end if
			next
		end with
	next

	'' backwards, so that a chain of unused values disappears
	for i as integer = insCount - 1 to 0 step -1
		with( insTB[i] )
			if( ((.flags and INS_KEEP) = 0) and ((.flags and (INS_DEF or INS_RW)) <> 0) ) then
				if( .r(0) < PREG ) then
					'' (a read by the instruction that changes the same register doesn't count)
					dim as integer own = 0
					for k as integer = 1 to 3
						if( .r(k) = .r(0) ) then own += 1
					next
					if( vregTB[.r(0)].reads - own <= 0 ) then
						for k as integer = 1 to 3
							if( (.r(k) >= 0) and (.r(k) < PREG) ) then
								vregTB[.r(k)].reads -= 1
							end if
						next
						.op = OP_TEXT
						.tmpl = NULL
						.flags = 0
						for k as integer = 0 to 3
							.r(k) = NOREG
						next
						continue for
					end if
				end if
			end if
		end with
	next

	for i as integer = 0 to insCount - 1
		with( insTB[i] )
			for k as integer = 0 to 3
				if( (.r(k) >= 0) and (.r(k) < PREG) ) then
					with( vregTB[.r(k)] )
						if( .first < 0 ) then .first = i
						.last = i
					end with
				end if
			next
		end with
	next
end sub

private sub hAllocSlot( byval v as A64VREG ptr )
	v->phys = -1
	ctx.framemax += 8
	v->slot = -ctx.framemax
end sub

private sub hAllocRegs( byval usedsaved as ubyte ptr )
	'' calls(i) = number of calls before instruction i
	dim as long ptr calls = allocate( (insCount + 1) * sizeof( long ) )
	dim as integer n = 0
	for i as integer = 0 to insCount - 1
		calls[i] = n
		if( insTB[i].flags and INS_CALL ) then n += 1
	next
	calls[insCount] = n

	'' owner(class, register) = virtual register, or -1
	dim as integer owner(0 to 1, 0 to 31)
	for i as integer = 0 to 31
		owner(0, i) = -1
		owner(1, i) = -1
	next

	for i as integer = 0 to insCount - 1
		var ins = @insTB[i]

		'' values that are read here for the last time
		for k as integer = 0 to 3
			var r = ins->r(k)
			if( (r >= 0) and (r < PREG) ) then
				var v = @vregTB[r]
				if( (v->last = i) and (v->first < i) and (v->phys >= 0) ) then
					if( owner(v->rclass, v->phys) = r ) then
						owner(v->rclass, v->phys) = -1
					end if
				end if
			end if
		next

		for k as integer = 0 to 3
			var r = ins->r(k)
			if( (r >= 0) and (r < PREG) ) then
				var v = @vregTB[r]
				if( (v->first = i) and (v->phys < 0) and (v->slot = 0) ) then
					'' Result of a call that is used right by the next instruction, or value
					'' that is moved into an argument register right by the next one? Use that register.
					if( (v->last = i + 1) and ((ins->flags and INS_DEF) <> 0) and (k = 0) ) then
						var nxt = @insTB[i+1]
						if( ((ins->flags and INS_MOV) <> 0) and (ins->r(1) >= PREG) and ((nxt->flags and INS_DEF) = 0) and (nxt->op = OP_TEXT) ) then
							v->phys = ins->r(1) - PREG
							exit for
						end if
						if( ((nxt->flags and INS_MOV) <> 0) and (nxt->r(0) >= PREG) and (nxt->r(1) = r) ) then
							v->phys = nxt->r(0) - PREG
							exit for
						end if
					end if

					var crosses = (v->last > i) andalso (calls[v->last] > calls[i+1])
					dim as integer reg = -1

					if( crosses = FALSE ) then
						if( v->rclass = CLS_INT ) then
							for j as integer = 0 to ubound( intTempTB )
								if( owner(0, intTempTB(j)) < 0 ) then
									reg = intTempTB(j)
									exit for
								end if
							next
						else
							for j as integer = 0 to ubound( fpTempTB )
								if( owner(1, fpTempTB(j)) < 0 ) then
									reg = fpTempTB(j)
									exit for
								end if
							next
						end if
					end if

					if( (reg < 0) and (ctx.naked = FALSE) ) then
						var first = iif( v->rclass = CLS_INT, 19, 8 )
						var last = iif( v->rclass = CLS_INT, 28, 15 )
						for j as integer = first to last
							if( owner(v->rclass, j) < 0 ) then
								reg = j
								usedsaved[j + iif( v->rclass = CLS_INT, 0, 32 )] = TRUE
								exit for
							end if
						next
						if( reg < 0 ) then
							'' spill the value that lives the longest
							dim as integer victim = -1
							for j as integer = first to last
								if( victim < 0 orelse vregTB[owner(v->rclass, j)].last > vregTB[owner(v->rclass, victim)].last ) then
									victim = j
								end if
							next
							if( vregTB[owner(v->rclass, victim)].last > v->last ) then
								hAllocSlot( @vregTB[owner(v->rclass, victim)] )
								reg = victim
							end if
						end if
					end if

					if( reg < 0 ) then
						hAllocSlot( v )
					else
						v->phys = reg
						if( v->last > i ) then
							owner(v->rclass, reg) = r
						end if
					end if
				end if
			end if
		next
	next

	deallocate( calls )
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' writing the instructions
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hWriteMovImm( byval reg as integer, byval value as ulongint, byval size as integer )
	var r = iif( size = 8, "x", "w" ) + str( reg )
	var words = size \ 2
	if( size < 8 ) then
		value and= &hFFFFFFFFull
	end if

	'' movz or movn, depending on what has less parts
	dim as integer zeros = 0, ones = 0
	for i as integer = 0 to words - 1
		select case( (value shr (i * 16)) and &hFFFF )
		case 0 : zeros += 1
		case &hFFFF : ones += 1
		end select
	next

	dim as integer first = TRUE
	dim as ulongint skip = iif( ones > zeros, &hFFFFull, 0ull )
	for i as integer = 0 to words - 1
		dim as ulongint part = (value shr (i * 16)) and &hFFFF
		if( part <> skip ) then
			if( first ) then
				if( skip ) then
					hBody( "movn " + r + ", #" + str( part xor &hFFFF ) + iif( i, ", lsl #" + str( i * 16 ), "" ) )
				else
					hBody( "movz " + r + ", #" + str( part ) + iif( i, ", lsl #" + str( i * 16 ), "" ) )
				end if
				first = FALSE
			else
				hBody( "movk " + r + ", #" + str( part ) + iif( i, ", lsl #" + str( i * 16 ), "" ) )
			end if
		end if
	next
	if( first ) then
		hBody( iif( skip, "movn ", "movz " ) + r + ", #0" )
	end if
end sub

private function hFitsOffset( byval ofs as longint, byval size as integer ) as integer
	function = ((ofs >= -256) and (ofs <= 255)) orelse _
	           ((ofs >= 0) and ((ofs mod size) = 0) and (ofs \ size <= 4095))
end function

'' text of a memory operand; may write instructions that calculate the address into x17
private function hMemText( byval kind as integer, byval basereg as integer, byval ofs as longint, byval size as integer ) as string
	dim as string b

	select case( kind )
	case MEM_FRAME
		if( hFitsOffset( ofs, size ) ) then
			return "[x29, #" + str( ofs ) + "]"
		end if
		if( hFitsOffset( ofs + ctx.framesize, size ) ) then
			return "[sp, #" + str( ofs + ctx.framesize ) + "]"
		end if
		b = "x29"
	case MEM_SP
		if( hFitsOffset( ofs, size ) ) then
			return "[sp, #" + str( ofs ) + "]"
		end if
		b = "sp"
	case else
		if( hFitsOffset( ofs, size ) ) then
			if( ofs = 0 ) then
				return "[x" + str( basereg ) + "]"
			end if
			return "[x" + str( basereg ) + ", #" + str( ofs ) + "]"
		end if
		b = "x" + str( basereg )
	end select

	hWriteMovImm( 17, ofs, 8 )
	hBody( "add x17, " + b + ", x17" )
	function = "[x17]"
end function

private sub hWriteAddImm( byref d as string, byref b as string, byval ofs as longint )
	if( ofs = 0 ) then
		if( d <> b ) then
			hBody( "mov " + d + ", " + b )
		end if
	elseif( hIsAddImm( ofs ) ) then
		hBody( "add " + d + ", " + b + ", #" + str( ofs ) )
	elseif( (ofs < 0) andalso hIsAddImm( -ofs ) ) then
		hBody( "sub " + d + ", " + b + ", #" + str( -ofs ) )
	else
		hWriteMovImm( 17, ofs, 8 )
		if( d = "sp" ) then
			hBody( "add sp, " + b + ", x17, uxtx" )
		else
			hBody( "add " + d + ", " + b + ", x17" )
		end if
	end if
end sub

private function hLabelName( byval label as integer ) as string
	function = iif( ctx.darwin, "La64_", ".La64_" ) + str( label )
end function

private sub hWriteIns( byval ins as A64INS ptr )
	dim as integer reg(0 to 3), spilled = FALSE
	dim as integer scratch(0 to 1) = { 14, 29 }

	if( (ins->op = OP_TEXT) and (ins->tmpl = NULL) ) then
		exit sub
	end if

	'' real registers; load spilled values
	for k as integer = 3 to 0 step -1
		var r = ins->r(k)
		if( r < 0 ) then
			reg(k) = 31
		elseif( r >= PREG ) then
			reg(k) = r - PREG
		else
			var v = @vregTB[r]
			if( v->phys >= 0 ) then
				reg(k) = v->phys
			else
				if( (k = 0) and ((ins->flags and INS_RW) = 0) ) then
					'' only written, can be the same as an operand
					reg(0) = iif( v->rclass = CLS_INT, 14, 29 )
				else
					dim as integer same = -1
					for j as integer = k + 1 to 3
						if( ins->r(j) = r ) then same = j
					next
					if( same >= 0 ) then
						reg(k) = reg(same)
					else
						reg(k) = scratch(v->rclass)
						scratch(v->rclass) += 1
						var m = hMemText( MEM_FRAME, 0, v->slot, 8 )
						hBody( "ldr " + iif( v->rclass = CLS_INT, "x", "d" ) + str( reg(k) ) + ", " + m )
					end if
				end if
				if( k = 0 ) then spilled = TRUE
			end if
		end if
	next

	select case as const( ins->op )
	case OP_MOVI
		hWriteMovImm( reg(0), ins->imm, ins->size )

	case OP_LEA
		var d = "x" + str( reg(0) )
		if( ins->memkind = MEM_FRAME ) then
			if( (hIsAddImm( abs( ins->imm ) ) = FALSE) andalso hIsAddImm( ins->imm + ctx.framesize ) ) then
				hWriteAddImm( d, "sp", ins->imm + ctx.framesize )
			else
				hWriteAddImm( d, "x29", ins->imm )
			end if
		else
			hWriteAddImm( d, "x" + str( reg(3) ), ins->imm )
		end if

	case OP_LABEL
		if( ins->sym ) then
			hPut( ctx.body, *ins->sym + !":\n" )
		else
			hPut( ctx.body, hLabelName( ins->label ) + !":\n" )
		end if

	case OP_RAW
		hBody( txtTB(ins->imm) )

	case OP_BR
		dim as string target, prefix
		dim as integer cond = ins->cond
		if( ins->sym ) then
			target = *ins->sym
		else
			target = hLabelName( ins->label )
		end if
		if( ctx.far ) then
			cond xor= 1
			prefix = target
			target = "1f"
		end if
		select case( cond )
		case CC_CBZ, CC_CBNZ
			hBody( iif( cond = CC_CBZ, "cbz ", "cbnz " ) + iif( ins->size = 8, "x", "w" ) + str( reg(1) ) + ", " + target )
		case else
			hBody( "b." + *condTB(cond) + " " + target )
		end select
		if( ctx.far ) then
			hBody( "b " + prefix )
			hPut( ctx.body, !"1:\n" )
		end if

	case else
		'' nothing to copy?
		if( ((ins->flags and INS_MOV) <> 0) and (reg(0) = reg(1)) and (spilled = FALSE) ) then
			exit sub
		end if

		dim as string m
		if( ins->memkind <> MEM_NONE ) then
			m = hMemText( ins->memkind, reg(3), ins->imm, ins->size )
		end if

		dim as zstring * 32 num = any
		dim as const ubyte ptr p = cptr( const ubyte ptr, ins->tmpl )
		hPutZ( ctx.body, @!"\t" )
		do
			var start = p
			while( (*p <> 0) and (*p <> asc( "%" )) )
				p += 1
			wend
			hPutMem( ctx.body, start, p - start )
			if( *p = 0 ) then
				exit do
			end if
			select case as const( p[1] )
			case asc( "0" ) to asc( "3" )
				var n = reg(p[1] - asc( "0" ))
				var c = p[2]
				p += 1
				if( (n = 31) and ((c = asc( "x" )) or (c = asc( "w" ))) ) then
					num = chr( c ) + "zr"
				else
					num = chr( c ) + str( n )
				end if
				hPutZ( ctx.body, @num )
			case asc( "I" )
				num = str( ins->imm )
				hPutZ( ctx.body, @num )
			case asc( "U" )
				num = "0x" + hex( iif( ins->size = 8, ins->imm, ins->imm and &hFFFFFFFFll ) )
				hPutZ( ctx.body, @num )
			case asc( "S" )
				hPutSym( ctx.body, ins->sym )
			case asc( "N" )
				hPutZ( ctx.body, ins->sym )
			case asc( "M" )
				hPut( ctx.body, m )
			case asc( "C" )
				hPutZ( ctx.body, condTB(ins->cond) )
			case asc( "L" )
				hPut( ctx.body, hLabelName( ins->label ) )
			case asc( "T" )
				hPut( ctx.body, txtTB(ins->imm) )
			case asc( "F" )
				num = str( ins->label )
				hPutZ( ctx.body, @num )
			end select
			p += 2
		loop
		hPutZ( ctx.body, @!"\n" )
	end select

	if( spilled and ((ins->flags and (INS_DEF or INS_RW)) <> 0) ) then
		with( vregTB[ins->r(0)] )
			var m = hMemText( MEM_FRAME, 0, .slot, 8 )
			hBody( "str " + iif( .rclass = CLS_INT, "x", "d" ) + str( reg(0) ) + ", " + m )
		end with
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' procedures
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _procBegin( byval proc as FBSYMBOL ptr )
	proc->proc.ext->dbg.iniline = lexLineNum( )
end sub

private sub _procEnd( byval proc as FBSYMBOL ptr )
	proc->proc.ext->dbg.endline = lexLineNum( )
end sub

private sub _scopeBegin( byval s as FBSYMBOL ptr )
end sub

private sub _scopeEnd( byval s as FBSYMBOL ptr )
end sub

private sub _procAllocLocal( byval proc as FBSYMBOL ptr, byval sym as FBSYMBOL ptr )
	'' dynamic array? only the descriptor needs memory
	if( symbGetIsDynamic( sym ) ) then
		exit sub
	end if
	dim as longint ofs = any
	hAlloca( ofs, symbGetRealSize( sym ) )
	sym->ofs = ofs
end sub

private sub _procAllocArg( byval proc as FBSYMBOL ptr, byval sym as FBSYMBOL ptr )
	'' already done by _emitProcBegin()
	if( sym->ofs = 0 ) then
		dim as integer dtype = any
		dim as FBSYMBOL ptr subtype = any
		dim as longint ofs = any
		symbGetRealType( sym, dtype, subtype )
		hAlloca( ofs, symbCalcLen( dtype, subtype ) )
		sym->ofs = ofs
	end if
end sub

private sub hSaveParams( byval proc as FBSYMBOL ptr )
	dim as A64ARGSTATE st
	dim as integer vararg = FALSE
	dim as integer refcount = 0

	type REFPARAM
		src as longint
		dst as longint
		size as longint
	end type
	dim as REFPARAM ptr refs = allocate( (symbGetProcParams( proc ) + 1) * sizeof( REFPARAM ) )

	'' Windows, variable arguments: x0-x7 and the arguments on the stack are one block
	ctx.home = ctx.win andalso hIsVariadic( proc )
	st.nofp = ctx.home
	if( ctx.home ) then
		for i as integer = 0 to 7
			hStoreMem( PREG + i, hFrameMem( 16 ), FB_DATATYPE_ULONGINT, i * 8 )
		next
	end if

	'' address of the structure result
	if( symbProcReturnsOnStack( proc ) ) then
		var res = proc->proc.ext->res
		dim as longint ofs = any
		hAlloca( ofs, 8 )
		if( symbCompIsTrivial( symbGetSubtype( proc ) ) ) then
			hStoreMem( PREG + 8, hFrameMem( ofs ), FB_DATATYPE_ULONGINT )
		else
			hStoreMem( PREG + 0, hFrameMem( ofs ), FB_DATATYPE_ULONGINT )
			st.ngrn = 1
		end if
		if( res ) then
			res->ofs = ofs
		end if
	end if

	var param = symbGetProcLastParam( proc )
	while( param )
		if( symbGetParamMode( param ) = FB_PARAMMODE_VARARG ) then
			vararg = TRUE
		else
			dim as integer dtype = any
			dim as FBSYMBOL ptr subtype = any
			dim as longint ofs = any
			symbGetRealParamDtype( param, dtype, subtype )
			dim as A64ARGLOC al
			hClassifyArg( al, st, dtype, subtype, FALSE )

			if( al.kind = ARG_STACK ) then
				ofs = 16 + iif( ctx.home, 64, 0 ) + al.ofs
			elseif( ctx.home ) then
				ofs = 16 + al.reg * 8
			else
				hAlloca( ofs, iif( al.isref, 8ll, al.size ) )
				var m = hFrameMem( ofs )
				if( al.isref ) then
					hStoreMem( PREG + al.reg, m, FB_DATATYPE_ULONGINT )
				elseif( al.isudt ) then
					for i as integer = 0 to al.count - 1
						if( al.kind = ARG_FR ) then
							hStoreMem( PREG + al.reg + i, m, iif( al.elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), i * al.elemsize )
						else
							hStoreMem( PREG + al.reg + i, m, FB_DATATYPE_ULONGINT, i * 8 )
						end if
					next
				else
					hStoreMem( PREG + al.reg, m, dtype )
				end if
			end if

			'' big structure: make the copy in the own stack frame, after all registers are saved
			if( al.isref ) then
				refs[refcount].src = ofs
				hAlloca( ofs, al.size )
				refs[refcount].dst = ofs
				refs[refcount].size = al.size
				refcount += 1
			end if

			var s = symbGetParamVar( param )
			if( s ) then
				s->ofs = ofs
			end if
		end if
		param = symbGetProcPrevParam( proc, param )
	wend

	ctx.vararg = st
	if( vararg and (ctx.darwin = FALSE) and (ctx.win = FALSE) ) then
		dim as longint ofs = any
		hAlloca( ofs, 64 )
		ctx.vargr = ofs + 64
		for i as integer = st.ngrn to 7
			hStoreMem( PREG + i, hFrameMem( ofs ), FB_DATATYPE_ULONGINT, i * 8 )
		next
		hAlloca( ofs, 128 )
		ctx.varvr = ofs + 128
		for i as integer = st.nsrn to 7
			hSetMem( hIns( @"str %1q, %M", INS_KEEP, NOREG, PREG + i ), hFrameMem( ofs ), i * 16, 16 )
		next
	end if

	for i as integer = 0 to refcount - 1
		var r = hLoadMem( hFrameMem( refs[i].src ), FB_DATATYPE_ULONGINT, FALSE )
		hCopy( hFrameMem( refs[i].dst ), hRegMem( r ), refs[i].size )
	next

	deallocate( refs )
end sub

private sub _emitProcBegin( byval proc as FBSYMBOL ptr, byval initlabel as FBSYMBOL ptr )
	irhlEmitProcBegin( )

	insCount = 0
	vregCount = 0
	txtCount = 0
	ctx.inproc = TRUE
	ctx.naked = symbIsNaked( proc )
	ctx.hasasm = FALSE
	ctx.frame = 0
	ctx.framemax = 0
	ctx.outmax = 0
	ctx.scopelevel = 0
	ctx.lnum = -1

	if( ctx.naked = FALSE ) then
		hSaveParams( proc )
	end if
end sub

'' Windows: allocate memory on the stack. Blocks of a page and more need __chkstk, which touches
'' all the pages (x15 = size / 16, changes only x16 and x17).
private sub hWinAlloc( byval size as longint, byval probe as integer )
	if( size = 0 ) then
		exit sub
	end if
	if( probe ) then
		var n = size \ 16
		hBody( "mov x15, #" + str( n and &hFFFFll ) )
		hBody( ".seh_nop" )
		if( n > &hFFFFll ) then
			hBody( "movk x15, #" + str( (n shr 16) and &hFFFFll ) + ", lsl #16" )
			hBody( ".seh_nop" )
		end if
		hBody( "bl __chkstk" )
		hBody( ".seh_nop" )
		hBody( "sub sp, sp, x15, lsl #4" )
	else
		hBody( "sub sp, sp, #" + str( size ) )
	end if
	hBody( ".seh_stackalloc " + str( size ) )
end sub

private sub _emitProcEnd _
	( _
		byval proc as FBSYMBOL ptr, _
		byval initlabel as FBSYMBOL ptr, _
		byval exitlabel as FBSYMBOL ptr _
	)

	dim as ubyte saved(0 to 63)
	var pname = *symbGetMangledName( proc )
	'' Windows always needs the unwind information (.seh_*), without it exceptions end the program
	var cfi = (env.clopt.unwindinfo or env.clopt.debuginfo) and (ctx.naked = FALSE) and (ctx.win = FALSE)
	var seh = ctx.win and (ctx.naked = FALSE)

	hFindRanges( )
	hAllocRegs( @saved(0) )

	'' inline asm may change any register
	if( ctx.hasasm and (ctx.naked = FALSE) ) then
		for i as integer = 19 to 28
			saved(i) = TRUE
		next
	end if

	dim as integer savecount = 0
	for i as integer = 0 to 63
		if( saved(i) ) then savecount += 1
	next
	ctx.framesize = (ctx.framemax + savecount * 8 + ctx.outmax + 15) and (not 15ll)
	'' Windows: the frame is allocated in 2 steps
	var winframe = (ctx.framemax + savecount * 8 + 15) and (not 15ll)
	var winout = (ctx.outmax + 15) and (not 15ll)
	if( ctx.win ) then
		ctx.framesize = winframe + winout
	end if
	ctx.far = (insCount > 30000)

	'' header
	hPut( ctx.body, !"\n" )
	hBody( ".text" )
	hBody( ".p2align 2" )
	if( symbIsPrivate( proc ) = FALSE ) then
		hBody( ".globl " + pname )
	end if
	if( ctx.win ) then
		hBody( ".def " + pname )
		hBody( ".scl " + iif( symbIsPrivate( proc ), "3", "2" ) )
		hBody( ".type 32" )
		hBody( ".endef" )
		if( seh ) then
			hBody( ".seh_proc " + pname )
		end if
	elseif( ctx.darwin = FALSE ) then
		hBody( ".type " + pname + ", %function" )
	end if
	hPut( ctx.body, pname + !":\n" )

	'' prolog
	if( ctx.naked = FALSE ) then
		if( cfi ) then hBody( ".cfi_startproc" )
		if( ctx.home ) then
			hWinAlloc( 64, FALSE )
		end if
		hBody( "stp x29, x30, [sp, #-16]!" )
		if( seh ) then hBody( ".seh_save_fplr_x 16" )
		hBody( "mov x29, sp" )
		if( seh ) then hBody( ".seh_set_fp" )
		if( cfi ) then
			hBody( ".cfi_def_cfa 29, 16" )
			hBody( ".cfi_offset 29, -16" )
			hBody( ".cfi_offset 30, -8" )
		end if
		if( seh ) then
			hWinAlloc( winframe, ctx.framesize >= 4096 )
		elseif( ctx.framesize > 0 ) then
			hWriteAddImm( "sp", "sp", -ctx.framesize )
		end if
	end if

	'' saving/restoring of the registers that belong to the caller
	var saveofs = -((ctx.framemax + savecount * 8))
	dim as longint ofs = saveofs
	for i as integer = 0 to 63
		if( saved(i) ) then
			dim as string m
			if( seh ) then
				m = "[sp, #" + str( winframe + ofs ) + "]"
			else
				m = hMemText( MEM_FRAME, 0, ofs, 8 )
			end if
			hBody( "str " + iif( i < 32, "x", "d" ) + str( i and 31 ) + ", " + m )
			if( seh ) then
				hBody( iif( i < 32, ".seh_save_reg x", ".seh_save_freg d" ) + str( i and 31 ) + ", " + str( winframe + ofs ) )
			end if
			if( cfi ) then
				hBody( ".cfi_offset " + str( iif( i < 32, i, 64 + (i and 31) ) ) + ", " + str( ofs - 16 ) )
			end if
			ofs += 8
		end if
	next

	if( seh ) then
		hWinAlloc( winout, ctx.framesize >= 4096 )
		hBody( ".seh_endprologue" )
	end if

	for i as integer = 0 to insCount - 1
		hWriteIns( @insTB[i] )
	next

	'' epilog
	if( ctx.naked = FALSE ) then
		ofs = saveofs
		for i as integer = 0 to 63
			if( saved(i) ) then
				var m = hMemText( MEM_FRAME, 0, ofs, 8 )
				hBody( "ldr " + iif( i < 32, "x", "d" ) + str( i and 31 ) + ", " + m )
				ofs += 8
			end if
		next
		if( seh ) then hBody( ".seh_startepilogue" )
		if( (ctx.framesize > 0) or seh ) then
			hBody( "mov sp, x29" )
			if( seh ) then hBody( ".seh_set_fp" )
		end if
		hBody( "ldp x29, x30, [sp], #16" )
		if( seh ) then
			hBody( ".seh_save_fplr_x 16" )
			if( ctx.home ) then
				hBody( "add sp, sp, #64" )
				hBody( ".seh_stackalloc 64" )
			end if
			hBody( ".seh_endepilogue" )
		end if
		if( cfi ) then hBody( ".cfi_def_cfa 31, 0" )
		hBody( "ret" )
		if( cfi ) then hBody( ".cfi_endproc" )
		if( seh ) then hBody( ".seh_endproc" )
	end if

	if( ctx.win ) then
		if( symbIsExport( proc ) ) then
			hSection( ".drectve" )
			hFoot( $".ascii "" -export:" + pname + """" )
		end if
	elseif( ctx.darwin = FALSE ) then
		hBody( ".size " + pname + ", .-" + pname )
	end if

	ctx.inproc = FALSE
	irhlEmitProcEnd( )
end sub

private sub _emitScopeBegin( byval s as FBSYMBOL ptr )
	if( ctx.scopelevel > ubound( scopeTB ) ) then
		redim preserve scopeTB(0 to ctx.scopelevel * 2)
	end if
	scopeTB(ctx.scopelevel) = ctx.frame
	ctx.scopelevel += 1
end sub

private sub _emitScopeEnd( byval s as FBSYMBOL ptr )
	'' the memory of the variables can be used again by the next scope
	if( ctx.scopelevel > 0 ) then
		ctx.scopelevel -= 1
		ctx.frame = scopeTB(ctx.scopelevel)
	end if
end sub

private sub _emitDECL( byval sym as FBSYMBOL ptr )
end sub

private sub _emitDBG _
	( _
		byval op as integer, _
		byval proc as FBSYMBOL ptr, _
		byval lnum as integer, _
		byval filename as zstring ptr _
	)

	if( (op <> AST_OP_DBG_LINEINI) or (ctx.inproc = FALSE) ) then
		exit sub
	end if
	if( env.clopt.debuginfo = FALSE ) then
		exit sub
	end if

	if( filename ) then
		if( *filename <> ctx.lastfile ) then
			ctx.lastfile = *filename
			dim as integer n = 0
			for i as integer = 1 to ctx.filecount
				if( fileTB(i) = *filename ) then
					n = i
					exit for
				end if
			next
			if( n = 0 ) then
				ctx.filecount += 1
				n = ctx.filecount
				if( n > ubound( fileTB ) ) then
					redim preserve fileTB(0 to n * 2)
				end if
				fileTB(n) = *filename
				hPut( ctx.body, !"\t.file " + str( n ) + " """ + hReplace( filename, "\", "/" ) + !"""\n" )
			end if
			ctx.filenum = n
			ctx.lnum = -1
		end if
	end if

	if( (lnum <> ctx.lnum) and (lnum > 0) and (ctx.filenum > 0) ) then
		ctx.lnum = lnum
		var i = hIns( @".loc %F %I", INS_KEEP )
		i->label = ctx.filenum
		i->imm = lnum
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' variables
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hGetAlign( byval sym as FBSYMBOL ptr ) as integer
	dim as integer align = any
	if( symbIsRef( sym ) ) then
		align = 8
	else
		select case( symbGetType( sym ) )
		case FB_DATATYPE_STRUCT
			align = sym->subtype->udt.natalign
		case FB_DATATYPE_FIXSTR
			align = 1
		case else
			align = typeGetSize( symbGetType( sym ) )
		end select
	end if
	if( (align > 8) or (hLog2( align ) < 0) ) then
		align = 8
	end if
	function = align
end function

private sub hEmitVariable( byval sym as FBSYMBOL ptr )
	'' literal?
	if( symbGetIsLiteral( sym ) ) then
		if( symbGetIsAccessed( sym ) = FALSE ) then
			exit sub
		end if
		select case( symbGetType( sym ) )
		case FB_DATATYPE_CHAR
			hSection( ".rodata" )
			hFoot( *symbGetMangledName( sym ) + ":" )
			hFoot( !"\t.ascii """ + hAscii( hEscape( symbGetVarLitText( sym ) ) ) + $"\0""" )
		case FB_DATATYPE_WCHAR
			hSection( ".rodata" )
			hFoot( ".p2align 2" )
			hFoot( *symbGetMangledName( sym ) + ":" )
			hFoot( !"\t.ascii """ + hAscii( hEscapeW( symbGetVarLitTextW( sym ) ) ) + _
				left( $"\0\0\0\0", typeGetSize( FB_DATATYPE_WCHAR ) * 2 ) + """" )
		end select
		exit sub
	end if

	'' initialized?
	if( symbGetTypeIniTree( sym ) ) then
		if( (symbGetIsAccessed( sym ) = FALSE) and (symbIsPublic( sym ) = FALSE) ) then
			exit sub
		end if
		irhlFlushStaticInitializer( sym )
		exit sub
	end if

	'' extern is allocated in another module; of a dynamic array there's only the descriptor
	if( symbGetIsDynamic( sym ) or symbIsExtern( sym ) ) then
		exit sub
	end if

	'' zeroed
	var n = *symbGetMangledName( sym )
	var size = str( symbGetRealSize( sym ) )
	var align = hGetAlign( sym )
	if( symbIsCommon( sym ) or symbIsPublic( sym ) ) then
		hFoot( ".comm " + n + "," + size + "," + str( iif( ctx.darwin or ctx.win, hLog2( align ), align ) ) )
	elseif( ctx.darwin ) then
		hFoot( ".zerofill __DATA,__bss," + n + "," + size + "," + str( hLog2( align ) ) )
	elseif( ctx.win ) then
		hSection( ".bss" )
		hFoot( ".p2align " + str( hLog2( align ) ) )
		hFoot( n + ":" )
		hFoot( !"\t.space " + size )
	else
		hFoot( ".local " + n )
		hFoot( ".comm " + n + "," + size + "," + str( align ) )
	end if
end sub

private sub hMaybeEmitGlobalVar( byval sym as FBSYMBOL ptr )
	'' DATA descriptor arrays are handled by irForEachDataStmt()
	if( symbIsDataDesc( sym ) = FALSE ) then
		hEmitVariable( sym )
	end if
end sub

private sub _procAllocStaticVars( byval sym as FBSYMBOL ptr )
	while( sym )
		select case( symbGetClass( sym ) )
		case FB_SYMBCLASS_SCOPE
			_procAllocStaticVars( symbGetScopeSymbTbHead( sym ) )
		case FB_SYMBCLASS_VAR
			if( symbIsStatic( sym ) ) then
				hMaybeEmitGlobalVar( sym )
			end if
		end select
		sym = symbGetNext( sym )
	wend
end sub

private sub _emitVarIniBegin( byval sym as FBSYMBOL ptr )
	hSection( ".data" )
	if( symbIsPublic( sym ) ) then
		hFoot( ".globl " + *symbGetMangledName( sym ) )
	end if
	hFoot( ".p2align " + str( hLog2( hGetAlign( sym ) ) ) )
	hFoot( *symbGetMangledName( sym ) + ":" )
end sub

private sub _emitVarIniEnd( byval sym as FBSYMBOL ptr )
end sub

private sub _emitVarIniI( byval sym as FBSYMBOL ptr, byval value as longint )
	var dtype = symbGetType( sym )
	'' AST stores boolean true as -1
	if( (dtype = FB_DATATYPE_BOOLEAN) and (value <> 0) ) then
		value = 1
	end if
	if( symbIsRef( sym ) ) then
		dtype = typeAddrOf( dtype )
	end if
	select case( typeGetSize( dtype ) )
	case 1 : hFoot( !"\t.byte 0x" + hex( value, 2 ) )
	case 2 : hFoot( !"\t.short 0x" + hex( value, 4 ) )
	case 4 : hFoot( !"\t.long 0x" + hex( value, 8 ) )
	case else : hFoot( !"\t.quad 0x" + hex( value, 16 ) )
	end select
end sub

private sub _emitVarIniF( byval sym as FBSYMBOL ptr, byval value as double )
	if( symbGetType( sym ) = FB_DATATYPE_SINGLE ) then
		dim as single s = value
		hFoot( !"\t.long 0x" + hex( *cptr( ulong ptr, @s ), 8 ) )
	else
		hFoot( !"\t.quad 0x" + hex( *cptr( ulongint ptr, @value ), 16 ) )
	end if
end sub

private sub _emitVarIniOfs( byval sym as FBSYMBOL ptr, byval rhs as FBSYMBOL ptr, byval ofs as longint )
	var s = *symbGetMangledName( rhs )
	if( ofs > 0 ) then
		s += "+" + str( ofs )
	elseif( ofs < 0 ) then
		s += str( ofs )
	end if
	hFoot( !"\t.quad " + s )
end sub

private sub _emitVarIniPad( byval bytes as longint, byval fillchar as integer )
	hFoot( !"\t.space " + str( bytes ) + "," + str( fillchar ) )
end sub

private sub _emitVarIniStr _
	( _
		byval varlength as longint, _
		byval literal as zstring ptr, _
		byval litlength as longint, _
		byval noterm as integer _
	)

	'' (lengths without null terminator)
	if( varlength = 0 ) then
		hFoot( !"\t.byte 0" )
		exit sub
	end if

	dim as const zstring ptr s = any
	if( litlength > varlength ) then
		errReportWarn( FB_WARNINGMSG_LITSTRINGTOOBIG )
		s = hEscape( literal, varlength )
	else
		s = hEscape( literal )
	end if

	hFoot( !"\t.ascii """ + hAscii( s ) + iif( noterm, """", $"\0""" ) )
	if( litlength < varlength ) then
		'' fixed-length strings are padded with spaces
		hFoot( !"\t.space " + str( varlength - litlength ) + "," + iif( noterm, "32", "0" ) )
	end if
end sub

private sub _emitVarIniWstr _
	( _
		byval varlength as longint, _
		byval literal as wstring ptr, _
		byval litlength as longint _
	)

	dim as zstring ptr s = any
	var wcharsize = typeGetSize( FB_DATATYPE_WCHAR )

	if( varlength = 0 ) then
		hFoot( !"\t.space " + str( wcharsize ) + ",0" )
		exit sub
	end if

	if( litlength > varlength ) then
		errReportWarn( FB_WARNINGMSG_LITSTRINGTOOBIG )
		s = hEscapeW( literal, varlength )
	else
		s = hEscapeW( literal )
	end if

	hFoot( !"\t.ascii """ + hAscii( s ) + left( $"\0\0\0\0", wcharsize * 2 ) + """" )
	if( litlength < varlength ) then
		hFoot( !"\t.space " + str( (varlength - litlength) * wcharsize ) + ",0" )
	end if
end sub

private sub _emitVarIniScopeBegin( byval sym as FBSYMBOL ptr, byval is_array as integer )
end sub

private sub _emitVarIniScopeEnd( )
end sub

private sub _emitFbctinfBegin( )
	hSection( "." + FB_INFOSEC_NAME )
end sub

private sub _emitFbctinfString( byval s as const zstring ptr )
	hFoot( !"\t.ascii """ + hAscii( s ) + $"\0""" )
end sub

private sub _emitFbctinfEnd( )
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' module
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _init( )
	irhlInit( )
	irSetOption( IR_OPT_FPUIMMEDIATES or IR_OPT_MISSINGOPS )
end sub

private sub _end( )
	deallocate( insTB )
	insTB = NULL
	insMax = 0
	deallocate( vregTB )
	vregTB = NULL
	vregMax = 0
	deallocate( rmapTB )
	rmapTB = NULL
	rmapMax = 0
	hFreeText( ctx.body )
	hFreeText( ctx.foot )
	irhlEnd( )
end sub

private function _emitBegin( ) as integer
	if( hFileExists( env.outf.name ) ) then
		kill env.outf.name
	end if

	env.outf.num = freefile
	if( open( env.outf.name, for binary, access read write, as #env.outf.num ) <> 0 ) then
		return FALSE
	end if

	ctx.body.length = 0
	ctx.foot.length = 0
	ctx.section = ""
	ctx.darwin = (fbGetOption( FB_COMPOPT_TARGET ) = FB_COMPTARGET_DARWIN)
	ctx.win = (fbGetOption( FB_COMPOPT_TARGET ) = FB_COMPTARGET_WIN32)
	strsetInit( @ctx.refptrs, 32 )
	ctx.labelcount = 0
	ctx.inproc = FALSE
	ctx.filecount = 0
	ctx.filenum = 0
	ctx.lastfile = ""

	function = TRUE
end function

private sub hAddGlobalCtorDtor( byval proc as FBSYMBOL ptr )
	if( symbGetIsFuncPtr( proc ) orelse (symbGetProcIsEmitted( proc ) = FALSE) ) then
		exit sub
	end if

	dim as string section
	if( symbGetIsGlobalCtor( proc ) ) then
		section = iif( ctx.win, ".ctors", ".init_array" )
	elseif( symbGetIsGlobalDtor( proc ) ) then
		section = iif( ctx.win, ".dtors", ".fini_array" )
	else
		exit sub
	end if

	'' same names as gcc uses, the linker sorts them
	var priority = symbGetProcPriority( proc )
	if( (priority <> 0) and (ctx.darwin = FALSE) ) then
		'' .ctors is used from the end to the start
		if( ctx.win ) then
			priority = 65535 - priority
		end if
		section += "." + right( "0000" + str( priority ), 5 )
	end if

	hSection( section )
	hFoot( ".p2align 3" )
	hFoot( !"\t.quad " + *symbGetMangledName( proc ) )
end sub

private sub _emitEnd( )
	symbForEachGlobal( FB_SYMBCLASS_VAR, @hMaybeEmitGlobalVar )
	'' DATA array initializers can reference globals by taking their address,
	'' so they must be emitted after the other global declarations.
	irForEachDataStmt( @hEmitVariable )
	symbForEachGlobal( FB_SYMBCLASS_PROC, @hAddGlobalCtorDtor )

	if( ctx.win ) then
		var s = cptr( TSTRSETITEM ptr, listGetHead( @ctx.refptrs.list ) )
		while( s )
			hFoot( $".section .rdata$.refptr." + s->s + $",""dr"",discard,.refptr." + s->s )
			hFoot( ".p2align 3" )
			hFoot( ".globl .refptr." + s->s )
			hFoot( ".refptr." + s->s + ":" )
			hFoot( !"\t.quad " + s->s )
			s = listGetNext( s )
		wend
	elseif( ctx.darwin = FALSE ) then
		hFoot( ".section .note.GNU-stack,"""",%progbits" )
	end if

	if( ctx.body.length > 0 ) then
		if( put( #env.outf.num, , *ctx.body.p, ctx.body.length ) <> 0 ) then
		end if
	end if
	if( ctx.foot.length > 0 ) then
		if( put( #env.outf.num, , *ctx.foot.p, ctx.foot.length ) <> 0 ) then
		end if
	end if

	if( close( #env.outf.num ) <> 0 ) then
		'' ...
	end if
	env.outf.num = 0
	strsetEnd( @ctx.refptrs )
end sub

private function _getOptionValue( byval opt as IR_OPTIONVALUE ) as integer
	select case opt
	case IR_OPTIONVALUE_MAXMEMBLOCKLEN
		return 0
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
	end select
end function

private function _supportsOp( byval op as integer, byval dtype as integer ) as integer
	select case as const( op )
	case AST_OP_SGN
		function = (typeGetClass( dtype ) <> FB_DATACLASS_FPOINT)
	case AST_OP_RSQRT, AST_OP_RCP
		function = FALSE
	case else
		function = TRUE
	end select
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

dim shared as IR_VTBL irgasarm64_vtbl = _
( _
	@_init, _
	@_end, _
	@_emitBegin, _
	@_emitEnd, _
	@_getOptionValue, _
	@_supportsOp, _
	@_procBegin, _
	@_procEnd, _
	@_procAllocArg, _
	@_procAllocLocal, _
	NULL, _
	@_scopeBegin, _
	@_scopeEnd, _
	@_procAllocStaticVars, _
	@_emitConvert, _
	@_emitLabel, _
	@_emitLabel, _
	NULL, _
	@_emitProcBegin, _
	@_emitProcEnd, _
	@_emitPushArg, _
	@_emitAsmLine, _
	@_emitComment, _
	@_emitBop, _
	@_emitUop, _
	@_emitStore, _
	@_emitSpillRegs, _
	@_emitLoad, _
	@_emitLoadRes, _
	NULL, _
	@_emitAddr, _
	@_emitCall, _
	@_emitCallPtr, _
	NULL, _
	@_emitJumpPtr, _
	@_emitBranch, _
	@_emitJmpTb, _
	@_emitMem, _
	@_emitMacro, _
	@_emitScopeBegin, _
	@_emitScopeEnd, _
	@_emitDECL, _
	@_emitDBG, _
	@_emitVarIniBegin, _
	@_emitVarIniEnd, _
	@_emitVarIniI, _
	@_emitVarIniF, _
	@_emitVarIniOfs, _
	@_emitVarIniStr, _
	@_emitVarIniWstr, _
	@_emitVarIniPad, _
	@_emitVarIniScopeBegin, _
	@_emitVarIniScopeEnd, _
	@_emitFbctinfBegin, _
	@_emitFbctinfString, _
	@_emitFbctinfEnd, _
	@irhlAllocVreg, _
	@irhlAllocVrImm, _
	@irhlAllocVrImmF, _
	@irhlAllocVrVar, _
	@irhlAllocVrIdx, _
	@irhlAllocVrPtr, _
	@irhlAllocVrOfs, _
	@_setVregDataType, _
	NULL, _
	NULL, _
	NULL, _
	NULL _
)
