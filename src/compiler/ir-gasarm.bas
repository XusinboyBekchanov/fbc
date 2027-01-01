''
'' IR interface for emitting 32-bit ARM assembly, for the GNU assembler
''
'' -gen gas selects this backend when the CPU is a 32-bit ARM (ir-tac.bas/emit_x86.bas are
'' for x86 only). It is made like ir-gasarm64.bas:
''
'' - Every procedure is collected first as a list of machine instructions (ARMINS) with
''   virtual registers, and is written out in _emitProcEnd(): then the live range of every
''   virtual register is known, a linear scan gives it a real register (or a stack slot),
''   and the size of the stack frame is known too.
''
'' - An instruction is a template text, for example "add %0r, %1r, %2r":
''     %0r %0d %0s              operand 0..3 as core, D or S register
''     %I  the immediate        %S  the symbol name      %M  the memory operand
''     %C  the condition        %L  internal label       %T  text from txtTB()
''   One template is one machine instruction: it reads all its operands before it writes
''   operand 0. So the result can share a register with an operand that ends there.
''
'' - Variables always live in memory, registers only hold the values of expressions.
''
'' - 8 and 16 bit values are sign/zero extended to 32 bits, boolean is 0 or 1. A LONGINT is a
''   pair of virtual registers with consecutive numbers: r = lower half, r + 1 = upper half.
''
'' Registers:
''   r0-r3, d0-d7     arguments/results, and values that don't live across a call
''   r4-r10, d8-d13   values that live across a call (saved by the prolog)
''   r11              frame pointer
''   r12, r14         loading/storing of spilled values, offsets that don't fit
''   d14, d15         loading/storing of spilled values
''
'' Stack frame (r11 = frame pointer):
''   r11+8...         (procedures with variable arguments: r0-r3, 16 bytes)
''                    arguments passed on the stack
''   r11+0            saved r11, r14
''   below            saved r4-r10, d8-d15
''                    variables, temporary structures, spilled values
''   sp+0...          arguments on the stack for the called procedures
''
'' The number of saved registers is only known at the end, so the offsets of the variables
'' are given without them (negative offsets), and hMemText() adds their size.
''
'' ABI: AAPCS with SINGLE/DOUBLE in VFP registers ("hard float", arm-linux-gnueabihf), or in
'' core registers on Android (armeabi-v7a, "softfp"). Needs at least ARMv6 with VFPv2.
''
'' LDR/STR can access unaligned memory, VLDR/VSTR can't. So SINGLE/DOUBLE are only loaded
'' directly if the address is known to be a multiple of 4 (packed structures, pointers).
''

#include once "fb.bi"
#include once "fbint.bi"
#include once "ir.bi"
#include once "rtl.bi"
#include once "flist.bi"
#include once "lex.bi"
#include once "ir-private.bi"
#include once "crt/string.bi"

'' physical registers as operands of an instruction
const PREG      = &h40000000
const PREG_IP   = PREG + 12
const PREG_LR   = PREG + 14
const PREG_S    = PREG + &h100
const PREG_D    = PREG + &h200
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
	INS_DEF2    = &h20  '' operand 1 is written too
end enum

enum
	OP_TEXT = 0         '' template
	OP_MOVI             '' operand 0 = immediate
	OP_LEA              '' operand 0 = address of the memory operand
	OP_ADDR             '' operand 0 = address of a symbol + immediate
	OP_ADR              '' operand 0 = address of the internal label (jump table of imm bytes)
	OP_LABEL
	OP_RAW              '' inline asm etc., text in txtTB()
end enum

enum
	MEM_NONE = 0
	MEM_FRAME           '' r11 + ofs
	MEM_REG             '' operand 3 + ofs
	MEM_SP              '' sp + ofs (outgoing arguments)
end enum

'' biggest offsets
const RANGE_WORD = 4095
const RANGE_HALF = 255
const RANGE_VFP  = 1020

enum
	CC_EQ = 0, CC_NE, CC_HS, CC_LO, CC_MI, CC_PL, CC_VS, CC_VC
	CC_HI, CC_LS, CC_GE, CC_LT, CC_GT, CC_LE
end enum

type ARMMEM
	kind        as integer
	breg        as integer
	ofs         as longint
	aligned     as integer              '' breg is a multiple of 4
end type

type ARMINS
	op          as long
	flags       as long
	tmpl        as const zstring ptr
	r(0 to 3)   as long
	cond        as long
	memkind     as long
	range       as long                 '' biggest offset of the memory operand
	usesint     as ulong                '' INS_CALL: core registers with arguments
	usesfp      as ulong                '' INS_CALL: S registers with arguments
	label       as long                 '' internal label, 0 = use sym
	isexternal  as long                 '' OP_ADDR
	imm         as longint
	sym         as const zstring ptr
end type

type ARMVREG
	rclass      as long
	first       as long
	last        as long
	reads       as long
	phys        as long                 '' number of the real register (D register), or -1
	slot        as longint              '' stack slot, if spilled
end type

'' what an IRVREG of type REG is
type ARMRMAP
	reg         as long                 '' virtual register
	ismem       as long                 '' it's a structure in the stack frame instead
	ofs         as longint
	dtype       as integer
end type

type ARMTEXT
	p           as ubyte ptr
	length      as integer
	size        as integer
end type

type ARMARGSTATE
	nofp        as integer              '' SINGLE/DOUBLE are passed like integers
	ngrn        as integer              '' next core register
	sused       as ulong                '' used S registers
	sfull       as integer              '' no more arguments in S registers
	stk         as longint              '' bytes on stack
end type

enum
	ARG_GR = 0
	ARG_FR
	ARG_STACK
	ARG_SPLIT                           '' structure in core registers and on the stack
end enum

type ARMARGLOC
	kind        as integer
	reg         as integer              '' number of the first core/S register
	count       as integer              '' number of registers, ARG_FR: number of elements
	elemsize    as integer              '' ARG_FR: 4 or 8
	ofs         as longint              '' ARG_STACK
	size        as longint              '' size of the value
	isudt       as integer
end type

type ARMCTX
	body        as ARMTEXT
	foot        as ARMTEXT
	section     as string
	hard        as integer              '' SINGLE/DOUBLE are passed in VFP registers
	v7          as integer              '' movw/movt, VFPv3
	pic         as integer
	labelcount  as integer

	'' literal pool
	lines       as integer              '' number of instructions written
	poolstart   as integer              '' where the first waiting constant was used
	poolcount   as integer

	'' current procedure
	inproc      as integer
	naked       as integer
	hasasm      as integer
	fpspilled   as integer
	frame       as longint              '' bytes used for variables at the moment
	framemax    as longint
	outmax      as longint              '' bytes for outgoing arguments
	shift       as longint              '' bytes of the saved registers below r11
	framesize   as longint              '' final size, sp = r11 - framesize
	scopelevel  as integer
	vararg      as ARMARGSTATE
	resint      as ulong                '' registers with the result of the procedure
	resfp       as ulong
	resnofp     as integer

	'' debug info
	lnum        as integer
	filenum     as integer
	lastfile    as string
	filecount   as integer
end type

declare sub _emitVarIniEnd( byval sym as FBSYMBOL ptr )
declare function hLoad( byval v as IRVREG ptr ) as integer
declare function hLoad32( byval v as IRVREG ptr ) as integer
declare sub hLea( byval r as integer, byref m as ARMMEM )
declare sub hStoreMem( byval r as integer, byref m as ARMMEM, byval dtype as integer, byval ofs as longint = 0 )

dim shared as ARMCTX ctx
dim shared as ARMINS ptr insTB
dim shared as integer insCount, insMax
dim shared as ARMVREG ptr vregTB
dim shared as integer vregCount, vregMax
dim shared as ARMRMAP ptr rmapTB
dim shared as integer rmapMax
redim shared as string txtTB(0 to 15)
dim shared as integer txtCount
redim shared as longint scopeTB(0 to 63)
redim shared as string fileTB(0 to 15)
redim shared as string poolTB(0 to 63)
redim shared as integer poolLabelTB(0 to 63)

dim shared as const zstring ptr condTB(0 to 13) = _
{ _
	@"eq", @"ne", @"hs", @"lo", @"mi", @"pl", @"vs", @"vc", _
	@"hi", @"ls", @"ge", @"lt", @"gt", @"le" _
}

'' registers for values, in the order they are tried
dim shared as byte intRegTB(0 to 10) = { 3, 2, 1, 0, 4, 5, 6, 7, 8, 9, 10 }
dim shared as byte fpRegTB(0 to 13) = { 7, 6, 5, 4, 3, 2, 1, 0, 8, 9, 10, 11, 12, 13 }

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' text output
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hPutMem( byref t as ARMTEXT, byval s as const any ptr, byval length as integer )
	if( t.length + length > t.size ) then
		t.size = (t.length + length) * 2 + 65536
		t.p = reallocate( t.p, t.size )
	end if
	memcpy( t.p + t.length, s, length )
	t.length += length
end sub

private sub hPutZ( byref t as ARMTEXT, byval s as const zstring ptr )
	hPutMem( t, s, len( *s ) )
end sub

private sub hPut( byref t as ARMTEXT, byref s as string )
	hPutMem( t, strptr( s ), len( s ) )
end sub

'' A procedure or variable with the name of a register ("x1", "S2") must be quoted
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

private sub hFreeText( byref t as ARMTEXT )
	deallocate( t.p )
	t.p = NULL
	t.length = 0
	t.size = 0
end sub

'' line of the current procedure
private sub hBody( byref s as string )
	hPut( ctx.body, !"\t" + s + !"\n" )
	ctx.lines += 1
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
	if( left( section, 11 ) = ".init_array" ) then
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
		vregTB = reallocate( vregTB, vregMax * sizeof( ARMVREG ) )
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

'' 2 registers for a LONGINT, returns the one for the lower half
private function hNewPair( ) as integer
	function = hNewReg( CLS_INT )
	hNewReg( CLS_INT )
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
	) as ARMINS ptr

	if( insCount >= insMax ) then
		insMax = insMax * 2 + 1024
		insTB = reallocate( insTB, insMax * sizeof( ARMINS ) )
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
	i->range = RANGE_WORD
	i->usesint = 0
	i->usesfp = 0
	i->label = 0
	i->isexternal = FALSE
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

private sub hMovImm( byval r as integer, byval value as longint )
	var i = hIns( NULL, INS_DEF, r )
	i->op = OP_MOVI
	i->imm = value and &hFFFFFFFFll
end sub

private function hConstReg( byval value as longint ) as integer
	var r = hNewReg( CLS_INT )
	hMovImm( r, value )
	function = r
end function

private function hConstPair( byval value as longint ) as integer
	var r = hNewPair( )
	hMovImm( r, value )
	hMovImm( r + 1, value shr 32 )
	function = r
end function

private sub hMovTo( byval dst as integer, byval r as integer )
	hIns( @"mov %0r, %1r", INS_DEF or INS_MOV, dst, r )
end sub

'' 64-bit value from 2 registers
private function hMakePair( byval lo as integer, byval hi as integer ) as integer
	if( hi = lo + 1 ) then
		return lo
	end if
	var r = hNewPair( )
	hMovTo( r, lo )
	hMovTo( r + 1, hi )
	function = r
end function

'' 64-bit operation on 2 pairs, the first instruction gives a carry to the second one
private function hCarryOp _
	( _
		byval tlo as const zstring ptr, _
		byval thi as const zstring ptr, _
		byval a as integer, _
		byval b as integer = NOREG, _
		byval imm as longint = 0 _
	) as integer
	var r = hNewPair( )
	hIns( tlo, INS_DEF or INS_KEEP, r, a, b )->imm = imm
	hIns( thi, INS_DEF or INS_KEEP, r + 1, a + 1, iif( b = NOREG, NOREG, b + 1 ) )
	function = r
end function

'' the same operation on both halves
private function hPairOp _
	( _
		byval tmpl as const zstring ptr, _
		byval a as integer, _
		byval b as integer = NOREG _
	) as integer
	var r = hNewPair( )
	hIns( tmpl, INS_DEF, r, a, b )
	hIns( tmpl, INS_DEF, r + 1, a + 1, iif( b = NOREG, NOREG, b + 1 ) )
	function = r
end function

'' 0 or istrue, depending on the flags
private function hCondValue( byval cond as integer, byval istrue as integer ) as integer
	var r = hConstReg( 0 )
	hIns( iif( istrue = 1, @"mov%C %0r, #1", @"mvn%C %0r, #0" ), INS_RW, r )->cond = cond
	function = r
end function

private function hNewLabel( ) as integer
	ctx.labelcount += 1
	function = ctx.labelcount
end function

private sub hEmitLabelNum( byval label as integer )
	var i = hIns( NULL, INS_KEEP )
	i->op = OP_LABEL
	i->label = label
end sub

private sub hBranch( byval cond as integer, byval label as integer, byval sym as FBSYMBOL ptr )
	dim as ARMINS ptr i = any
	if( sym ) then
		i = hIns( @"b%C %S", INS_KEEP )
		i->sym = symbGetMangledName( sym )
	else
		i = hIns( @"b%C %L", INS_KEEP )
		i->label = label
	end if
	i->cond = cond
end sub

private sub hJump( byval label as integer, byval sym as FBSYMBOL ptr )
	dim as ARMINS ptr i = any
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

private function hIsHardFloat( ) as integer
	function = (fbGetOption( FB_COMPOPT_TARGET ) <> FB_COMPTARGET_ANDROID)
end function

'' Used by symb-struct.bas: can this trivial structure be returned in registers?
function irGasArmIsReturnedInRegs( byval sym as FBSYMBOL ptr ) as integer
	dim as integer elemsize = any
	function = (sym->lgt <= 4) orelse (hIsHardFloat( ) andalso (hGetHFA( sym, elemsize ) > 0))
end function

private function hStructAlign( byval sym as FBSYMBOL ptr ) as integer
	'' FIELD = N can only decrease the alignment
	function = sym->udt.natalign
	if( (sym->udt.align > 0) and (sym->udt.align < sym->udt.natalign) ) then
		function = sym->udt.align
	end if
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' operands
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hSetReg( byval v as IRVREG ptr, byval r as integer )
	if( v->reg >= rmapMax ) then
		rmapMax = v->reg * 2 + 1024
		rmapTB = reallocate( rmapTB, rmapMax * sizeof( ARMRMAP ) )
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

'' Can the symbol be in another module or library? Then PIC loads its address from the GOT.
private function hIsExternal( byval sym as FBSYMBOL ptr ) as integer
	if( symbIsLabel( sym ) ) then
		function = FALSE
	elseif( symbIsProc( sym ) ) then
		function = not symbIsPrivate( sym )
	else
		function = (symbGetAttrib( sym ) and _
			(FB_SYMBATTRIB_COMMON or FB_SYMBATTRIB_PUBLIC or FB_SYMBATTRIB_EXTERN)) <> 0
	end if
end function

private sub hLoadAddr( byval r as integer, byval sym as FBSYMBOL ptr, byval ofs as longint )
	var i = hIns( NULL, INS_DEF, r )
	i->op = OP_ADDR
	i->sym = symbGetMangledName( sym )
	i->imm = *cptr( long ptr, @ofs )
	i->isexternal = hIsExternal( sym )
end sub

private function hSymAddr( byval sym as FBSYMBOL ptr, byval ofs as longint ) as integer
	var r = hNewReg( CLS_INT )
	hLoadAddr( r, sym, ofs )
	function = r
end function

private sub hSetMem( byval i as ARMINS ptr, byref m as ARMMEM, byval ofs as longint, byval range as integer )
	i->memkind = m.kind
	i->r(3) = m.breg
	i->imm = m.ofs + ofs
	i->range = range
end sub

private function hFrameMem( byval ofs as longint ) as ARMMEM
	dim as ARMMEM m
	m.kind = MEM_FRAME
	m.breg = NOREG
	m.ofs = ofs
	m.aligned = TRUE
	function = m
end function

private function hRegMem( byval r as integer, byval ofs as longint = 0, byval aligned as integer = FALSE ) as ARMMEM
	dim as ARMMEM m
	m.kind = MEM_REG
	m.breg = r
	m.ofs = *cptr( long ptr, @ofs )
	m.aligned = aligned
	function = m
end function

private function hSpMem( byval ofs as longint ) as ARMMEM
	dim as ARMMEM m
	m.kind = MEM_SP
	m.breg = NOREG
	m.ofs = ofs
	m.aligned = TRUE
	function = m
end function

'' Is a variable aligned to at least 4 bytes, so that VLDR/VSTR can be used?
private function hIsAlignedVar( byval sym as FBSYMBOL ptr, byval isindexed as integer ) as integer
	select case( typeGetDtAndPtrOnly( symbGetType( sym ) ) )
	case FB_DATATYPE_STRUCT
		function = (hStructAlign( sym->subtype ) >= 4)
	case FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE, FB_DATATYPE_LONGINT, FB_DATATYPE_ULONGINT
		function = TRUE
	case else
		function = (isindexed = FALSE) and (typeGetSize( symbGetType( sym ) ) >= 4)
	end select
end function

'' memory that a vreg stands for
private function hGetMem( byval v as IRVREG ptr ) as ARMMEM
	select case as const( v->typ )
	case IR_VREGTYPE_VAR, IR_VREGTYPE_IDX, IR_VREGTYPE_PTR
		if( v->sym = NULL ) then
			if( v->vidx ) then
				return hRegMem( hLoad32( v->vidx ), v->ofs )
			end if
			'' absolute address
			return hRegMem( hConstReg( v->ofs ) )
		end if

		var aligned = hIsAlignedVar( v->sym, (v->vidx <> NULL) )

		if( hIsGlobalVar( v->sym ) ) then
			var breg = hSymAddr( v->sym, 0 )
			if( v->vidx ) then
				breg = hInt( @"add %0r, %1r, %2r", breg, hLoad32( v->vidx ) )
			end if
			return hRegMem( breg, v->ofs, aligned )
		end if

		if( v->vidx ) then
			var breg = hNewReg( CLS_INT )
			var idx = hLoad32( v->vidx )
			hLea( breg, hFrameMem( v->ofs ) )
			return hRegMem( hInt( @"add %0r, %1r, %2r", breg, idx ), 0, aligned and ((v->ofs and 3) = 0) )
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
				hStoreMem( .reg, m, .dtype )
			else
				hStoreMem( .reg, m, iif( typeGetSize( .dtype ) = 8, FB_DATATYPE_ULONGINT, FB_DATATYPE_ULONG ) )
			end if
			return m
		end with

	case IR_VREGTYPE_OFS
		return hRegMem( hSymAddr( v->sym, 0 ), v->ofs )

	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
	end select
end function

private sub hLea( byval r as integer, byref m as ARMMEM )
	var i = hIns( NULL, INS_DEF, r )
	i->op = OP_LEA
	hSetMem( i, m, 0, RANGE_WORD )
end sub

private function hMemAddr( byref m as ARMMEM ) as integer
	if( (m.kind = MEM_REG) and (m.ofs = 0) ) then
		return m.breg
	end if
	var r = hNewReg( CLS_INT )
	hLea( r, m )
	function = r
end function

private function hCanUseVfp( byref m as ARMMEM, byval ofs as longint ) as integer
	function = m.aligned and (((m.ofs + ofs) and 3) = 0)
end function

private sub hLoadMemTo _
	( _
		byval r as integer, _
		byref m as ARMMEM, _
		byval dtype as integer, _
		byval ofs as longint = 0 _
	)

	dim as const zstring ptr t = any
	dim as integer size = typeGetSize( dtype ), range = RANGE_WORD

	if( hIsFp( dtype ) ) then
		if( hCanUseVfp( m, ofs ) ) then
			t = iif( size = 4, @"vldr %0s, %M", @"vldr %0d, %M" )
			range = RANGE_VFP
		else
			var lo = hNewReg( CLS_INT )
			hLoadMemTo( lo, m, FB_DATATYPE_ULONG, ofs )
			if( size = 4 ) then
				hIns( @"vmov %0s, %1r", INS_DEF, r, lo )
			else
				var hi = hNewReg( CLS_INT )
				hLoadMemTo( hi, m, FB_DATATYPE_ULONG, ofs + 4 )
				hIns( @"vmov %0d, %1r, %2r", INS_DEF, r, lo, hi )
			end if
			exit sub
		end if
	else
		var issgn = hIsSigned( dtype )
		select case( size )
		case 1
			if( issgn ) then
				t = @"ldrsb %0r, %M"
				range = RANGE_HALF
			else
				t = @"ldrb %0r, %M"
			end if
		case 2
			t = iif( issgn, @"ldrsh %0r, %M", @"ldrh %0r, %M" )
			range = RANGE_HALF
		case 4
			t = @"ldr %0r, %M"
		case else
			hLoadMemTo( r, m, FB_DATATYPE_ULONG, ofs )
			hLoadMemTo( r + 1, m, FB_DATATYPE_ULONG, ofs + 4 )
			exit sub
		end select
	end if

	hSetMem( hIns( t, INS_DEF, r ), m, ofs, range )
end sub

'' new register(s) for a value
private function hNewValue( byval dtype as integer ) as integer
	if( hIsFp( dtype ) ) then
		function = hNewReg( CLS_FP )
	elseif( typeGetSize( dtype ) = 8 ) then
		function = hNewPair( )
	else
		function = hNewReg( CLS_INT )
	end if
end function

private function hLoadMem _
	( _
		byref m as ARMMEM, _
		byval dtype as integer, _
		byval ofs as longint = 0 _
	) as integer
	var r = hNewValue( dtype )
	hLoadMemTo( r, m, dtype, ofs )
	function = r
end function

private sub hStoreMem( byval r as integer, byref m as ARMMEM, byval dtype as integer, byval ofs as longint = 0 )
	dim as const zstring ptr t = any
	dim as integer size = typeGetSize( dtype ), range = RANGE_WORD
	if( hIsFp( dtype ) ) then
		if( hCanUseVfp( m, ofs ) ) then
			t = iif( size = 4, @"vstr %1s, %M", @"vstr %1d, %M" )
			range = RANGE_VFP
		else
			var lo = hNewReg( CLS_INT )
			if( size = 4 ) then
				hIns( @"vmov %0r, %1s", INS_DEF, lo, r )
			else
				var hi = hNewReg( CLS_INT )
				hIns( @"vmov %0r, %1r, %2d", INS_DEF or INS_DEF2, lo, hi, r )
				hStoreMem( hi, m, FB_DATATYPE_ULONG, ofs + 4 )
			end if
			hStoreMem( lo, m, FB_DATATYPE_ULONG, ofs )
			exit sub
		end if
	else
		select case( size )
		case 1
			t = @"strb %1r, %M"
		case 2
			t = @"strh %1r, %M"
			range = RANGE_HALF
		case 4
			t = @"str %1r, %M"
		case else
			hStoreMem( r, m, FB_DATATYPE_ULONG, ofs )
			hStoreMem( r + 1, m, FB_DATATYPE_ULONG, ofs + 4 )
			exit sub
		end select
	end if
	hSetMem( hIns( t, INS_KEEP, NOREG, r ), m, ofs, range )
end sub

'' bring an integer value into the form that the dtype (not 64-bit) needs
private function hNormalize( byval r as integer, byval dtype as integer ) as integer
	var issgn = hIsSigned( dtype )
	select case( typeGetSize( dtype ) )
	case 1
		function = hInt( iif( issgn, @"sxtb %0r, %1r", @"uxtb %0r, %1r" ), r )
	case 2
		function = hInt( iif( issgn, @"sxth %0r, %1r", @"uxth %0r, %1r" ), r )
	case else
		function = r
	end select
end function

'' extend to 64 bits
private function hWiden( byval r as integer, byval dtype as integer ) as integer
	if( typeGetSize( dtype ) = 8 ) then
		return r
	end if
	var p = hNewPair( )
	hMovTo( p, r )
	if( hIsSigned( dtype ) ) then
		hIns( @"asr %0r, %1r, #31", INS_DEF, p + 1, r )
	else
		hMovImm( p + 1, 0 )
	end if
	function = p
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

private function hAddText( byref s as string ) as integer
	if( txtCount > ubound( txtTB ) ) then
		redim preserve txtTB(0 to txtCount * 2 + 1)
	end if
	txtTB(txtCount) = s
	function = txtCount
	txtCount += 1
end function

private function hLoadFpImm( byval value as double, byval dtype as integer ) as integer
	var r = hNewReg( CLS_FP )
	var issingle = (typeGetSize( dtype ) = 4)
	if( issingle ) then
		value = csng( value )
	end if

	if( ctx.v7 andalso hIsFmovImm( value ) ) then
		dim as string s = str( value )
		if( instr( s, "." ) = 0 ) then
			s += ".0"
		end if
		hIns( iif( issingle, @"vmov.f32 %0s, #%T", @"vmov.f64 %0d, #%T" ), INS_DEF, r )->imm = hAddText( s )
	elseif( issingle ) then
		dim as single s = value
		hIns( @"vmov %0s, %1r", INS_DEF, r, hConstReg( *cptr( ulong ptr, @s ) ) )
	else
		var bits = *cptr( longint ptr, @value )
		var lo = hConstReg( bits )
		var hi = lo
		if( (bits and &hFFFFFFFFll) <> ((bits shr 32) and &hFFFFFFFFll) ) then
			hi = hConstReg( bits shr 32 )
		end if
		hIns( @"vmov %0d, %1r, %2r", INS_DEF, r, lo, hi )
	end if
	function = r
end function

'' Value of a vreg; want = 0: in the form of its dtype, 4: lower 32 bits, 8: integers extended to 64 bits
private function hLoadEx( byval v as IRVREG ptr, byval want as integer ) as integer
	dim as integer r = any
	var size = typeGetSize( v->dtype )

	select case as const( v->typ )
	case IR_VREGTYPE_IMM
		if( hIsFp( v->dtype ) ) then
			return hLoadFpImm( v->value.f, v->dtype )
		end if
		if( want = 0 ) then
			want = iif( size = 8, 8, 4 )
		end if
		return iif( want = 8, hConstPair( hImmValue( v ) ), hConstReg( hImmValue( v ) ) )

	case IR_VREGTYPE_OFS
		r = hSymAddr( v->sym, v->ofs )
		if( want = 8 ) then
			r = hWiden( r, FB_DATATYPE_ULONG )
		end if
		return r

	case IR_VREGTYPE_REG
		with( rmapTB[v->reg] )
			if( .ismem = FALSE ) then
				r = .reg
				if( hIsFp( v->dtype ) ) then
					return r
				end if
				var regsize = typeGetSize( .dtype )
				if( size = 8 ) then
					if( want <> 4 ) then
						r = hWiden( r, .dtype )
					end if
					return r
				end if
				if( (size < 4) and ((size <> regsize) or (hIsSigned( v->dtype ) <> hIsSigned( .dtype ))) ) then
					r = hNormalize( r, v->dtype )
				end if
				if( want = 8 ) then
					r = hWiden( r, v->dtype )
				end if
				return r
			end if
		end with
	end select

	if( hIsFp( v->dtype ) ) then
		return hLoadMem( hGetMem( v ), v->dtype )
	end if
	if( (want = 4) and (size = 8) ) then
		return hLoadMem( hGetMem( v ), FB_DATATYPE_ULONG )
	end if
	r = hLoadMem( hGetMem( v ), v->dtype )
	if( want = 8 ) then
		r = hWiden( r, v->dtype )
	end if
	function = r
end function

private function hLoad( byval v as IRVREG ptr ) as integer
	function = hLoadEx( v, 0 )
end function

private function hLoad32( byval v as IRVREG ptr ) as integer
	function = hLoadEx( v, 4 )
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' calls of C functions
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

'' args: number of core registers with arguments
private sub hCallName( byval s as const zstring ptr, byval args as integer, byval usesfp as ulong = 0 )
	var i = hIns( @"bl %S", INS_CALL or INS_KEEP )
	i->sym = s
	i->usesint = (1 shl args) - 1
	i->usesfp = usesfp
end sub

'' result of a call in core registers
private function hResult32( byval reg as integer = 0 ) as integer
	var r = hNewReg( CLS_INT )
	hMovTo( r, PREG + reg )
	function = r
end function

private function hResult64( byval reg as integer = 0 ) as integer
	var r = hNewPair( )
	hMovTo( r, PREG + reg )
	hMovTo( r + 1, PREG + reg + 1 )
	function = r
end function

private sub hMovTo64( byval dst as integer, byval r as integer )
	hMovTo( dst, r )
	hMovTo( dst + 1, r + 1 )
end sub

'' SINGLE/DOUBLE between VFP and core registers
private sub hFpToCore( byval dst as integer, byval r as integer, byval dtype as integer )
	if( typeGetSize( dtype ) = 4 ) then
		hIns( @"vmov %0r, %1s", INS_DEF, dst, r )
	else
		hIns( @"vmov %0r, %1r, %2d", INS_DEF or INS_DEF2, dst, dst + 1, r )
	end if
end sub

private function hCoreToFp( byval src as integer, byval dtype as integer ) as integer
	if( typeGetSize( dtype ) = 4 ) then
		function = hFp( @"vmov %0s, %1r", src )
	else
		function = hFp( @"vmov %0d, %1r, %2r", src, src + 1 )
	end if
end function

private sub hMovFp( byval dst as integer, byval r as integer, byval dtype as integer )
	hIns( iif( typeGetSize( dtype ) = 4, @"vmov.f32 %0s, %1s", @"vmov.f64 %0d, %1d" ), INS_DEF or INS_MOV, dst, r )
end sub

'' physical VFP register for the argument/element n of a dtype
private function hFpPreg( byval sreg as integer, byval size as integer ) as integer
	function = iif( size = 4, PREG_S + sreg, PREG_D + (sreg shr 1) )
end function

'' function of the C library with 1 or 2 SINGLE/DOUBLE arguments
private sub hDoCallMath( byval fname as const zstring ptr, byval dtype as integer, byval a as integer, byval b as integer = NOREG )
	var size = typeGetSize( dtype )
	var words = size \ 4
	if( ctx.hard ) then
		hMovFp( hFpPreg( 0, size ), a, dtype )
		if( b <> NOREG ) then
			hMovFp( hFpPreg( words, size ), b, dtype )
			words *= 2
		end if
		hCallName( fname, 0, (1 shl words) - 1 )
	else
		hFpToCore( PREG, a, dtype )
		if( b <> NOREG ) then
			hFpToCore( PREG + words, b, dtype )
			words *= 2
		end if
		hCallName( fname, words )
	end if
end sub

private function hCallMath( byval fname as const zstring ptr, byval dtype as integer, byval a as integer, byval b as integer = NOREG ) as integer
	hDoCallMath( fname, dtype, a, b )
	if( ctx.hard ) then
		var r = hNewReg( CLS_FP )
		hMovFp( r, hFpPreg( 0, typeGetSize( dtype ) ), dtype )
		function = r
	else
		function = hCoreToFp( PREG, dtype )
	end if
end function

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' memory blocks
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

const MAXINLINECOPY = 64

private sub hCopy( byref dst as ARMMEM, byref src as ARMMEM, byval bytes as longint )
	if( bytes <= 0 ) then
		exit sub
	end if

	if( bytes > MAXINLINECOPY ) then
		var d = hMemAddr( dst )
		var s = hMemAddr( src )
		hMovTo( PREG + 0, d )
		hMovTo( PREG + 1, s )
		hMovImm( PREG + 2, bytes )
		hCallName( @"memmove", 3 )
		exit sub
	end if

	dim as longint ofs = 0
	while( bytes >= 4 )
		hStoreMem( hLoadMem( src, FB_DATATYPE_ULONG, ofs ), dst, FB_DATATYPE_ULONG, ofs )
		ofs += 4
		bytes -= 4
	wend
	if( bytes >= 2 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_USHORT, ofs ), dst, FB_DATATYPE_USHORT, ofs )
		ofs += 2
		bytes -= 2
	end if
	if( bytes >= 1 ) then
		hStoreMem( hLoadMem( src, FB_DATATYPE_UBYTE, ofs ), dst, FB_DATATYPE_UBYTE, ofs )
	end if
end sub

private sub hFill( byref dst as ARMMEM, byval bytes as longint, byval fillchar as integer )
	if( bytes <= 0 ) then
		exit sub
	end if

	dim as longint ofs = 0
	var r = hConstReg( clngint( fillchar and 255 ) * &h01010101ll )
	while( bytes >= 4 )
		hStoreMem( r, dst, FB_DATATYPE_ULONG, ofs )
		ofs += 4
		bytes -= 4
	wend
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
'' arguments (AAPCS)
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hIsVariadic( byval proc as FBSYMBOL ptr ) as integer
	var param = symbGetProcTailParam( proc )
	function = (param <> NULL) andalso (symbGetParamMode( param ) = FB_PARAMMODE_VARARG)
end function

'' Is SINGLE/DOUBLE passed in core registers? (always for procedures with variable arguments)
private function hHasNoFpRegs( byval proc as FBSYMBOL ptr ) as integer
	function = (ctx.hard = FALSE) orelse hIsVariadic( proc )
end function

private function hIsAlign8( byval dtype as integer, byval subtype as FBSYMBOL ptr ) as integer
	select case( typeGetDtAndPtrOnly( dtype ) )
	case FB_DATATYPE_STRUCT
		function = (hStructAlign( subtype ) >= 8)
	case FB_DATATYPE_STRING, FB_DATATYPE_FIXSTR, FB_DATATYPE_VA_LIST
		function = FALSE
	case else
		function = (typeGetSize( dtype ) = 8)
	end select
end function

private sub hClassifyArg _
	( _
		byref l as ARMARGLOC, _
		byref st as ARMARGSTATE, _
		byval dtype as integer, _
		byval subtype as FBSYMBOL ptr _
	)

	dim as integer elements = 0
	dim as integer align8 = hIsAlign8( dtype, subtype )

	l.isudt = hIsMemType( dtype )
	l.reg = 0
	l.count = 0
	l.elemsize = 0
	l.ofs = 0

	if( l.isudt ) then
		if( typeGetDtAndPtrOnly( dtype ) = FB_DATATYPE_VA_LIST ) then
			l.size = 4
		else
			l.size = symbCalcLen( dtype, subtype )
		end if
		if( (st.nofp = FALSE) and (typeGetDtAndPtrOnly( dtype ) = FB_DATATYPE_STRUCT) ) then
			elements = hGetHFA( subtype, l.elemsize )
		end if
	else
		l.size = typeGetSize( dtype )
		if( hIsFp( dtype ) and (st.nofp = FALSE) ) then
			elements = 1
			l.elemsize = l.size
		end if
	end if

	if( elements > 0 ) then
		'' the first free S/D registers, also holes left by DOUBLEs are filled
		if( st.sfull = FALSE ) then
			var step_ = l.elemsize \ 4
			var words = elements * step_
			for s as integer = 0 to 16 - words step step_
				dim as ulong mask = ((1ul shl words) - 1) shl s
				if( (st.sused and mask) = 0 ) then
					st.sused or= mask
					l.kind = ARG_FR
					l.reg = s
					l.count = elements
					exit sub
				end if
			next
			st.sfull = TRUE
		end if
	else
		var words = (l.size + 3) \ 4
		if( align8 and (st.ngrn < 4) ) then
			st.ngrn = (st.ngrn + 1) and (not 1)
		end if
		l.reg = st.ngrn
		if( st.ngrn + words <= 4 ) then
			l.kind = ARG_GR
			l.count = words
			st.ngrn += words
			exit sub
		end if
		if( (st.ngrn < 4) and (st.stk = 0) and l.isudt ) then
			l.kind = ARG_SPLIT
			l.count = 4 - st.ngrn
			st.ngrn = 4
			st.stk = (words - l.count) * 4
			exit sub
		end if
		st.ngrn = 4
	end if

	l.kind = ARG_STACK
	if( align8 ) then
		st.stk = (st.stk + 7) and (not 7ll)
	end if
	l.ofs = st.stk
	st.stk += (l.size + 3) and (not 3ll)
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' conversions
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub hCompareFp( byval dtype as integer, byval a as integer, byval b as integer = NOREG )
	if( b = NOREG ) then
		hIns( iif( typeGetSize( dtype ) = 4, @"vcmp.f32 %1s, #0.0", @"vcmp.f64 %1d, #0.0" ), INS_KEEP, NOREG, a )
	else
		hIns( iif( typeGetSize( dtype ) = 4, @"vcmp.f32 %1s, %2s", @"vcmp.f64 %1d, %2d" ), INS_KEEP, NOREG, a, b )
	end if
	hIns( @"vmrs APSR_nzcv, fpscr", INS_KEEP )
end sub

'' compare an integer value with 0, for CC_EQ/CC_NE
private sub hTestZero( byval r as integer, byval size as integer )
	if( size = 8 ) then
		hIns( @"orrs %0r, %1r, %2r", INS_DEF or INS_KEEP, hNewReg( CLS_INT ), r, r + 1 )
	else
		hIns( @"cmp %1r, #0", INS_KEEP, NOREG, r )
	end if
end sub

'' float => LONG, rounding to the nearest (even)
private function hFpToLong( byval r as integer, byval sdtype as integer ) as integer
	r = hFp( iif( typeGetSize( sdtype ) = 4, @"vcvtr.s32.f32 %0s, %1s", @"vcvtr.s32.f64 %0s, %1d" ), r )
	function = hInt( @"vmov %0r, %1s", r )
end function

'' float => 64-bit integer
private function hFpToLongint( byval r as integer, byval sdtype as integer, byval issgn as integer ) as integer
	if( typeGetSize( sdtype ) = 4 ) then
		r = hFp( @"vcvt.f64.f32 %0d, %1s", r )
	end if

	if( issgn ) then
		hDoCallMath( @"llrint", FB_DATATYPE_DOUBLE, r )
		return hResult64( )
	end if

	'' values above the signed range have no fraction
	var biglabel = hNewLabel( )
	var endlabel = hNewLabel( )
	var p = hNewPair( )
	hCompareFp( FB_DATATYPE_DOUBLE, r, hLoadFpImm( 9223372036854775808.0, FB_DATATYPE_DOUBLE ) )
	hBranch( CC_GE, biglabel, NULL )
	hDoCallMath( @"llrint", FB_DATATYPE_DOUBLE, r )
	hMovTo64( p, PREG )
	hJump( endlabel, NULL )
	hEmitLabelNum( biglabel )
	hFpToCore( PREG, r, FB_DATATYPE_DOUBLE )
	hCallName( @"__aeabi_d2ulz", 2 )
	hMovTo64( p, PREG )
	hEmitLabelNum( endlabel )
	function = p
end function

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
			hCompareFp( sdtype, r )
		else
			hTestZero( r, ssize )
		end if
		return hCondValue( CC_NE, 1 )
	end if

	'' any := bool, 0/-1 := 0/1
	if( hIsBool( sdtype ) ) then
		r = hInt( @"rsb %0r, %1r, #0", r )
		sdtype = FB_DATATYPE_LONG
		ssize = 4
	end if

	if( hIsFp( ddtype ) ) then
		if( hIsFp( sdtype ) ) then
			if( ssize = dsize ) then
				return r
			end if
			return hFp( iif( dsize = 4, @"vcvt.f32.f64 %0s, %1d", @"vcvt.f64.f32 %0d, %1s" ), r )
		end if
		var issgn = hIsSigned( sdtype ) or (ssize < 4)
		if( ssize = 8 ) then
			hMovTo64( PREG, r )
			if( dsize = 4 ) then
				hCallName( iif( issgn, @"__aeabi_l2f", @"__aeabi_ul2f" ), 2 )
			else
				hCallName( iif( issgn, @"__aeabi_l2d", @"__aeabi_ul2d" ), 2 )
			end if
			return hCoreToFp( PREG, ddtype )
		end if
		r = hFp( @"vmov %0s, %1r", r )
		if( issgn ) then
			return hFp( iif( dsize = 4, @"vcvt.f32.s32 %0s, %1s", @"vcvt.f64.s32 %0d, %1s" ), r )
		end if
		return hFp( iif( dsize = 4, @"vcvt.f32.u32 %0s, %1s", @"vcvt.f64.u32 %0d, %1s" ), r )
	end if

	'' int := float, rounding to the nearest (even)
	if( hIsFp( sdtype ) ) then
		if( dsize = 8 ) then
			return hFpToLongint( r, sdtype, hIsSigned( ddtype ) )
		end if
		if( (dsize = 4) and (hIsSigned( ddtype ) = FALSE) ) then
			'' The lower half of a LONGINT, so that values out of the range give the same as
			'' with the other backends (VCVT would return the biggest/smallest ULONG)
			return hFpToLongint( r, sdtype, TRUE )
		end if
		return hNormalize( hFpToLong( r, sdtype ), ddtype )
	end if

	'' int := int
	if( dsize = 8 ) then
		return hWiden( r, sdtype )
	end if
	if( (ssize = dsize) and (hIsSigned( sdtype ) = hIsSigned( ddtype )) ) then
		return r
	end if
	function = hNormalize( r, ddtype )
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
	if( (typeGetSize( v1->dtype ) = 8) or hIsFp( v1->dtype ) or hIsFp( v2->dtype ) or _
	    hIsBool( v1->dtype ) or hIsBool( v2->dtype ) ) then
		hStore( v1, hConvert( hLoad( v2 ), v2->dtype, v1->dtype ) )
	else
		'' of a LONGINT only the lower half is needed
		hStore( v1, hConvert( hLoad32( v2 ), v2->dtype, v1->dtype ) )
	end if
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' operations
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

'' immediate: 8 bits, rotated by an even number
private function hIsArmImm( byval value as ulong ) as integer
	for i as integer = 0 to 15
		if( value <= 255 ) then
			return TRUE
		end if
		value = (value shl 2) or (value shr 30)
	next
	function = FALSE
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

'' and/orr/eor of one register with a constant
private function hLogicImm( byval op as integer, byval a as integer, byval value as ulong ) as integer
	dim as ulong inverted = not value
	select case( op )
	case AST_OP_AND
		if( value = 0 ) then
			return hConstReg( 0 )
		elseif( inverted = 0 ) then
			return a
		elseif( hIsArmImm( value ) ) then
			return hIntImm( @"and %0r, %1r, #%I", a, value )
		elseif( hIsArmImm( inverted ) ) then
			return hIntImm( @"bic %0r, %1r, #%I", a, inverted )
		end if
		function = hInt( @"and %0r, %1r, %2r", a, hConstReg( value ) )
	case AST_OP_OR
		if( value = 0 ) then
			return a
		elseif( inverted = 0 ) then
			return hConstReg( -1 )
		elseif( hIsArmImm( value ) ) then
			return hIntImm( @"orr %0r, %1r, #%I", a, value )
		end if
		function = hInt( @"orr %0r, %1r, %2r", a, hConstReg( value ) )
	case else
		if( value = 0 ) then
			return a
		elseif( inverted = 0 ) then
			return hInt( @"mvn %0r, %1r", a )
		elseif( hIsArmImm( value ) ) then
			return hIntImm( @"eor %0r, %1r, #%I", a, value )
		end if
		function = hInt( @"eor %0r, %1r, %2r", a, hConstReg( value ) )
	end select
end function

private function hShift32( byval op as integer, byval issgn as integer, byval a as integer, byval n as integer ) as integer
	if( n = 0 ) then
		function = a
	elseif( op = AST_OP_SHL ) then
		function = hIntImm( @"lsl %0r, %1r, #%I", a, n )
	elseif( issgn ) then
		function = hIntImm( @"asr %0r, %1r, #%I", a, n )
	else
		function = hIntImm( @"lsr %0r, %1r, #%I", a, n )
	end if
end function

'' 64-bit shift by a constant
private function hShift64( byval op as integer, byval issgn as integer, byval a as integer, byval n as integer ) as integer
	if( n = 0 ) then
		return a
	end if
	var r = hNewPair( )
	if( op = AST_OP_SHL ) then
		if( n >= 32 ) then
			hMovImm( r, 0 )
			hMovTo( r + 1, hShift32( op, FALSE, a, n - 32 ) )
		else
			var t = hIntImm( @"lsl %0r, %1r, #%I", a + 1, n )
			hIns( @"orr %0r, %1r, %2r, lsr #%I", INS_DEF, r + 1, t, a )->imm = 32 - n
			hIns( @"lsl %0r, %1r, #%I", INS_DEF, r, a )->imm = n
		end if
	else
		if( n >= 32 ) then
			hMovTo( r, hShift32( op, issgn, a + 1, n - 32 ) )
			if( issgn ) then
				hIns( @"asr %0r, %1r, #31", INS_DEF, r + 1, a + 1 )
			else
				hMovImm( r + 1, 0 )
			end if
		else
			var t = hIntImm( @"lsr %0r, %1r, #%I", a, n )
			hIns( @"orr %0r, %1r, %2r, lsl #%I", INS_DEF, r, t, a + 1 )->imm = 32 - n
			hIns( iif( issgn, @"asr %0r, %1r, #%I", @"lsr %0r, %1r, #%I" ), INS_DEF, r + 1, a + 1 )->imm = n
		end if
	end if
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
		var a = hLoadFpAs( v1, dtype )
		if( (v2->typ = IR_VREGTYPE_IMM) andalso hIsFp( v2->dtype ) andalso (v2->value.f = 0.0) ) then
			hCompareFp( dtype, a )
		else
			hCompareFp( dtype, a, hLoadFpAs( v2, dtype ) )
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
	dim as longint value = 0
	var isimm = hIsIntImm( v2 )
	hGetOpType( v1, v2, size, issgn )
	if( isimm ) then
		value = hImmValue( v2 )
	end if

	if( size = 8 ) then
		var a = hLoadEx( v1, 8 )

		if( isimm and (value = 0) ) then
			select case( op )
			case AST_OP_EQ, AST_OP_NE
				hTestZero( a, 8 )
				return iif( op = AST_OP_EQ, CC_EQ, CC_NE )
			case AST_OP_LT, AST_OP_GE
				if( issgn ) then
					hIns( @"cmp %1r, #0", INS_KEEP, NOREG, a + 1 )
					return iif( op = AST_OP_LT, CC_LT, CC_GE )
				end if
			end select
		end if

		var b = hLoadEx( v2, 8 )
		if( issgn and (op <> AST_OP_EQ) and (op <> AST_OP_NE) ) then
			'' only < and >= can be used after the subtraction
			if( (op = AST_OP_GT) or (op = AST_OP_LE) ) then
				swap a, b
			end if
			hIns( @"cmp %1r, %2r", INS_KEEP, NOREG, a, b )
			hIns( @"sbcs %0r, %1r, %2r", INS_DEF or INS_KEEP, hNewReg( CLS_INT ), a + 1, b + 1 )
			return iif( (op = AST_OP_LT) or (op = AST_OP_GT), CC_LT, CC_GE )
		end if

		issgn = FALSE
		hIns( @"cmp %1r, %2r", INS_KEEP, NOREG, a + 1, b + 1 )
		hIns( @"cmpeq %1r, %2r", INS_KEEP, NOREG, a, b )
	else
		var a = hLoad32( v1 )
		if( isimm ) then
			dim as ulong u = value and &hFFFFFFFFll
			dim as ulong n = (-value) and &hFFFFFFFFll
			if( hIsArmImm( u ) ) then
				hIns( @"cmp %1r, #%I", INS_KEEP, NOREG, a )->imm = u
			elseif( hIsArmImm( n ) ) then
				hIns( @"cmn %1r, #%I", INS_KEEP, NOREG, a )->imm = n
			else
				hIns( @"cmp %1r, %2r", INS_KEEP, NOREG, a, hConstReg( value ) )
			end if
		else
			hIns( @"cmp %1r, %2r", INS_KEEP, NOREG, a, hLoad32( v2 ) )
		end if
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
	case AST_OP_ADD   : t = iif( isdbl, @"vadd.f64 %0d, %1d, %2d", @"vadd.f32 %0s, %1s, %2s" )
	case AST_OP_SUB   : t = iif( isdbl, @"vsub.f64 %0d, %1d, %2d", @"vsub.f32 %0s, %1s, %2s" )
	case AST_OP_MUL   : t = iif( isdbl, @"vmul.f64 %0d, %1d, %2d", @"vmul.f32 %0s, %1s, %2s" )
	case AST_OP_DIV   : t = iif( isdbl, @"vdiv.f64 %0d, %1d, %2d", @"vdiv.f32 %0s, %1s, %2s" )
	case AST_OP_ATAN2 : return hConvert( hCallMath( iif( isdbl, @"atan2", @"atan2f" ), dtype, a, b ), dtype, ddtype )
	case AST_OP_POW   : return hConvert( hCallMath( iif( isdbl, @"pow", @"powf" ), dtype, a, b ), dtype, ddtype )
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		t = @"vadd.f64 %0d, %1d, %2d"
	end select

	function = hConvert( hFp( t, a, b ), dtype, ddtype )
end function

private function hShiftBop( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr ) as integer
	'' the type depends only on the lhs
	var size = typeGetSize( v1->dtype )
	var bits = size * 8
	var issgn = hIsSigned( v1->dtype )
	var a = hLoad( v1 )

	if( hIsIntImm( v2 ) ) then
		var n = hImmValue( v2 ) and (bits - 1)
		return iif( size = 8, hShift64( op, issgn, a, n ), hShift32( op, issgn, a, n ) )
	end if

	'' (ARM uses the lower 8 bits, like in x86 only as many as needed should count)
	var b = hIntImm( @"and %0r, %1r, #%I", hLoad32( v2 ), bits - 1 )

	if( size = 8 ) then
		hMovTo64( PREG, a )
		hMovTo( PREG + 2, b )
		if( op = AST_OP_SHL ) then
			hCallName( @"__aeabi_llsl", 3 )
		else
			hCallName( iif( issgn, @"__aeabi_lasr", @"__aeabi_llsr" ), 3 )
		end if
		return hResult64( )
	end if

	if( op = AST_OP_SHL ) then
		function = hInt( @"lsl %0r, %1r, %2r", a, b )
	else
		function = hInt( iif( issgn, @"asr %0r, %1r, %2r", @"lsr %0r, %1r, %2r" ), a, b )
	end if
end function

private function hIntBop64( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval issgn as integer ) as integer
	var a = hLoadEx( v1, 8 )

	if( hIsIntImm( v2 ) ) then
		dim as longint value = hImmValue( v2 )
		select case as const( op )
		case AST_OP_ADD, AST_OP_SUB
			var issub = (op = AST_OP_SUB)
			if( value < 0 ) then
				value = -value
				issub = not issub
			end if
			if( (value >= 0) andalso (value <= &h7FFFFFFFll) andalso hIsArmImm( value ) ) then
				if( issub ) then
					return hCarryOp( @"subs %0r, %1r, #%I", @"sbc %0r, %1r, #0", a, , value )
				end if
				return hCarryOp( @"adds %0r, %1r, #%I", @"adc %0r, %1r, #0", a, , value )
			end if
		case AST_OP_MUL
			var n = hLog2( value )
			if( n >= 0 ) then
				return hShift64( AST_OP_SHL, FALSE, a, n )
			end if
		case AST_OP_INTDIV, AST_OP_MOD
			var n = hLog2( value )
			if( (n >= 0) and (issgn = FALSE) ) then
				if( op = AST_OP_INTDIV ) then
					return hShift64( AST_OP_SHR, FALSE, a, n )
				end if
				value -= 1
				return hMakePair( hLogicImm( AST_OP_AND, a, value and &hFFFFFFFFll ), _
				                  hLogicImm( AST_OP_AND, a + 1, (value shr 32) and &hFFFFFFFFll ) )
			end if
		case AST_OP_AND, AST_OP_OR, AST_OP_XOR
			return hMakePair( hLogicImm( op, a, value and &hFFFFFFFFll ), _
			                  hLogicImm( op, a + 1, (value shr 32) and &hFFFFFFFFll ) )
		end select
	end if

	var b = hLoadEx( v2, 8 )

	select case as const( op )
	case AST_OP_ADD
		function = hCarryOp( @"adds %0r, %1r, %2r", @"adc %0r, %1r, %2r", a, b )
	case AST_OP_SUB
		function = hCarryOp( @"subs %0r, %1r, %2r", @"sbc %0r, %1r, %2r", a, b )
	case AST_OP_MUL
		'' lower halves as 64-bit, the other products only change the upper half
		var r = hNewPair( )
		var t = hInt( @"mul %0r, %1r, %2r", a + 1, b )
		if( (hIsIntImm( v2 ) = FALSE) orelse ((hImmValue( v2 ) shr 32) <> 0) ) then
			t = hInt( @"add %0r, %1r, %2r", t, hInt( @"mul %0r, %1r, %2r", a, b + 1 ) )
		end if
		var hi = hNewReg( CLS_INT )
		hIns( @"umull %0r, %1r, %2r, %3r", INS_DEF or INS_DEF2, r, hi, a, b )
		hIns( @"add %0r, %1r, %2r", INS_DEF, r + 1, hi, t )
		function = r
	case AST_OP_INTDIV, AST_OP_MOD
		hMovTo64( PREG, a )
		hMovTo64( PREG + 2, b )
		hCallName( iif( issgn, @"__aeabi_ldivmod", @"__aeabi_uldivmod" ), 4 )
		function = hResult64( iif( op = AST_OP_MOD, 2, 0 ) )
	case AST_OP_AND
		function = hPairOp( @"and %0r, %1r, %2r", a, b )
	case AST_OP_OR
		function = hPairOp( @"orr %0r, %1r, %2r", a, b )
	case AST_OP_XOR
		function = hPairOp( @"eor %0r, %1r, %2r", a, b )
	case AST_OP_EQV
		function = hPairOp( @"mvn %0r, %1r", hPairOp( @"eor %0r, %1r, %2r", a, b ) )
	case AST_OP_IMP
		function = hPairOp( @"orr %0r, %1r, %2r", hPairOp( @"mvn %0r, %1r", a ), b )
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		function = a
	end select
end function

private function hIntBop32( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval issgn as integer ) as integer
	var a = hLoad32( v1 )

	if( hIsIntImm( v2 ) ) then
		dim as longint value = hImmValue( v2 )
		dim as ulong u = value and &hFFFFFFFFll
		dim as ulong n = (-value) and &hFFFFFFFFll
		select case as const( op )
		case AST_OP_ADD, AST_OP_SUB
			var issub = (op = AST_OP_SUB)
			if( u = 0 ) then
				return a
			end if
			if( hIsArmImm( u ) = FALSE ) then
				swap u, n
				issub = not issub
			end if
			if( hIsArmImm( u ) ) then
				return hIntImm( iif( issub, @"sub %0r, %1r, #%I", @"add %0r, %1r, #%I" ), a, u )
			end if
		case AST_OP_MUL
			var n = hLog2( u )
			if( n >= 0 ) then
				return hShift32( AST_OP_SHL, FALSE, a, n )
			end if
			if( u > 1 ) then
				n = hLog2( u - 1 )
				if( n > 0 ) then
					return hIntImm( @"add %0r, %1r, %1r, lsl #%I", a, n )
				end if
			end if
		case AST_OP_INTDIV
			var n = hLog2( u )
			if( n >= 0 ) then
				if( issgn = FALSE ) then
					return hShift32( AST_OP_SHR, FALSE, a, n )
				elseif( n = 0 ) then
					return a
				elseif( n < 31 ) then
					'' negative values must be rounded up
					var t = hInt( @"asr %0r, %1r, #31", a )
					var q = hNewReg( CLS_INT )
					hIns( @"add %0r, %1r, %2r, lsr #%I", INS_DEF, q, a, t )->imm = 32 - n
					return hShift32( AST_OP_SHR, TRUE, q, n )
				end if
			end if
		case AST_OP_MOD
			if( (issgn = FALSE) andalso (hLog2( u ) >= 0) ) then
				return hLogicImm( AST_OP_AND, a, u - 1 )
			end if
		case AST_OP_AND, AST_OP_OR, AST_OP_XOR
			return hLogicImm( op, a, u )
		end select
	end if

	var b = hLoad32( v2 )

	select case as const( op )
	case AST_OP_ADD
		function = hInt( @"add %0r, %1r, %2r", a, b )
	case AST_OP_SUB
		function = hInt( @"sub %0r, %1r, %2r", a, b )
	case AST_OP_MUL
		function = hInt( @"mul %0r, %1r, %2r", a, b )
	case AST_OP_INTDIV, AST_OP_MOD
		'' (SDIV/UDIV are optional in ARMv7-A)
		hMovTo( PREG + 0, a )
		hMovTo( PREG + 1, b )
		if( op = AST_OP_INTDIV ) then
			hCallName( iif( issgn, @"__aeabi_idiv", @"__aeabi_uidiv" ), 2 )
			function = hResult32( )
		else
			hCallName( iif( issgn, @"__aeabi_idivmod", @"__aeabi_uidivmod" ), 2 )
			function = hResult32( 1 )
		end if
	case AST_OP_AND
		function = hInt( @"and %0r, %1r, %2r", a, b )
	case AST_OP_OR
		function = hInt( @"orr %0r, %1r, %2r", a, b )
	case AST_OP_XOR
		function = hInt( @"eor %0r, %1r, %2r", a, b )
	case AST_OP_EQV
		function = hInt( @"mvn %0r, %1r", hInt( @"eor %0r, %1r, %2r", a, b ) )
	case AST_OP_IMP
		function = hInt( @"orr %0r, %1r, %2r", hInt( @"mvn %0r, %1r", a ), b )
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		function = a
	end select
end function

private function hIntBop( byval op as integer, byval v1 as IRVREG ptr, byval v2 as IRVREG ptr, byval ddtype as integer ) as integer
	dim as integer size = any, issgn = any, r = any

	if( (op = AST_OP_SHL) or (op = AST_OP_SHR) ) then
		size = iif( typeGetSize( v1->dtype ) = 8, 8, 4 )
		issgn = hIsSigned( v1->dtype )
		r = hShiftBop( op, v1, v2 )
	else
		hGetOpType( v1, v2, size, issgn )
		if( size = 8 ) then
			r = hIntBop64( op, v1, v2, issgn )
		else
			r = hIntBop32( op, v1, v2, issgn )
		end if
	end if

	'' (size, issgn) => ddtype, without changing the value of booleans
	if( hIsBool( ddtype ) ) then
		'' not ... for boolean 0/1
		if( (op = AST_OP_EQV) or (op = AST_OP_IMP) ) then
			r = hIntImm( @"and %0r, %1r, #%I", r, 1 )
		end if
		return r
	end if
	var optype = iif( size = 8, _
		iif( issgn, FB_DATATYPE_LONGINT, FB_DATATYPE_ULONGINT ), _
		iif( issgn, FB_DATATYPE_LONG, FB_DATATYPE_ULONG ) )
	function = hConvert( r, optype, ddtype )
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
			hBranch( hCompare( op, v1, v2 ) xor iif( inverse, 1, 0 ), 0, label )
		else
			dim as integer dtype = FB_DATATYPE_LONGINT
			if( (typeGetSize( v1->dtype ) < 8) and (typeGetSize( v2->dtype ) < 8) and _
			    (hIsFp( v1->dtype ) = FALSE) and (hIsFp( v2->dtype ) = FALSE) and (op <> AST_OP_DIV) ) then
				dtype = FB_DATATYPE_LONG
			end if
			hTestZero( hBopValue( op, v1, v2, dtype ), typeGetSize( dtype ) )
			hBranch( iif( inverse, CC_EQ, CC_NE ), 0, label )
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
			hStore( vr, hCondValue( cond, 1 ) )
		else
			hStore( vr, hConvert( hCondValue( cond, -1 ), FB_DATATYPE_LONG, vr->dtype ) )
		end if
	else
		hStore( vr, hBopValue( op, v1, v2, vr->dtype ) )
	end if
end sub

private function hIntUop( byval op as integer, byval a as integer, byval dtype as integer ) as integer
	dim as integer r = any
	var wide = (typeGetSize( dtype ) = 8)

	select case as const( op )
	case AST_OP_NOT
		if( hIsBool( dtype ) ) then
			r = hIntImm( @"eor %0r, %1r, #%I", a, 1 )
		elseif( wide ) then
			r = hPairOp( @"mvn %0r, %1r", a )
		else
			r = hNormalize( hInt( @"mvn %0r, %1r", a ), dtype )
		end if

	case AST_OP_NEG
		if( wide ) then
			r = hCarryOp( @"rsbs %0r, %1r, #0", @"rsc %0r, %1r, #0", a )
		else
			r = hNormalize( hInt( @"rsb %0r, %1r, #0", a ), dtype )
		end if

	case AST_OP_ABS
		'' s = 0/-1, (a xor s) - s
		if( wide ) then
			var s = hInt( @"asr %0r, %1r, #31", a + 1 )
			var x = hNewPair( )
			hIns( @"eor %0r, %1r, %2r", INS_DEF, x, a, s )
			hIns( @"eor %0r, %1r, %2r", INS_DEF, x + 1, a + 1, s )
			r = hNewPair( )
			hIns( @"subs %0r, %1r, %2r", INS_DEF or INS_KEEP, r, x, s )
			hIns( @"sbc %0r, %1r, %2r", INS_DEF or INS_KEEP, r + 1, x + 1, s )
		else
			r = hInt( @"eor %0r, %1r, %1r, asr #31", a )
			r = hInt( @"sub %0r, %1r, %2r, asr #31", r, a )
			r = hNormalize( r, dtype )
		end if

	case AST_OP_SGN
		'' (unsigned values are taken as signed ones, like in the rtlib and in astEval)
		if( wide ) then
			r = hNewPair( )
			var t = hInt( @"orr %0r, %1r, %2r", a, a + 1 )
			hIns( @"asr %0r, %1r, #31", INS_DEF, r + 1, a + 1 )
			hMovTo( r, r + 1 )
			hIns( @"cmp %1r, #0", INS_KEEP, NOREG, t )
			hIns( @"orr%C %0r, %0r, #1", INS_RW, r )->cond = CC_NE
		else
			hIns( @"cmp %1r, #0", INS_KEEP, NOREG, a )
			r = hCondValue( CC_GT, 1 )
			hIns( @"mvn%C %0r, #0", INS_RW, r )->cond = CC_LT
			r = hNormalize( r, dtype )
		end if

	case AST_OP_FIX, AST_OP_FLOOR
		r = a

	case AST_OP_FRAC
		r = iif( wide, hConstPair( 0 ), hConstReg( 0 ) )

	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		r = a
	end select

	function = r
end function

private function hFloatUop( byval op as integer, byval a as integer, byval dtype as integer ) as integer
	dim as integer r = any
	var isdbl = (typeGetSize( dtype ) = 8)

	select case as const( op )
	case AST_OP_NEG   : r = hFp( iif( isdbl, @"vneg.f64 %0d, %1d", @"vneg.f32 %0s, %1s" ), a )
	case AST_OP_ABS   : r = hFp( iif( isdbl, @"vabs.f64 %0d, %1d", @"vabs.f32 %0s, %1s" ), a )
	case AST_OP_SQRT  : r = hFp( iif( isdbl, @"vsqrt.f64 %0d, %1d", @"vsqrt.f32 %0s, %1s" ), a )
	case AST_OP_FLOOR : r = hCallMath( iif( isdbl, @"floor", @"floorf" ), dtype, a )
	case AST_OP_FIX   : r = hCallMath( iif( isdbl, @"trunc", @"truncf" ), dtype, a )
	case AST_OP_FRAC
		r = hCallMath( iif( isdbl, @"trunc", @"truncf" ), dtype, a )
		r = hFp( iif( isdbl, @"vsub.f64 %0d, %1d, %2d", @"vsub.f32 %0s, %1s, %2s" ), a, r )
	case AST_OP_SIN   : r = hCallMath( iif( isdbl, @"sin", @"sinf" ), dtype, a )
	case AST_OP_ASIN  : r = hCallMath( iif( isdbl, @"asin", @"asinf" ), dtype, a )
	case AST_OP_COS   : r = hCallMath( iif( isdbl, @"cos", @"cosf" ), dtype, a )
	case AST_OP_ACOS  : r = hCallMath( iif( isdbl, @"acos", @"acosf" ), dtype, a )
	case AST_OP_TAN   : r = hCallMath( iif( isdbl, @"tan", @"tanf" ), dtype, a )
	case AST_OP_ATAN  : r = hCallMath( iif( isdbl, @"atan", @"atanf" ), dtype, a )
	case AST_OP_LOG   : r = hCallMath( iif( isdbl, @"log", @"logf" ), dtype, a )
	case AST_OP_EXP   : r = hCallMath( iif( isdbl, @"exp", @"expf" ), dtype, a )
	case else
		errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
		r = a
	end select

	function = r
end function

private sub _emitUop( byval op as integer, byval v1 as IRVREG ptr, byval vr as IRVREG ptr )
	dim as integer r = any

	if( vr = NULL ) then
		vr = v1
	end if

	var dtype = v1->dtype
	if( hIsFp( dtype ) ) then
		r = hFloatUop( op, hLoad( v1 ), dtype )
	else
		r = hIntUop( op, hLoad( v1 ), dtype )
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
			size = 4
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
			hSetReg( v1, hLoadMem( hGetMem( v2 ), v1->dtype ) )
		else
			hStoreMem( hLoadMem( hGetMem( v2 ), v1->dtype ), hGetMem( v1 ), v1->dtype )
		end if
		exit sub
	end if

	'' SINGLE/DOUBLE constant to memory: doesn't need a VFP register
	if( (v2->typ = IR_VREGTYPE_IMM) and (v1->typ <> IR_VREGTYPE_REG) and hIsFp( v1->dtype ) and hIsFp( v2->dtype ) ) then
		dim as double d = v2->value.f
		if( typeGetSize( v2->dtype ) = 4 ) then
			d = csng( d )
		end if
		if( typeGetSize( v1->dtype ) = 4 ) then
			dim as single s = d
			hStoreMem( hConstReg( *cptr( ulong ptr, @s ) ), hGetMem( v1 ), FB_DATATYPE_ULONG )
		else
			hStoreMem( hConstPair( *cptr( longint ptr, @d ) ), hGetMem( v1 ), FB_DATATYPE_ULONGINT )
		end if
		exit sub
	end if

	'' (of a LONGINT only the lower half may be needed)
	var narrow = (hIsFp( v1->dtype ) = FALSE) and (hIsBool( v1->dtype ) = FALSE) and (typeGetSize( v1->dtype ) < 8) and _
	             (hIsFp( v2->dtype ) = FALSE)
	var r = hLoadEx( v2, iif( narrow, 4, 0 ) )
	if( hIsBool( v1->dtype ) = hIsBool( v2->dtype ) ) then
		'' (a smaller integer store doesn't need the truncation)
		if( hIsFp( v1->dtype ) or hIsFp( v2->dtype ) or _
		    (v1->typ = IR_VREGTYPE_REG) or (typeGetSize( v1->dtype ) > typeGetSize( v2->dtype )) ) then
			r = hConvert( r, v2->dtype, v1->dtype )
		end if
	elseif( typeGetSize( v1->dtype ) = 8 ) then
		r = hWiden( r, v2->dtype )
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
		hStore( vr, hLoad32( v1 ) )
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

type ARMARG
	vr          as IRVREG ptr
	al          as ARMARGLOC
	dtype       as integer
	r           as integer              '' value
	m           as ARMMEM               '' structure
end type

'' load the first registers of a structure, without reading behind its end
private sub hStructToRegs( byref al as ARMARGLOC, byref m as ARMMEM )
	for i as integer = 0 to al.count - 1
		if( al.kind = ARG_FR ) then
			hLoadMemTo( hFpPreg( al.reg + i * (al.elemsize \ 4), al.elemsize ), m, _
				iif( al.elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), i * al.elemsize )
		else
			dim as integer dtype = FB_DATATYPE_ULONG
			select case( al.size - i * 4 )
			case 1 : dtype = FB_DATATYPE_UBYTE
			case 2 : dtype = FB_DATATYPE_USHORT
			end select
			hLoadMemTo( PREG + al.reg + i, m, dtype, i * 4 )
		end if
	next
end sub

private sub hDoCall _
	( _
		byval proc as FBSYMBOL ptr, _
		byval target as integer, _
		byval targetsym as FBSYMBOL ptr, _
		byval vr as IRVREG ptr, _
		byval level as integer _
	)

	dim as ARMARGSTATE st
	dim as integer argc = 0
	dim as ulong usesint = 0, usesfp = 0

	st.nofp = hHasNoFpRegs( proc )

	'' collect the arguments, from left to right
	var node = cptr( IRCALLARG ptr, listGetTail( @irhl.callargs ) )
	while( node andalso (node->level = level) )
		argc += 1
		node = listGetPrev( node )
	wend

	var args = cptr( ARMARG ptr, callocate( (argc + 1) * sizeof( ARMARG ) ) )

	'' (the address of a structure result is the first argument)
	for i as integer = 0 to argc - 1
		node = listGetTail( @irhl.callargs )
		with( args[i] )
			.vr = node->vr
			.dtype = node->vr->dtype
			dim as FBSYMBOL ptr subtype = node->vr->subtype

			if( node->param ) then
				var isvararg = (node->param->param.mode = FB_PARAMMODE_VARARG)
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
			end if

			hClassifyArg( .al, st, .dtype, subtype )
		end with
		listDelNode( @irhl.callargs, node )
	next

	st.stk = (st.stk + 7) and (not 7ll)
	if( st.stk > ctx.outmax ) then
		ctx.outmax = st.stk
	end if

	'' 1. everything that could need calls or temporary registers
	for i as integer = 0 to argc - 1
		with( args[i] )
			.r = NOREG
			if( .al.isudt ) then
				.m = hGetMem( .vr )
				if( (.al.kind = ARG_GR) and ((.al.size and 3) = 3) ) then
					'' copy, so that whole registers can be loaded
					dim as longint ofs = any
					hAlloca( ofs, .al.size )
					hCopy( hFrameMem( ofs ), .m, .al.size )
					.m = hFrameMem( ofs )
				end if
			elseif( (.al.kind = ARG_STACK) or hIsFp( .dtype ) or (.vr->typ = IR_VREGTYPE_REG) ) then
				.r = hLoad( .vr )
			end if
		end with
	next

	'' 2. arguments on stack
	for i as integer = 0 to argc - 1
		with( args[i] )
			if( .al.kind = ARG_SPLIT ) then
				hCopy( hSpMem( 0 ), hRegMem( hMemAddr( .m ), .al.count * 4 ), .al.size - .al.count * 4 )
			elseif( .al.kind = ARG_STACK ) then
				if( .al.isudt ) then
					hCopy( hSpMem( .al.ofs ), .m, .al.size )
				elseif( typeGetSize( .dtype ) < 4 ) then
					hStoreMem( .r, hSpMem( .al.ofs ), FB_DATATYPE_ULONG )
				else
					hStoreMem( .r, hSpMem( .al.ofs ), .dtype )
				end if
			end if
		end with
	next

	'' 3. arguments in registers
	for i as integer = 0 to argc - 1
		with( args[i] )
			if( .al.kind <> ARG_STACK ) then
				if( .al.kind = ARG_FR ) then
					usesfp or= ((1ul shl (.al.count * .al.elemsize \ 4)) - 1) shl .al.reg
				else
					usesint or= ((1ul shl .al.count) - 1) shl .al.reg
				end if

				var phys = PREG + .al.reg
				if( .al.isudt ) then
					hStructToRegs( .al, .m )
				elseif( .al.kind = ARG_FR ) then
					hMovFp( hFpPreg( .al.reg, .al.size ), .r, .dtype )
				elseif( hIsFp( .dtype ) ) then
					hFpToCore( phys, .r, .dtype )
				elseif( .r <> NOREG ) then
					hMovTo( phys, .r )
					if( .al.count = 2 ) then
						hMovTo( phys + 1, .r + 1 )
					end if
				elseif( .vr->typ = IR_VREGTYPE_OFS ) then
					hLoadAddr( phys, .vr->sym, .vr->ofs )
				elseif( .vr->typ = IR_VREGTYPE_IMM ) then
					hMovImm( phys, hImmValue( .vr ) )
					if( .al.count = 2 ) then
						hMovImm( phys + 1, hImmValue( .vr ) shr 32 )
					end if
				else
					errReportEx( FB_ERRMSG_INTERNAL, __FUNCTION__ )
				end if
			end if
		end with
	next

	deallocate( args )

	dim as ARMINS ptr ins = any
	if( targetsym ) then
		ins = hIns( @"bl %S", INS_CALL or INS_KEEP )
		ins->sym = symbGetMangledName( targetsym )
	else
		ins = hIns( @"blx %1r", INS_CALL or INS_KEEP, NOREG, target )
	end if
	ins->usesint = usesint
	ins->usesfp = usesfp

	'' result
	if( vr = NULL ) then
		exit sub
	end if

	if( hIsMemType( vr->dtype ) ) then
		dim as longint ofs = any
		dim as integer elemsize = 0, n = 0
		if( ctx.hard and (typeGetDtAndPtrOnly( vr->dtype ) = FB_DATATYPE_STRUCT) ) then
			n = hGetHFA( vr->subtype, elemsize )
		end if
		if( n > 0 ) then
			hAlloca( ofs, n * elemsize )
			for i as integer = 0 to n - 1
				hStoreMem( hFpPreg( i * (elemsize \ 4), elemsize ), hFrameMem( ofs ), iif( elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), i * elemsize )
			next
		else
			hAlloca( ofs, 4 )
			hStoreMem( PREG + 0, hFrameMem( ofs ), FB_DATATYPE_ULONG )
		end if
		hSetRegMem( vr, ofs )
		exit sub
	end if

	dim as integer r = any
	if( hIsFp( vr->dtype ) ) then
		if( st.nofp ) then
			r = hCoreToFp( PREG, vr->dtype )
		else
			r = hNewReg( CLS_FP )
			hMovFp( r, hFpPreg( 0, typeGetSize( vr->dtype ) ), vr->dtype )
		end if
	elseif( typeGetSize( vr->dtype ) = 8 ) then
		r = hResult64( )
	elseif( typeGetSize( vr->dtype ) = 4 ) then
		r = hResult32( )
	else
		r = hNormalize( PREG + 0, vr->dtype )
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
		hDoCall( proc, hLoad32( v1 ), NULL, vr, level )
	end if
end sub

private sub _emitLoadRes( byval v1 as IRVREG ptr, byval vr as IRVREG ptr )
	if( hIsMemType( v1->dtype ) ) then
		dim as ARMARGSTATE st
		dim as ARMARGLOC al
		st.nofp = (ctx.hard = FALSE)
		hClassifyArg( al, st, v1->dtype, v1->subtype )
		'' (reading behind the end is fine: variables are padded to 8 bytes in the stack frame)
		if( al.kind <> ARG_FR ) then
			al.size = 4
			ctx.resint = 1
		else
			ctx.resfp = (1ul shl (al.count * al.elemsize \ 4)) - 1
		end if
		hStructToRegs( al, hGetMem( v1 ) )
		exit sub
	end if

	var r = hLoad( v1 )
	var words = iif( typeGetSize( v1->dtype ) = 8, 2, 1 )
	if( hIsFp( v1->dtype ) and (ctx.resnofp = FALSE) ) then
		hMovFp( hFpPreg( 0, words * 4 ), r, v1->dtype )
		ctx.resfp = (1 shl words) - 1
		exit sub
	end if

	if( hIsFp( v1->dtype ) ) then
		hFpToCore( PREG, r, v1->dtype )
	elseif( words = 2 ) then
		hMovTo64( PREG, r )
	else
		hMovTo( PREG, r )
	end if
	ctx.resint = (1 shl words) - 1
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
	hIns( @"bx %1r", INS_KEEP, NOREG, hLoad32( v1 ) )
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
	var r = hLoad( v1 )

	'' if( (value - bias) > span ) goto deflabel
	if( typeGetSize( v1->dtype ) = 8 ) then
		if( bias <> 0 ) then
			r = hCarryOp( @"subs %0r, %1r, %2r", @"sbc %0r, %1r, %2r", r, hConstPair( bias ) )
		end if
		hIns( @"cmp %1r, #0", INS_KEEP, NOREG, r + 1 )
		hBranch( CC_NE, 0, deflabel )
	elseif( (bias and &hFFFFFFFFull) <> 0 ) then
		if( hIsArmImm( bias and &hFFFFFFFFull ) ) then
			r = hIntImm( @"sub %0r, %1r, #%I", r, bias and &hFFFFFFFFull )
		else
			r = hInt( @"sub %0r, %1r, %2r", r, hConstReg( bias ) )
		end if
	end if
	if( hIsArmImm( span ) ) then
		hIns( @"cmp %1r, #%I", INS_KEEP, NOREG, r )->imm = span
	else
		hIns( @"cmp %1r, %2r", INS_KEEP, NOREG, r, hConstReg( span ) )
	end if
	hBranch( CC_HI, 0, deflabel )

	'' goto table + table[value - bias]
	var t = hNewReg( CLS_INT )
	var adr = hIns( NULL, INS_DEF, t )
	adr->op = OP_ADR
	adr->label = tb
	adr->imm = (span + 1) * 4
	var o = hInt( @"ldr %0r, [%1r, %2r, lsl #2]", t, r )
	hIns( @"bx %1r", INS_KEEP, NOREG, hInt( @"add %0r, %1r, %2r", t, o ) )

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
			if( (size >= 0) and (size <= MAXINLINECOPY) ) then
				hFill( hRegMem( hLoad32( v1 ) ), size, fillchar )
				exit sub
			end if
		end if
		var d = hLoad32( v1 )
		var n = hLoad32( v2 )
		hMovTo( PREG + 0, d )
		hMovImm( PREG + 1, fillchar and 255 )
		hMovTo( PREG + 2, n )
		hCallName( @"memset", 3 )

	case AST_OP_MEMMOVE
		var d = hLoad32( v1 )
		var s = hLoad32( v2 )
		hCopy( hRegMem( d ), hRegMem( s ), bytes )
	end select
end sub

'' va_list is a pointer to the arguments, they are in one block (see hSaveParams())
private sub hVaStart( byref ap as ARMMEM )
	var r = hNewReg( CLS_INT )
	hLea( r, hFrameMem( 8 + ctx.vararg.ngrn * 4 + ctx.vararg.stk ) )
	hStoreMem( r, ap, FB_DATATYPE_ULONG )
end sub

private sub hVaArg( byref ap as ARMMEM, byval vr as IRVREG ptr )
	dim as longint size = any
	if( typeGetDtAndPtrOnly( vr->dtype ) = FB_DATATYPE_VA_LIST ) then
		size = 4
	elseif( hIsMemType( vr->dtype ) ) then
		size = symbCalcLen( vr->dtype, vr->subtype )
	else
		size = typeGetSize( vr->dtype )
	end if

	var addr = hLoadMem( ap, FB_DATATYPE_ULONG )
	if( hIsAlign8( vr->dtype, vr->subtype ) ) then
		addr = hIntImm( @"add %0r, %1r, #%I", addr, 7 )
		addr = hIntImm( @"bic %0r, %1r, #%I", addr, 7 )
	end if
	hStoreMem( hMemAddr( hRegMem( addr, (size + 3) and (not 3ll) ) ), ap, FB_DATATYPE_ULONG )

	var m = hRegMem( addr, 0, TRUE )
	if( hIsMemType( vr->dtype ) ) then
		dim as longint ofs = any
		hAlloca( ofs, size )
		hCopy( hFrameMem( ofs ), m, size )
		hSetRegMem( vr, ofs )
	else
		hStore( vr, hLoadMem( m, vr->dtype ) )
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
		hCopy( ap, hGetMem( v2 ), 4 )
	end select
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' inline asm
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private sub _emitAsmLine( byval asmtokenhead as ASTASMTOK ptr )
	dim as string ln
	dim as integer scratch = PREG_IP

	var n = asmtokenhead
	while( n )
		select case( n->type )
		case AST_ASMTOK_TEXT
			ln += *n->text
		case AST_ASMTOK_SYMB
			if( symbIsVar( n->sym ) and (ctx.naked = FALSE) ) then
				'' A variable is a memory operand, as with the C backend: "ldr r0, a" becomes
				'' "ldr r0, [r11, #-16]". "ldr r0, [a]" is accepted too.
				dim as string address
				var isglobal = hIsGlobalVar( n->sym )
				var ofs = symbGetOfs( n->sym )
				if( (isglobal = FALSE) and (ofs >= -128) and (ofs <= 128) ) then
					'' hWriteIns() inserts the final offset
					address = "r11, #" + chr( 1 ) + str( ofs ) + chr( 1 )
				else
					if( scratch = NOREG ) then
						errReportEx( FB_ERRMSG_INTERNAL, "more than 2 variables in an asm line" )
						exit sub
					end if
					address = iif( scratch = PREG_IP, "r12", "r14" )
					if( isglobal ) then
						hLoadAddr( scratch, n->sym, 0 )
					else
						hLea( scratch, hFrameMem( ofs ) )
					end if
					scratch = iif( scratch = PREG_IP, PREG_LR, NOREG )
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

	var i = hIns( NULL, INS_CALL or INS_KEEP )
	i->op = OP_RAW
	i->imm = hAddText( ln )
	ctx.hasasm = TRUE
end sub

private sub _emitComment( byval text as zstring ptr )
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' register allocation
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hIsVreg( byval r as integer ) as integer
	function = (r >= 0) and (r < PREG)
end function

'' remove instructions whose result isn't used, count the reads and find the live ranges
private sub hFindRanges( )
	'' count reads
	for i as integer = 0 to insCount - 1
		with( insTB[i] )
			for k as integer = iif( .flags and INS_DEF2, 2, 1 ) to 3
				if( hIsVreg( .r(k) ) ) then
					vregTB[.r(k)].reads += 1
				end if
			next
		end with
	next

	'' backwards, so that a chain of unused values disappears
	for i as integer = insCount - 1 to 0 step -1
		with( insTB[i] )
			if( ((.flags and (INS_KEEP or INS_DEF2)) = 0) and ((.flags and (INS_DEF or INS_RW)) <> 0) ) then
				if( hIsVreg( .r(0) ) ) then
					if( vregTB[.r(0)].reads <= 0 ) then
						for k as integer = 1 to 3
							if( hIsVreg( .r(k) ) ) then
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
				if( hIsVreg( .r(k) ) ) then
					with( vregTB[.r(k)] )
						if( .first < 0 ) then .first = i
						.last = i
					end with
				end if
			next
		end with
	next
end sub

'' add a physical register to the masks of core and S registers
private sub hAddPreg( byval r as integer, byref ints as ulong, byref fps as ulong )
	if( r >= PREG_D ) then
		fps or= 3ul shl ((r - PREG_D) * 2)
	elseif( r >= PREG_S ) then
		fps or= 1ul shl (r - PREG_S)
	elseif( r >= PREG ) then
		ints or= 1ul shl (r - PREG)
	end if
end sub

'' ints/fps(i) = physical registers that can't hold another value from instruction i to i + 1
private sub hFindBusy( byval ints as ulong ptr, byval fps as ulong ptr )
	dim as ulong liveint = ctx.resint, livefp = ctx.resfp
	for i as integer = insCount - 1 to 0 step -1
		with( insTB[i] )
			dim as ulong intdefs = 0, fpdefs = 0
			if( .flags and (INS_DEF or INS_RW) ) then
				hAddPreg( .r(0), intdefs, fpdefs )
			end if
			if( .flags and INS_DEF2 ) then
				hAddPreg( .r(1), intdefs, fpdefs )
			end if
			if( .flags and INS_CALL ) then
				intdefs or= &h500F
				fpdefs or= &hFFFF
			end if
			ints[i] = liveint or intdefs
			fps[i] = livefp or fpdefs

			liveint and= not intdefs
			livefp and= not fpdefs
			if( .flags and INS_CALL ) then
				liveint or= .usesint
				livefp or= .usesfp
			end if
			if( .flags and INS_RW ) then
				hAddPreg( .r(0), liveint, livefp )
			end if
			for k as integer = iif( .flags and INS_DEF2, 2, 1 ) to 3
				hAddPreg( .r(k), liveint, livefp )
			next
		end with
	next
end sub

private sub hAllocSlot( byval v as ARMVREG ptr )
	v->phys = -1
	ctx.framemax += 8
	v->slot = -ctx.framemax
	if( v->rclass = CLS_FP ) then
		ctx.fpspilled = TRUE
	end if
end sub

'' D register number of a physical VFP register, or -1 for the upper half
private function hPregToPhys( byval r as integer ) as integer
	if( r >= PREG_D ) then
		function = r - PREG_D
	elseif( r >= PREG_S ) then
		function = iif( r and 1, -1, (r - PREG_S) \ 2 )
	else
		function = r - PREG
	end if
end function

private sub hAllocRegs( byval savedint as ubyte ptr, byval savedfp as ubyte ptr )
	dim as ulong ptr ints = allocate( (insCount + 1) * sizeof( ulong ) )
	dim as ulong ptr fps = allocate( (insCount + 1) * sizeof( ulong ) )
	hFindBusy( ints, fps )

	'' owner(class, register) = virtual register, or -1
	dim as integer owner(0 to 1, 0 to 15)
	for i as integer = 0 to 15
		owner(0, i) = -1
		owner(1, i) = -1
	next

	for i as integer = 0 to insCount - 1
		var ins = @insTB[i]

		'' values that are read here for the last time
		for k as integer = 0 to 3
			var r = ins->r(k)
			if( hIsVreg( r ) ) then
				var v = @vregTB[r]
				if( (v->last = i) and (v->first < i) and (v->phys >= 0) ) then
					if( owner(v->rclass, v->phys) = r ) then
						owner(v->rclass, v->phys) = -1
					end if
				end if
			end if
		next

		dim as integer otherdef = -1
		for k as integer = 0 to 1
			var r = ins->r(k)
			if( hIsVreg( r ) = FALSE ) then
				continue for
			end if
			var v = @vregTB[r]
			if( (v->first <> i) or (v->phys >= 0) or (v->slot <> 0) ) then
				continue for
			end if

			'' registers that are used by others in this range
			dim as ulong busy = 0
			if( v->rclass = CLS_INT ) then
				for j as integer = i to v->last - 1
					busy or= ints[j]
				next
			else
				dim as ulong s = 0
				for j as integer = i to v->last - 1
					s or= fps[j]
				next
				for j as integer = 0 to 15
					if( s and (3ul shl (j * 2)) ) then busy or= 1ul shl j
				next
			end if
			if( ctx.naked ) then
				busy or= iif( v->rclass = CLS_INT, &hFFF0, &hFF00 )
			end if
			if( otherdef >= 0 ) then
				busy or= 1ul shl otherdef
			end if

			'' copied from/to another register? try to use the same one
			dim as integer reg = -1
			if( ((ins->flags and INS_MOV) <> 0) and (k = 0) ) then
				if( ins->r(1) >= PREG ) then
					reg = hPregToPhys( ins->r(1) )
				elseif( vregTB[ins->r(1)].last = i ) then
					reg = vregTB[ins->r(1)].phys
				end if
				if( reg >= 0 ) then
					if( (owner(v->rclass, reg) >= 0) or ((busy and (1ul shl reg)) <> 0) ) then
						reg = -1
					end if
				end if
			end if
			if( (reg < 0) and (v->last > i) ) then
				var l = @insTB[v->last]
				if( ((l->flags and INS_MOV) <> 0) and (l->r(0) >= PREG) and (l->r(1) = r) ) then
					reg = hPregToPhys( l->r(0) )
					if( reg >= 0 ) then
						if( (owner(v->rclass, reg) >= 0) or ((busy and (1ul shl reg)) <> 0) ) then
							reg = -1
						end if
					end if
				end if
			end if

			var regs = iif( v->rclass = CLS_INT, @intRegTB(0), @fpRegTB(0) )
			var regcount = iif( v->rclass = CLS_INT, ubound( intRegTB ), ubound( fpRegTB ) ) + 1
			if( reg < 0 ) then
				for j as integer = 0 to regcount - 1
					if( (owner(v->rclass, regs[j]) < 0) and ((busy and (1ul shl regs[j])) = 0) ) then
						reg = regs[j]
						exit for
					end if
				next
			end if
			if( reg < 0 ) then
				'' spill the value that lives the longest
				dim as integer victim = -1
				for j as integer = 0 to regcount - 1
					if( (busy and (1ul shl regs[j])) = 0 ) then
						if( victim < 0 orelse vregTB[owner(v->rclass, regs[j])].last > vregTB[owner(v->rclass, victim)].last ) then
							victim = regs[j]
						end if
					end if
				next
				if( victim >= 0 ) then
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
				otherdef = reg
				if( v->last > i ) then
					owner(v->rclass, reg) = r
				end if
				if( v->rclass = CLS_INT ) then
					if( reg >= 4 ) then savedint[reg] = TRUE
				else
					if( reg >= 8 ) then savedfp[reg] = TRUE
				end if
			end if
		next
	next

	deallocate( ints )
	deallocate( fps )
end sub

''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
'' writing the instructions
''::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

private function hLabelName( byval label as integer ) as string
	function = ".La32_" + str( label )
end function

'' Constants that are written between the instructions, LDR can only reach 4 KB
private function hPoolLabel( byref value as string, byval canshare as integer ) as string
	if( ctx.poolcount = 0 ) then
		ctx.poolstart = ctx.lines
	end if
	if( canshare ) then
		for i as integer = 0 to ctx.poolcount - 1
			if( poolTB(i) = value ) then
				return hLabelName( poolLabelTB(i) )
			end if
		next
	end if
	if( ctx.poolcount > ubound( poolTB ) ) then
		redim preserve poolTB(0 to ctx.poolcount * 2)
		redim preserve poolLabelTB(0 to ctx.poolcount * 2)
	end if
	poolTB(ctx.poolcount) = value
	poolLabelTB(ctx.poolcount) = hNewLabel( )
	function = hLabelName( poolLabelTB(ctx.poolcount) )
	ctx.poolcount += 1
end function

private sub hFlushPool( byval jumpover as integer )
	if( ctx.poolcount = 0 ) then
		exit sub
	end if
	dim as string l
	if( jumpover ) then
		l = hLabelName( hNewLabel( ) )
		hBody( "b " + l )
	end if
	for i as integer = 0 to ctx.poolcount - 1
		hPut( ctx.body, hLabelName( poolLabelTB(i) ) + !":\n" )
		hBody( ".long " + poolTB(i) )
	next
	ctx.poolcount = 0
	if( jumpover ) then
		hPut( ctx.body, l + !":\n" )
	end if
end sub

private function hRegName( byval reg as integer ) as string
	function = iif( reg = 13, "sp", "r" + str( reg ) )
end function

private sub hWriteMovImm( byval reg as integer, byval value as ulong )
	var r = hRegName( reg )
	if( hIsArmImm( value ) ) then
		hBody( "mov " + r + ", #" + str( value ) )
	elseif( hIsArmImm( not value ) ) then
		hBody( "mvn " + r + ", #" + str( culng( not value ) ) )
	elseif( ctx.v7 ) then
		hBody( "movw " + r + ", #" + str( value and &hFFFF ) )
		if( value > &hFFFF ) then
			hBody( "movt " + r + ", #" + str( value shr 16 ) )
		end if
	else
		hBody( "ldr " + r + ", " + hPoolLabel( "0x" + hex( value, 8 ), TRUE ) )
	end if
end sub

'' d = b + ofs, doesn't need another register
private sub hWriteAddImm( byval d as integer, byval b as integer, byval ofs as longint )
	if( ofs = 0 ) then
		if( d <> b ) then
			hBody( "mov " + hRegName( d ) + ", " + hRegName( b ) )
		end if
		exit sub
	end if

	dim as string op = iif( ofs < 0, "sub ", "add " )
	dim as ulongint n = abs( ofs )
	dim as integer shift = 0
	while( n <> 0 )
		while( (n and (3ull shl shift)) = 0 )
			shift += 2
		wend
		dim as ulongint part = n and (255ull shl shift)
		hBody( op + hRegName( d ) + ", " + hRegName( b ) + ", #" + str( part ) )
		b = d
		n -= part
	wend
end sub

private function hFitsOffset( byval ofs as longint, byval range as integer ) as integer
	function = (abs( ofs ) <= range) and ((range <> RANGE_VFP) or ((ofs and 3) = 0))
end function

'' text of a memory operand; may write instructions that calculate the address into another register
private function hMemText _
	( _
		byval kind as integer, _
		byval basereg as integer, _
		byval ofs as longint, _
		byval range as integer, _
		byval addrreg as integer = 12 _
	) as string

	select case( kind )
	case MEM_FRAME
		basereg = 11
		if( ofs < 0 ) then
			ofs -= ctx.shift
		end if
		if( (hFitsOffset( ofs, range ) = FALSE) andalso hFitsOffset( ofs + ctx.framesize, range ) ) then
			basereg = 13
			ofs += ctx.framesize
		end if
	case MEM_SP
		basereg = 13
	end select

	if( hFitsOffset( ofs, range ) = FALSE ) then
		'' (addresses wrap around)
		ofs = *cptr( long ptr, @ofs )
	end if
	if( hFitsOffset( ofs, range ) = FALSE ) then
		dim as longint low = abs( ofs ) and iif( range = RANGE_VFP, 1020, range )
		if( ofs < 0 ) then
			low = -low
		end if
		hWriteAddImm( addrreg, basereg, ofs - low )
		basereg = addrreg
		ofs = low
	end if

	if( ofs = 0 ) then
		function = "[" + hRegName( basereg ) + "]"
	else
		function = "[" + hRegName( basereg ) + ", #" + str( ofs ) + "]"
	end if
end function

private sub hWriteAddr( byval reg as integer, byval ins as ARMINS ptr )
	var r = hRegName( reg )
	dim as string s = *ins->sym
	dim as longint ofs = ins->imm

	if( ctx.pic ) then
		'' relative to the PC, which is 8 bytes after the instruction
		var l = hLabelName( hNewLabel( ) )
		if( ins->isexternal ) then
			hBody( "ldr " + r + ", " + hPoolLabel( s + "(GOT_PREL)+(.-(" + l + "+8))", FALSE ) )
			hPut( ctx.body, l + !":\n" )
			hBody( "ldr " + r + ", [pc, " + r + "]" )
		else
			s += "-(" + l + "+8)"
			if( ctx.v7 ) then
				hBody( "movw " + r + ", #:lower16:(" + s + ")" )
				hBody( "movt " + r + ", #:upper16:(" + s + ")" )
			else
				hBody( "ldr " + r + ", " + hPoolLabel( s, FALSE ) )
			end if
			hPut( ctx.body, l + !":\n" )
			hBody( "add " + r + ", pc, " + r )
		end if
	elseif( ctx.v7 ) then
		'' (the offset in the object file has only 16 bits)
		if( (ofs <> 0) and (abs( ofs ) < 32768) ) then
			s = "(" + s + iif( ofs > 0, "+", "" ) + str( ofs ) + ")"
			ofs = 0
		end if
		hBody( "movw " + r + ", #:lower16:" + s )
		hBody( "movt " + r + ", #:upper16:" + s )
	else
		if( ofs <> 0 ) then
			s += iif( ofs > 0, "+", "" ) + str( ofs )
			ofs = 0
		end if
		hBody( "ldr " + r + ", " + hPoolLabel( s, TRUE ) )
	end if

	if( ofs <> 0 ) then
		hWriteAddImm( reg, reg, ofs )
	end if
end sub

'' inline asm: insert the offsets of the variables
private sub hWriteRaw( byref text as string )
	dim as string s = text
	do
		var a = instr( s, chr( 1 ) )
		if( a = 0 ) then
			exit do
		end if
		var b = instr( a + 1, s, chr( 1 ) )
		dim as longint ofs = vallng( mid( s, a + 1, b - a - 1 ) )
		if( ofs < 0 ) then
			ofs -= ctx.shift
		end if
		s = left( s, a - 1 ) + str( ofs ) + mid( s, b + 1 )
	loop
	hBody( s )
end sub

'' store a result that has no register
private sub hWriteSpill( byval r as integer, byval reg as integer, byval otherreg as integer )
	with( vregTB[r] )
		if( .rclass = CLS_FP ) then
			var m = hMemText( MEM_FRAME, 0, .slot, RANGE_VFP )
			hBody( "vstr d" + str( reg \ 2 ) + ", " + m )
		elseif( (otherreg = 12) andalso _
		        ((hFitsOffset( .slot - ctx.shift, RANGE_WORD ) = FALSE) and _
		         (hFitsOffset( .slot - ctx.shift + ctx.framesize, RANGE_WORD ) = FALSE)) ) then
			'' both r12 and r14 hold results
			hBody( "push {r0}" )
			hWriteAddImm( 0, 11, .slot - ctx.shift )
			hBody( "str " + hRegName( reg ) + ", [r0]" )
			hBody( "pop {r0}" )
		else
			var m = hMemText( MEM_FRAME, 0, .slot, RANGE_WORD )
			hBody( "str " + hRegName( reg ) + ", " + m )
		end if
	end with
end sub

private sub hWriteIns( byval ins as ARMINS ptr )
	dim as integer reg(0 to 3)
	dim as integer spill0 = FALSE, spill1 = FALSE

	if( (ins->op = OP_TEXT) and (ins->tmpl = NULL) ) then
		exit sub
	end if

	if( ctx.poolcount > 0 ) then
		if( ctx.lines - ctx.poolstart + ctx.poolcount > 800 ) then
			hFlushPool( TRUE )
		end if
	end if

	'' Real registers, spilled values are loaded into r12/r14 or d14/d15. VFP registers first,
	'' because r12 may be needed for the address. The base of a memory operand gets r12, then
	'' r12 can also be used for big offsets.
	var hasmem = (ins->memkind <> MEM_NONE)
	dim as integer nextfp = 28
	dim as integer nextint = iif( hasmem, 14, 12 )
	for pass as integer = CLS_FP to CLS_INT step -1
		for k as integer = 3 to 0 step -1
			var r = ins->r(k)
			if( r < 0 ) then
				reg(k) = 0
				continue for
			elseif( r >= PREG_D ) then
				reg(k) = (r - PREG_D) * 2
				continue for
			elseif( r >= PREG_S ) then
				reg(k) = r - PREG_S
				continue for
			elseif( r >= PREG ) then
				reg(k) = r - PREG
				continue for
			end if

			var v = @vregTB[r]
			if( v->rclass <> pass ) then
				continue for
			end if
			if( v->phys >= 0 ) then
				reg(k) = iif( v->rclass = CLS_FP, v->phys * 2, v->phys )
				continue for
			end if

			var iswritten = ((k = 0) and ((ins->flags and (INS_DEF or INS_RW)) <> 0)) or _
			                ((k = 1) and ((ins->flags and INS_DEF2) <> 0))
			if( iswritten and ((ins->flags and INS_RW) = 0) ) then
				'' only written, can be the same as an operand
				if( v->rclass = CLS_FP ) then
					reg(k) = 28
				else
					reg(k) = iif( k = 0, 14, 12 )
				end if
			else
				dim as integer same = -1
				for j as integer = k + 1 to 3
					if( ins->r(j) = r ) then same = j
				next
				if( same >= 0 ) then
					reg(k) = reg(same)
				elseif( v->rclass = CLS_FP ) then
					reg(k) = nextfp
					nextfp += 2
					var m = hMemText( MEM_FRAME, 0, v->slot, RANGE_VFP )
					hBody( "vldr d" + str( reg(k) \ 2 ) + ", " + m )
				else
					if( hasmem and (k = 3) ) then
						reg(k) = 12
					else
						reg(k) = nextint
						nextint = iif( nextint = 12, 14, 12 )
					end if
					var m = hMemText( MEM_FRAME, 0, v->slot, RANGE_WORD, reg(k) )
					hBody( "ldr " + hRegName( reg(k) ) + ", " + m )
				end if
			end if
			if( iswritten ) then
				if( k = 0 ) then
					spill0 = TRUE
				else
					spill1 = TRUE
				end if
			end if
		next
	next

	select case as const( ins->op )
	case OP_MOVI
		hWriteMovImm( reg(0), ins->imm )

	case OP_LEA
		if( ins->memkind = MEM_FRAME ) then
			hWriteAddImm( reg(0), 11, iif( ins->imm < 0, ins->imm - ctx.shift, ins->imm ) )
		elseif( ins->memkind = MEM_SP ) then
			hWriteAddImm( reg(0), 13, ins->imm )
		else
			hWriteAddImm( reg(0), reg(3), *cptr( long ptr, @ins->imm ) )
		end if

	case OP_ADDR
		hWriteAddr( reg(0), ins )

	case OP_ADR
		'' the constants must be reachable, they can't be written after the table
		if( (ctx.poolcount > 0) andalso ((ctx.lines - ctx.poolstart + ctx.poolcount) * 4 + ins->imm > 3500) ) then
			hFlushPool( TRUE )
		end if
		hBody( "adr " + hRegName( reg(0) ) + ", " + hLabelName( ins->label ) )

	case OP_LABEL
		if( ins->sym ) then
			hPut( ctx.body, *ins->sym + !":\n" )
		else
			hPut( ctx.body, hLabelName( ins->label ) + !":\n" )
		end if

	case OP_RAW
		hWriteRaw( txtTB(ins->imm) )

	case else
		'' nothing to copy?
		if( ((ins->flags and INS_MOV) <> 0) and (reg(0) = reg(1)) and (spill0 = FALSE) ) then
			exit sub
		end if

		dim as string m
		if( hasmem ) then
			m = hMemText( ins->memkind, reg(3), ins->imm, ins->range )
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
				if( c = asc( "d" ) ) then
					n \= 2
				end if
				num = chr( c ) + str( n )
				hPutZ( ctx.body, @num )
			case asc( "I" )
				num = str( ins->imm )
				hPutZ( ctx.body, @num )
			case asc( "S" )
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
		ctx.lines += 1
	end select

	if( spill1 ) then
		'' (r12 first, then it's free for the address of the other one)
		hWriteSpill( ins->r(1), reg(1), iif( spill0, 12, 0 ) )
	end if
	if( spill0 ) then
		hWriteSpill( ins->r(0), reg(0), 0 )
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
	dim as ARMARGSTATE st

	st.nofp = hHasNoFpRegs( proc )

	'' With variable arguments the prolog stores r0-r3, so that they and the arguments on the
	'' stack are one block. Otherwise only the registers that are used are stored.
	var home = hIsVariadic( proc )
	dim as longint stackofs = 8 + iif( home, 16, 0 )

	'' address of the structure result: first argument
	if( symbProcReturnsOnStack( proc ) ) then
		var res = proc->proc.ext->res
		dim as longint ofs = 8
		if( home = FALSE ) then
			hAlloca( ofs, 4 )
			hStoreMem( PREG + 0, hFrameMem( ofs ), FB_DATATYPE_ULONG )
		end if
		st.ngrn = 1
		if( res ) then
			res->ofs = ofs
		end if
	end if

	type SPLITPARAM
		dst as longint
		count as integer
		size as longint
	end type
	dim as SPLITPARAM split

	var param = symbGetProcLastParam( proc )
	while( param )
		if( symbGetParamMode( param ) <> FB_PARAMMODE_VARARG ) then
			dim as integer dtype = any
			dim as FBSYMBOL ptr subtype = any
			dim as longint ofs = any
			symbGetRealParamDtype( param, dtype, subtype )
			dim as ARMARGLOC al
			hClassifyArg( al, st, dtype, subtype )

			if( al.kind = ARG_STACK ) then
				ofs = stackofs + al.ofs
			elseif( home ) then
				'' (also ARG_SPLIT)
				ofs = 8 + al.reg * 4
			else
				hAlloca( ofs, al.size )
				var m = hFrameMem( ofs )
				if( al.kind = ARG_FR ) then
					for i as integer = 0 to al.count - 1
						hStoreMem( hFpPreg( al.reg + i * (al.elemsize \ 4), al.elemsize ), m, _
							iif( al.elemsize = 4, FB_DATATYPE_SINGLE, FB_DATATYPE_DOUBLE ), i * al.elemsize )
					next
				elseif( (al.count = 1) and (al.isudt = FALSE) and (hIsFp( dtype ) = FALSE) ) then
					hStoreMem( PREG + al.reg, m, dtype )
				else
					'' (hAlloca() aligns to 8 bytes, there's enough space for whole registers)
					for i as integer = 0 to al.count - 1
						hStoreMem( PREG + al.reg + i, m, FB_DATATYPE_ULONG, i * 4 )
					next
					if( al.kind = ARG_SPLIT ) then
						split.dst = ofs + al.count * 4
						split.size = al.size - al.count * 4
					end if
				end if
			end if

			var s = symbGetParamVar( param )
			if( s ) then
				s->ofs = ofs
			end if
		end if
		param = symbGetProcPrevParam( proc, param )
	wend

	ctx.vararg = st

	'' the rest of a structure, after all registers are saved
	if( split.size > 0 ) then
		hCopy( hFrameMem( split.dst ), hFrameMem( stackofs ), split.size )
	end if
end sub

private sub _emitProcBegin( byval proc as FBSYMBOL ptr, byval initlabel as FBSYMBOL ptr )
	irhlEmitProcBegin( )

	insCount = 0
	vregCount = 0
	txtCount = 0
	ctx.inproc = TRUE
	ctx.naked = symbIsNaked( proc )
	ctx.hasasm = FALSE
	ctx.fpspilled = FALSE
	ctx.frame = 0
	ctx.framemax = 0
	ctx.outmax = 0
	ctx.scopelevel = 0
	ctx.resint = 0
	ctx.resfp = 0
	ctx.resnofp = hHasNoFpRegs( proc )
	ctx.lnum = -1

	if( ctx.naked = FALSE ) then
		hSaveParams( proc )
	end if
end sub

private sub _emitProcEnd _
	( _
		byval proc as FBSYMBOL ptr, _
		byval initlabel as FBSYMBOL ptr, _
		byval exitlabel as FBSYMBOL ptr _
	)

	dim as ubyte savedint(0 to 15), savedfp(0 to 15)
	var pname = *symbGetMangledName( proc )
	var unwind = (env.clopt.unwindinfo or env.clopt.debuginfo) and (ctx.naked = FALSE)
	var home = hIsVariadic( proc ) and (ctx.naked = FALSE)

	hFindRanges( )
	hAllocRegs( @savedint(0), @savedfp(0) )

	'' inline asm may change any register
	if( ctx.hasasm ) then
		for i as integer = 4 to 10
			savedint(i) = TRUE
		next
	end if

	'' saved registers: {r4-r10, r11, r14}, {d8-d15}
	dim as string intlist
	dim as integer intcount = 0, fpcount = 0
	for i as integer = 4 to 10
		if( savedint(i) ) then
			intlist += "r" + str( i ) + ", "
			intcount += 1
		end if
	next
	for i as integer = 8 to 15
		if( savedfp(i) ) then
			fpcount = i - 7
		end if
	next
	if( ctx.fpspilled or ctx.hasasm ) then
		fpcount = 8
	end if
	dim as string fplist = iif( fpcount = 1, "{d8}", "{d8-d" + str( 7 + fpcount ) + "}" )
	var savesize = intcount * 4 + fpcount * 8

	ctx.shift = (savesize + 7) and (not 7ll)
	ctx.framesize = ctx.shift + ((ctx.framemax + 7) and (not 7ll)) + ((ctx.outmax + 7) and (not 7ll))

	'' header
	hPut( ctx.body, !"\n" )
	hBody( ".text" )
	hBody( ".p2align 2" )
	if( symbIsPrivate( proc ) = FALSE ) then
		hBody( ".globl " + pname )
	end if
	hBody( ".type " + pname + ", %function" )
	hPut( ctx.body, pname + !":\n" )

	'' prolog
	if( ctx.naked = FALSE ) then
		var cfa = iif( home, 24, 8 )
		if( unwind ) then
			hBody( ".fnstart" )
			hBody( ".cfi_startproc" )
		end if
		if( home ) then
			hBody( "push {r0-r3}" )
			if( unwind ) then hBody( ".pad #16" )
		end if
		hBody( "push {" + intlist + "r11, r14}" )
		if( unwind ) then hBody( ".save {" + intlist + "r11, r14}" )
		if( fpcount > 0 ) then
			hBody( "vpush " + fplist )
			if( unwind ) then hBody( ".vsave " + fplist )
		end if
		hWriteAddImm( 11, 13, savesize )
		if( unwind ) then
			hBody( ".setfp r11, sp, #" + str( savesize ) )
			hBody( ".cfi_def_cfa 11, " + str( cfa ) )
			hBody( ".cfi_offset 14, " + str( 4 - cfa ) )
			hBody( ".cfi_offset 11, " + str( -cfa ) )
			dim as integer ofs = -cfa - intcount * 4
			for i as integer = 4 to 10
				if( savedint(i) ) then
					hBody( ".cfi_offset " + str( i ) + ", " + str( ofs ) )
					ofs += 4
				end if
			next
			for i as integer = 0 to fpcount - 1
				hBody( ".cfi_offset " + str( 264 + i ) + ", " + str( -cfa - savesize + i * 8 ) )
			next
		end if
		hWriteAddImm( 13, 13, savesize - ctx.framesize )
	end if

	for i as integer = 0 to insCount - 1
		hWriteIns( @insTB[i] )
	next

	'' epilog
	if( ctx.naked = FALSE ) then
		if( fpcount > 0 ) then
			hWriteAddImm( 13, 11, -savesize )
			hBody( "vpop " + fplist )
		elseif( ctx.framesize > savesize ) then
			hWriteAddImm( 13, 11, -savesize )
		end if
		if( home ) then
			hBody( "pop {" + intlist + "r11, r14}" )
			hBody( "add sp, sp, #16" )
			hBody( "bx r14" )
		else
			hBody( "pop {" + intlist + "r11, pc}" )
		end if
		hFlushPool( FALSE )
		if( unwind ) then
			hBody( ".cfi_endproc" )
			hBody( ".fnend" )
		end if
	else
		hFlushPool( FALSE )
	end if
	if( ctx.hasasm ) then
		'' constants of the inline asm
		hBody( ".ltorg" )
	end if
	hBody( ".size " + pname + ", .-" + pname )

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
		align = 4
	else
		select case( symbGetType( sym ) )
		case FB_DATATYPE_STRUCT
			align = hStructAlign( sym->subtype )
		case FB_DATATYPE_FIXSTR
			align = 1
		case else
			align = typeGetSize( symbGetType( sym ) )
		end select
	end if
	if( (align > 8) or (hLog2( align ) < 0) ) then
		align = 4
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
	if( (symbIsCommon( sym ) or symbIsPublic( sym )) = FALSE ) then
		hFoot( ".local " + n )
	end if
	hFoot( ".comm " + n + "," + str( symbGetRealSize( sym ) ) + "," + str( hGetAlign( sym ) ) )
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
	'' (the linker needs the size if it copies the variable of a shared library)
	hFoot( ".type " + *symbGetMangledName( sym ) + ", %object" )
	hFoot( ".size " + *symbGetMangledName( sym ) + ", " + str( symbGetRealSize( sym ) ) )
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
	hFoot( !"\t.long " + s )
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
	ctx.hard = hIsHardFloat( )
	ctx.v7 = (fbGetOption( FB_COMPOPT_CPUTYPE ) >= FB_CPUTYPE_ARMV7A)
	ctx.pic = fbGetOption( FB_COMPOPT_PIC ) or (fbGetOption( FB_COMPOPT_TARGET ) = FB_COMPTARGET_ANDROID)
	ctx.labelcount = 0
	ctx.lines = 0
	ctx.poolcount = 0
	ctx.inproc = FALSE
	ctx.filecount = 0
	ctx.filenum = 0
	ctx.lastfile = ""

	hBody( ".syntax unified" )
	hBody( ".arch " + iif( ctx.v7, "armv7-a", "armv6" ) )
	hBody( ".fpu " + iif( ctx.v7, "vfpv3-d16", "vfp" ) )
	'' the same build attributes as in C: 28 = arguments in VFP registers, 20..23 = IEEE floats,
	'' 24/25 = 8-byte alignment of the stack, 26 = enums are int, 18 = size of wchar_t,
	'' 34 = unaligned access
	if( ctx.hard ) then
		hBody( ".eabi_attribute 28, 1" )
	end if
	hBody( ".eabi_attribute 20, 1" )
	hBody( ".eabi_attribute 21, 1" )
	hBody( ".eabi_attribute 23, 3" )
	hBody( ".eabi_attribute 24, 1" )
	hBody( ".eabi_attribute 25, 1" )
	hBody( ".eabi_attribute 26, 2" )
	hBody( ".eabi_attribute 34, 1" )
	if( typeGetSize( FB_DATATYPE_WCHAR ) >= 2 ) then
		hBody( ".eabi_attribute 18, " + str( typeGetSize( FB_DATATYPE_WCHAR ) ) )
	end if
	hBody( ".arm" )
	if( env.clopt.unwindinfo or env.clopt.debuginfo ) then
		hBody( ".cfi_sections .debug_frame" )
	end if

	function = TRUE
end function

private sub hAddGlobalCtorDtor( byval proc as FBSYMBOL ptr )
	if( symbGetIsFuncPtr( proc ) orelse (symbGetProcIsEmitted( proc ) = FALSE) ) then
		exit sub
	end if

	dim as string section
	if( symbGetIsGlobalCtor( proc ) ) then
		section = ".init_array"
	elseif( symbGetIsGlobalDtor( proc ) ) then
		section = ".fini_array"
	else
		exit sub
	end if

	'' same names as gcc uses, the linker sorts them
	var priority = symbGetProcPriority( proc )
	if( priority <> 0 ) then
		section += "." + right( "0000" + str( priority ), 5 )
	end if

	hSection( section )
	hFoot( ".p2align 2" )
	hFoot( !"\t.long " + *symbGetMangledName( proc ) )
end sub

private sub _emitEnd( )
	symbForEachGlobal( FB_SYMBCLASS_VAR, @hMaybeEmitGlobalVar )
	'' DATA array initializers can reference globals by taking their address,
	'' so they must be emitted after the other global declarations.
	irForEachDataStmt( @hEmitVariable )
	symbForEachGlobal( FB_SYMBCLASS_PROC, @hAddGlobalCtorDtor )

	hFoot( ".section .note.GNU-stack,"""",%progbits" )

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

dim shared as IR_VTBL irgasarm_vtbl = _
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
