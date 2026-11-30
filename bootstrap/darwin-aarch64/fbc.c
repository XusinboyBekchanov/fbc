typedef   signed char       int8;
typedef unsigned char      uint8;
typedef   signed short      int16;
typedef unsigned short     uint16;
typedef   signed int        int32;
typedef unsigned int       uint32;
typedef   signed long long  int64;
typedef unsigned long long uint64;
typedef struct { char *data; int64 len; int64 size; } FBSTRING;
typedef int8 boolean;
struct $13FBGNUARCHINFO {
	char* GNUID;
	int64 CPUTYPE;
};
#define __FB_STATIC_ASSERT( expr ) extern int __$fb_structsizecheck[(expr) ? 1 : -1]
__FB_STATIC_ASSERT( sizeof( struct $13FBGNUARCHINFO ) == 16 );
struct $7TLISTTB;
struct $7TLISTTB {
	struct $7TLISTTB* NEXT;
	void* NODETB;
	int64 NODES;
};
__FB_STATIC_ASSERT( sizeof( struct $7TLISTTB ) == 24 );
struct $9TLISTNODE;
struct $9TLISTNODE {
	struct $9TLISTNODE* PREV;
	struct $9TLISTNODE* NEXT;
};
__FB_STATIC_ASSERT( sizeof( struct $9TLISTNODE ) == 16 );
typedef int64 $10LIST_FLAGS;
struct $5TLIST {
	struct $7TLISTTB* TBHEAD;
	struct $7TLISTTB* TBTAIL;
	int64 NODES;
	int64 NODELEN;
	struct $9TLISTNODE* FHEAD;
	void* HEAD;
	void* TAIL;
	$10LIST_FLAGS FLAGS;
};
__FB_STATIC_ASSERT( sizeof( struct $5TLIST ) == 64 );
struct $8HASHITEM;
struct $8HASHITEM {
	char* NAME;
	void* DATA;
	struct $8HASHITEM* PREV;
	struct $8HASHITEM* NEXT;
};
__FB_STATIC_ASSERT( sizeof( struct $8HASHITEM ) == 32 );
struct $11TSTRSETITEM {
	FBSTRING S;
	int64 USERDATA;
	struct $8HASHITEM* HASHITEM;
};
__FB_STATIC_ASSERT( sizeof( struct $11TSTRSETITEM ) == 40 );
struct $10FBC_EXTOPT {
	FBSTRING GAS;
	FBSTRING LD;
	FBSTRING GCC;
};
__FB_STATIC_ASSERT( sizeof( struct $10FBC_EXTOPT ) == 72 );
struct $9FBCIOFILE {
	FBSTRING SRCFILE;
	FBSTRING* OBJFILE;
	int64 IS_CUSTOM_OBJFILE;
};
__FB_STATIC_ASSERT( sizeof( struct $9FBCIOFILE ) == 40 );
struct $8HASHLIST {
	struct $8HASHITEM* HEAD;
	struct $8HASHITEM* TAIL;
};
__FB_STATIC_ASSERT( sizeof( struct $8HASHLIST ) == 16 );
struct $5THASH {
	struct $8HASHLIST* LIST;
	int64 NODES;
	int64 DELSTR;
};
__FB_STATIC_ASSERT( sizeof( struct $5THASH ) == 24 );
struct $7TSTRSET {
	struct $5TLIST LIST;
	struct $5THASH HASH;
};
__FB_STATIC_ASSERT( sizeof( struct $7TSTRSET ) == 88 );
typedef int64 $7FB_LANG;
struct $10FBC_OBJINF {
	$7FB_LANG LANG;
	int64 MT;
};
__FB_STATIC_ASSERT( sizeof( struct $10FBC_OBJINF ) == 16 );
struct $6FBCCTX {
	int64 OPTID;
	struct $9FBCIOFILE* LASTMODULE;
	FBSTRING OBJFILE;
	int64 BACKEND;
	int64 CPUTYPE;
	int64 CPUTYPE_IS_NATIVE;
	int64 ASMSYNTAX;
	int64 EMITASMONLY;
	int64 KEEPASM;
	int64 EMITFINALASMONLY;
	int64 KEEPFINALASM;
	int64 KEEPOBJ;
	int64 VERBOSE;
	int64 SHOWVERSION;
	int64 SHOWHELP;
	int64 PRINT;
	struct $5TLIST MODULES;
	struct $5TLIST RCS;
	struct $9FBCIOFILE XPM;
	struct $7TSTRSET TEMPS;
	struct $5TLIST OBJLIST;
	struct $5TLIST LIBFILES;
	struct $7TSTRSET LIBS;
	struct $7TSTRSET LIBPATHS;
	struct $7TSTRSET EXCLUDEDLIBS;
	struct $7TSTRSET FINALLIBS;
	struct $7TSTRSET FINALLIBPATHS;
	char OUTNAME[261];
	char MAINNAME[261];
	char ENTRY[129];
	int64 MAINSET;
	char MAPFILE[261];
	char SUBSYSTEM[129];
	struct $10FBC_EXTOPT EXTOPT;
	char TARGET[129];
	char TARGETPREFIX[129];
	char SYSROOT[261];
	char XBE_TITLE[129];
	int64 NODEFLIBS;
	int64 NOFBRT0;
	int64 STATICLINK;
	int64 STRIPSYMBOLS;
	char PREFIX[261];
	char BINPATH[261];
	char INCPATH[261];
	char LIBPATH[261];
	char BUILDPREFIX[261];
	struct $10FBC_OBJINF OBJINF;
};
__FB_STATIC_ASSERT( sizeof( struct $6FBCCTX ) == 4104 );
typedef int64 $11FBCTOOLFLAG;
struct $11FBCTOOLINFO {
	char NAME[16];
	char ENV_VARIABLE[16];
	$11FBCTOOLFLAG FLAGS;
	char PATH[261];
};
__FB_STATIC_ASSERT( sizeof( struct $11FBCTOOLINFO ) == 304 );
struct $16__FB_ARRAYDIMTB$ {
	int64 ELEMENTS;
	int64 LBOUND;
	int64 UBOUND;
};
__FB_STATIC_ASSERT( sizeof( struct $16__FB_ARRAYDIMTB$ ) == 24 );
struct $8FBARRAY1IcE {
	char* DATA;
	char* PTR;
	int64 SIZE;
	int64 ELEMENT_LEN;
	int64 DIMENSIONS;
	int64 FLAGS;
	struct $16__FB_ARRAYDIMTB$ DIMTB[1];
};
__FB_STATIC_ASSERT( sizeof( struct $8FBARRAY1IcE ) == 72 );
typedef int64 $7FBCTOOL;
struct $11FBGNUOSINFO {
	char* GNUID;
	int64 OS;
};
__FB_STATIC_ASSERT( sizeof( struct $11FBGNUOSINFO ) == 16 );
struct $12FBOSARCHINFO {
	char* TARGETID;
	int64 OS;
	int64 CPUTYPE;
};
__FB_STATIC_ASSERT( sizeof( struct $12FBOSARCHINFO ) == 24 );
struct $7FBARRAYI8FBSTRINGE {
	FBSTRING* DATA;
	FBSTRING* PTR;
	int64 SIZE;
	int64 ELEMENT_LEN;
	int64 DIMENSIONS;
	int64 FLAGS;
	struct $16__FB_ARRAYDIMTB$ DIMTB[8];
};
__FB_STATIC_ASSERT( sizeof( struct $7FBARRAYI8FBSTRINGE ) == 240 );
struct $7FBARRAYIKvE {
	void* DATA;
	void* PTR;
	int64 SIZE;
	int64 ELEMENT_LEN;
	int64 DIMENSIONS;
	int64 FLAGS;
	struct $16__FB_ARRAYDIMTB$ DIMTB[8];
};
__FB_STATIC_ASSERT( sizeof( struct $7FBARRAYIKvE ) == 240 );
struct $7FBARRAYIvE {
	void* DATA;
	void* PTR;
	int64 SIZE;
	int64 ELEMENT_LEN;
	int64 DIMENSIONS;
	int64 FLAGS;
	struct $16__FB_ARRAYDIMTB$ DIMTB[8];
};
__FB_STATIC_ASSERT( sizeof( struct $7FBARRAYIvE ) == 240 );
struct $18FBC_CMDLINE_OPTION {
	boolean TAKES_ARGUMENT;
	boolean ALLOWED_IN_SOURCE;
	boolean PARSER_RESTART;
	int64 FBC_RESTART;
};
__FB_STATIC_ASSERT( sizeof( struct $18FBC_CMDLINE_OPTION ) == 16 );
void fb_ArrayStrErase( struct $7FBARRAYIvE* );
int64 fb_ArrayLBound( struct $7FBARRAYIKvE*, int64 );
int64 fb_ArrayUBound( struct $7FBARRAYIKvE*, int64 );
void* fb_ErrorThrowAt( int32, char*, void*, void* );
int32 fb_FileOpen( FBSTRING*, uint32, uint32, uint32, int32, int32 );
int32 fb_FileOpenPipe( FBSTRING*, uint32, uint32, uint32, int32, int32, char* );
int32 fb_FileClose( int32 );
int32 fb_FilePutLarge( int32, int64, void*, uint64 );
int32 fb_FileLineInput( int32, void*, int64, int32 );
int32 fb_FileInput( int32 );
int32 fb_InputString( void*, int64, int32 );
int32 rename( char*, char* );
int32 fb_FileFree( void );
int32 fb_FileEof( int32 );
int32 fb_FileKill( FBSTRING* );
void fb_PrintVoid( int32, int32 );
void fb_PrintString( int32, FBSTRING*, int32 );
FBSTRING* fb_StrInit( void*, int64, void*, int64, int32 );
FBSTRING* fb_StrAssign( void*, int64, void*, int64, int32 );
void fb_StrDelete( FBSTRING* );
FBSTRING* fb_StrConcat( FBSTRING*, void*, int64, void*, int64 );
FBSTRING* fb_StrConcatByref( void*, int64, void*, int64, int32 );
int32 fb_StrCompare( void*, int64, void*, int64 );
FBSTRING* fb_StrConcatAssign( void*, int64, void*, int64, int32 );
FBSTRING* fb_StrAllocTempResult( FBSTRING* );
FBSTRING* fb_StrAllocTempDescZ( char* );
FBSTRING* fb_StrAllocTempDescZEx( char*, int64 );
FBSTRING* fb_LongintToStr( int64 );
FBSTRING* fb_StrMid( FBSTRING*, int64, int64 );
int64 fb_StrLen( void*, int64 );
int64 fb_StrInstr( int64, FBSTRING*, FBSTRING* );
FBSTRING* fb_TRIM( FBSTRING* );
int32 fb_VALINT( FBSTRING* );
FBSTRING* fb_LEFT( FBSTRING*, int64 );
FBSTRING* fb_RIGHT( FBSTRING*, int64 );
FBSTRING* fb_StrLcase2( FBSTRING*, int32 );
FBSTRING* fb_StrUcase2( FBSTRING*, int32 );
void fb_Init( int32, char**, int32 );
void fb_InitSignals( void );
void fb_End( int32 );
FBSTRING* fb_ExePath( void );
int32 fb_Shell( FBSTRING* );
int32 fb_Exec( FBSTRING*, FBSTRING* );
FBSTRING* fb_GetEnviron( FBSTRING* );
void LISTINIT( struct $5TLIST*, int64, int64, $10LIST_FLAGS );
void* LISTNEWNODE( struct $5TLIST* );
void* LISTGETHEAD( struct $5TLIST* );
void* LISTGETNEXT( void* );
void STRLISTAPPEND( struct $5TLIST*, FBSTRING* );
void STRLISTINIT( struct $5TLIST*, int64 );
static void _ZN11TSTRSETITEMaSERKS_( struct $11TSTRSETITEM*, struct $11TSTRSETITEM* );
void STRSETADD( struct $7TSTRSET*, FBSTRING*, int64 );
void STRSETDEL( struct $7TSTRSET*, FBSTRING* );
void STRSETCOPY( struct $7TSTRSET*, struct $7TSTRSET* );
void STRSETINIT( struct $7TSTRSET*, int64 );
void ERRPREINIT( void );
int64 ERRGETCOUNT( void );
typedef int64 $12FB_ERRMSGOPT;
void ERRREPORTEX( int64, char*, int64, $12FB_ERRMSGOPT, char* );
void ERRREPORTWARN( int64, char*, $12FB_ERRMSGOPT, char* );
void ERRREPORTWARNEX( int64, char*, int64, $12FB_ERRMSGOPT, char* );
void FBINIT( int64, char*, int64 );
void FBEND( void );
void FBCOMPILE( char*, char*, FBSTRING*, int64 );
int64 FBSHOULDRESTART( void );
typedef int64 $16FB_RESTART_FLAGS;
void FBRESTARTBEGINREQUEST( $16FB_RESTART_FLAGS );
void FBRESTARTENDREQUEST( $16FB_RESTART_FLAGS );
int64 FBRESTARTGETCOUNT( void );
void FBGLOBALINIT( void );
void FBADDINCLUDEPATH( FBSTRING* );
void FBADDPREDEFINE( FBSTRING* );
void FBADDPREINCLUDE( FBSTRING* );
void FBSETOPTION( int64, int64 );
int64 FBGETOPTION( int64 );
void FBSETLIBS( struct $7TSTRSET*, struct $7TSTRSET* );
void FBGETLIBS( struct $7TSTRSET*, struct $7TSTRSET* );
FBSTRING* FBGETTARGETID( void );
FBSTRING* FBGETHOSTID( void );
int64 FBIDENTIFYOS( FBSTRING* );
int64 FBDEFAULTCPUTYPEFROMCPUFAMILYID( int64, FBSTRING* );
char* FBGETGCCARCH( void );
char* FBGETFBCARCH( void );
int64 FBGETBITS( void );
int64 FBGETHOSTBITS( void );
int64 FBGETCPUFAMILY( void );
int64 FBIDENTIFYFBCARCH( FBSTRING* );
int64 FBTARGETSUPPORTSELF( void );
int64 FBISCROSSCOMP( void );
typedef int64 $10FB_BACKEND;
FBSTRING* FBGETBACKENDNAME( $10FB_BACKEND );
$7FB_LANG FBGETLANGID( char* );
int64 HFILEEXISTS( char* );
FBSTRING* HSTRIPEXT( FBSTRING* );
FBSTRING* HSTRIPPATH( char* );
FBSTRING* HSTRIPFILENAME( char* );
FBSTRING* HGETFILEEXT( char* );
void HREPLACESLASH( char*, int64 );
FBSTRING* PATHSTRIPDIV( FBSTRING* );
FBSTRING* STRUNQUOTE( FBSTRING* );
FBSTRING* HREPLACE( char*, char*, char* );
void HSPLITSTR( FBSTRING*, FBSTRING*, struct $7FBARRAYI8FBSTRINGE* );
void OBJINFOREADOBJ( FBSTRING* );
void OBJINFOREADLIBFILE( FBSTRING* );
void OBJINFOREADLIB( FBSTRING*, struct $5TLIST* );
int64 OBJINFOREADNEXT( FBSTRING* );
char* OBJINFOGETFILENAME( void );
void OBJINFOREADEND( void );
int64 fb_FileLen( char* );
static void _ZN10FBC_EXTOPTC1Ev( struct $10FBC_EXTOPT* );
static void _ZN10FBC_EXTOPTaSERKS_( struct $10FBC_EXTOPT*, struct $10FBC_EXTOPT* );
static void _ZN10FBC_EXTOPTD1Ev( struct $10FBC_EXTOPT* );
static void _ZN9FBCIOFILEC1Ev( struct $9FBCIOFILE* );
static void _ZN9FBCIOFILEaSERKS_( struct $9FBCIOFILE*, struct $9FBCIOFILE* );
static void _ZN9FBCIOFILED1Ev( struct $9FBCIOFILE* );
static void _ZN6FBCCTXC1Ev( struct $6FBCCTX* );
static void _ZN6FBCCTXaSERKS_( struct $6FBCCTX*, struct $6FBCCTX* );
static void _ZN6FBCCTXD1Ev( struct $6FBCCTX* );
static void FBCFINDBIN( int64, FBSTRING* );
static void HPRINTVERSION( int64 );
static void FBCINIT( void );
static void HSETOUTNAME( void );
static void FBCEND( int64 );
static void FBCADDTEMP( FBSTRING* );
static void FBCREMOVETEMP( FBSTRING* );
static FBSTRING* FBCADDOBJ( FBSTRING* );
static FBSTRING* HGET1STOUTPUTLINEFROMCOMMAND( FBSTRING* );
static FBSTRING* FBCQUERYCC( FBSTRING* );
static FBSTRING* FBCBUILDPATHTOLIBFILE( char* );
static FBSTRING* FBCFINDSYSROOT( void );
static FBSTRING* FBCFINDLIBFILE( char* );
static void FBCADDDEFLIBPATH( FBSTRING* );
static void FBCADDLIBPATHFOR( char* );
static int64 FBCRUNBIN( char*, int64, FBSTRING* );
static int64 CLEARDEFLIST( FBSTRING* );
static int64 HGENERATEEMPTYDEFFILE( FBSTRING* );
static int64 MAKEIMPLIB( FBSTRING*, FBSTRING* );
static FBSTRING* HFINDLIB( char* );
static int64 FBCLINKERISGOLD( void );
static int64 FBCISUSINGGOLDLINKER( void );
static FBSTRING* HDARWINMINVERSION( void );
static FBSTRING* HDARWINLINKERFLAGS( void );
static int64 HLINKFILES( void );
static void HREADOBJINFO( void );
static void HCOLLECTOBJINFO( void );
static void HFATALINVALIDOPTION( FBSTRING*, int64 );
static void HCHECKWAITINGOBJFILE( void );
static void HSETIOFILE( struct $9FBCIOFILE*, FBSTRING*, int64 );
static void HADDBAS( FBSTRING* );
static void HPARSEGNUTRIPLET( FBSTRING*, int64, int64*, int64* );
static void HPARSETARGETARG( FBSTRING*, int64*, int64*, int64* );
static void HANDLEOPT( int64, FBSTRING*, int64 );
static int64 PARSEOPTION( char* );
static void PARSEARGSFROMFILE( FBSTRING*, int64 );
static void HANDLEARG( FBSTRING*, int64, int64 );
void FBCPARSEARGSFROMSTRING( char*, int64, int64 );
static int64 HTARGETNEEDSPIC( void );
static void HPARSEARGS( int64, char** );
static void HCHECKARGS( void );
static void FBCDETERMINEPREFIX( void );
static void FBCSETUPCOMPILERPATHS( void );
static void FBCPRINTTARGETINFO( void );
static void FBCDETERMINEMAINNAME( void );
static FBSTRING* HGETASMNAME( struct $9FBCIOFILE*, int64 );
static void HCOMPILEBAS( struct $9FBCIOFILE*, int64, int64, int64 );
static void HCOMPILEMODULES( void );
static int64 HPARSEXPM( FBSTRING*, FBSTRING* );
static int64 HCOMPILEXPM( void );
static int64 HCOMPILESTAGE2MODULE( struct $9FBCIOFILE* );
static void HCOMPILESTAGE2MODULES( void );
static int64 HASSEMBLEMODULE( struct $9FBCIOFILE* );
static void HASSEMBLEMODULES( void );
static int64 HASSEMBLERC( struct $9FBCIOFILE* );
static void HASSEMBLERCS( void );
static void HASSEMBLEXPM( void );
static int64 HCOMPILEFBCTINF( void );
static int64 HARCHIVEFILES( void );
static void HSETDEFAULTLIBPATHS( void );
static void FBCADDDEFLIB( char* );
static FBSTRING* HGETFBLIBNAMESUFFIX( void );
static void HADDDEFAULTLIBS( void );
static void HEXCLUDELIBSFROMLINK( void );
static void HPRINTOPTIONS( int64 );
static void _GLOBAL__I( void ) __attribute__(( constructor ));
static void _GLOBAL__D( void ) __attribute__(( destructor ));
static struct $11FBCTOOLINFO FBCTOOLTB$[16] = { { "", "", 0ll }, { "as", "AS", 3ll }, { "ar", "AR", 3ll }, { "ld", "LD", 3ll }, { "gcc", "GCC", 3ll }, { "llc", "LLC", 3ll }, { "clang", "CLANG", 3ll }, { "dlltool", "DLLTOOL", 3ll }, { "GoRC", "GORC", 3ll }, { "windres", "WINDRES", 3ll }, { "cxbe", "CXBE", 3ll }, { "dxe3gen", "DXEGEN", 3ll }, { "emcc", "EMAS", 3ll }, { "emar", "EMAR", 3ll }, { "emcc", "EMLD", 3ll }, { "emcc", "EMCC", 3ll } };
static struct $6FBCCTX FBC$;
static struct $11FBGNUOSINFO GNUOSMAP$[13] = { { (char*)"android", 3ll }, { (char*)"linux", 2ll }, { (char*)"mingw", 0ll }, { (char*)"djgpp", 4ll }, { (char*)"msdosdjgpp", 4ll }, { (char*)"cygwin", 1ll }, { (char*)"darwin", 10ll }, { (char*)"freebsd", 6ll }, { (char*)"dragonfly", 7ll }, { (char*)"solaris", 8ll }, { (char*)"netbsd", 11ll }, { (char*)"openbsd", 9ll }, { (char*)"xbox", 5ll } };
static struct $13FBGNUARCHINFO GNUARCHMAP$[20] = { { (char*)"i386", 0ll }, { (char*)"i486", 1ll }, { (char*)"i586", 2ll }, { (char*)"i686", 3ll }, { (char*)"x86", 3ll }, { (char*)"x86_64", 13ll }, { (char*)"amd64", 13ll }, { (char*)"armv5te", 14ll }, { (char*)"armv6", 15ll }, { (char*)"armv6+fp", 16ll }, { (char*)"armv7a", 17ll }, { (char*)"armv7a+fp", 18ll }, { (char*)"arm", 17ll }, { (char*)"aarch64", 19ll }, { (char*)"ppc", 20ll }, { (char*)"powerpc", 20ll }, { (char*)"ppc64  ", 21ll }, { (char*)"powerpc64", 21ll }, { (char*)"ppc64le  ", 22ll }, { (char*)"powerpc64le", 22ll } };
static struct $12FBOSARCHINFO FBOSARCHMAP$[13] = { { (char*)"win32", 0ll, 3ll }, { (char*)"win64", 0ll, 13ll }, { (char*)"dragonfly", 7ll, 13ll }, { (char*)"solaris", 8ll, 13ll }, { (char*)"dos", 4ll, 3ll }, { (char*)"xbox", 5ll, 3ll }, { (char*)"cygwin", 1ll, 19ll }, { (char*)"darwin", 10ll, 19ll }, { (char*)"freebsd", 6ll, 19ll }, { (char*)"linux", 2ll, 19ll }, { (char*)"android", 3ll, 17ll }, { (char*)"netbsd", 11ll, 19ll }, { (char*)"openbsd", 9ll, 19ll } };
static struct $18FBC_CMDLINE_OPTION CMDLINEOPTIONTB$[74] = { { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)0, -1ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, -1ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, -1ll }, { (boolean)0, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)0, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, -1ll }, { (boolean)0, (boolean)1, (boolean)0, -1ll }, { (boolean)1, (boolean)1, (boolean)0, -1ll }, { (boolean)1, (boolean)0, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)0, (boolean)1, (boolean)1, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, -1ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll }, { (boolean)0, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)0, 0ll }, { (boolean)1, (boolean)1, (boolean)1, -1ll } };

int64 FBCPUTYPEFROMGNUARCHINFO( FBSTRING* ARCH$1 )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$554:;
	{
		int64 I$2;
		I$2 = 0ll;
		label$559:;
		{
			int32 vr$2 = fb_StrCompare( (void*)ARCH$1, -1ll, *(void**)((int64)(struct $13FBGNUARCHINFO*)GNUARCHMAP$ + (I$2 << (4ll & 63ll))), 0ll );
			if( (int64)vr$2 != 0ll) goto label$561;
			{
				fb$result$1 = *(int64*)(((int64)(struct $13FBGNUARCHINFO*)GNUARCHMAP$ + (I$2 << (4ll & 63ll))) + 8ll);
				goto label$555;
			}
			label$561:;
			label$560:;
		}
		label$557:;
		I$2 = I$2 + 1ll;
		label$556:;
		if( I$2 <= 19ll) goto label$559;
		label$558:;
	}
	fb$result$1 = -1ll;
	goto label$555;
	label$555:;
	return fb$result$1;
}

void FBCPARSEARGSFROMSTRING( char* ARGS_IN$1, int64 IS_SOURCE$1, int64 IS_FILE$1 )
{
	label$1039:;
	FBSTRING ARGS$1;
	fb_StrInit( (void*)&ARGS$1, -1ll, (void*)ARGS_IN$1, 0ll, 0 );
	FBSTRING ARG$1;
	__builtin_memset( &ARG$1, 0, 24ll );
	label$1041:;
	{
		int64 LENGTH$2;
		int64 vr$3 = fb_StrLen( (void*)&ARGS$1, -1ll );
		LENGTH$2 = vr$3;
		if( LENGTH$2 != 0ll) goto label$1045;
		{
			goto label$1042;
		}
		label$1045:;
		label$1044:;
		int64 I$2;
		I$2 = 0ll;
		int64 QUOTECH$2;
		QUOTECH$2 = 0ll;
		label$1046:;
		if( I$2 >= LENGTH$2) goto label$1047;
		{
			int64 CH$3;
			CH$3 = (int64)*(uint8*)((uint8*)*(char**)&ARGS$1 + I$2);
			{
				uint64 TMP$525$4;
				TMP$525$4 = (uint64)CH$3;
				goto label$1049;
				label$1050:;
				{
					if( QUOTECH$2 != 0ll) goto label$1052;
					{
						goto label$1047;
					}
					label$1052:;
					label$1051:;
				}
				goto label$1048;
				label$1053:;
				{
					if( QUOTECH$2 != CH$3) goto label$1055;
					{
						QUOTECH$2 = 0ll;
					}
					goto label$1054;
					label$1055:;
					if( QUOTECH$2 != 0ll) goto label$1056;
					{
						QUOTECH$2 = CH$3;
					}
					label$1056:;
					label$1054:;
				}
				goto label$1048;
				label$1049:;
				static const void* tmp$527[8ll] = {
					&&label$1050,
					&&label$1048,
					&&label$1053,
					&&label$1048,
					&&label$1048,
					&&label$1048,
					&&label$1048,
					&&label$1053,
				};
				if( (TMP$525$4 - 32ull) > 7ull ) goto label$1048;
				goto *tmp$527[TMP$525$4 - 32ull];
				label$1048:;
			}
			I$2 = I$2 + 1ll;
		}
		goto label$1046;
		label$1047:;
		if( I$2 != 0ll) goto label$1058;
		{
			I$2 = 1ll;
		}
		goto label$1057;
		label$1058:;
		{
			FBSTRING* vr$8 = fb_LEFT( (FBSTRING*)&ARGS$1, I$2 );
			fb_StrAssign( (void*)&ARG$1, -1ll, (void*)vr$8, -1ll, 0 );
			FBSTRING* vr$11 = fb_TRIM( (FBSTRING*)&ARG$1 );
			fb_StrAssign( (void*)&ARG$1, -1ll, (void*)vr$11, -1ll, 0 );
			FBSTRING* vr$14 = STRUNQUOTE( &ARG$1 );
			fb_StrAssign( (void*)&ARG$1, -1ll, (void*)vr$14, -1ll, 0 );
			HANDLEARG( &ARG$1, IS_SOURCE$1, IS_FILE$1 );
		}
		label$1057:;
		FBSTRING* vr$19 = fb_RIGHT( (FBSTRING*)&ARGS$1, LENGTH$2 - I$2 );
		fb_StrAssign( (void*)&ARGS$1, -1ll, (void*)vr$19, -1ll, 0 );
	}
	label$1043:;
	goto label$1041;
	label$1042:;
	fb_StrDelete( (FBSTRING*)&ARG$1 );
	fb_StrDelete( (FBSTRING*)&ARGS$1 );
	label$1040:;
}

int32 main( int32 __FB_ARGC__$0, char** __FB_ARGV__$0 )
{
	int32 fb$result$0;
	__builtin_memset( &fb$result$0, 0, 4ll );
	fb_Init( __FB_ARGC__$0, (char**)__FB_ARGV__$0, 0 );
	fb_InitSignals(  );
	label$0:;
	FBCINIT(  );
	if( (int64)__FB_ARGC__$0 != 1ll) goto label$1569;
	{
		HPRINTOPTIONS( 0ll );
		FBCEND( 1ll );
	}
	label$1569:;
	label$1568:;
	HPARSEARGS( (int64)__FB_ARGC__$0, (char**)__FB_ARGV__$0 );
	HCHECKARGS(  );
	if( *(int64*)((uint8*)&FBC$ + 120ll) == 0ll) goto label$1571;
	{
		HPRINTVERSION( *(int64*)((uint8*)&FBC$ + 112ll) );
		FBCEND( 0ll );
	}
	label$1571:;
	label$1570:;
	if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1573;
	{
		*(int64*)((uint8*)&FBC$ + 120ll) = -1ll;
		HPRINTVERSION( 0ll );
	}
	label$1573:;
	label$1572:;
	if( *(int64*)((uint8*)&FBC$ + 128ll) == 0ll) goto label$1575;
	{
		HPRINTOPTIONS( *(int64*)((uint8*)&FBC$ + 112ll) );
		FBCEND( 1ll );
	}
	label$1575:;
	label$1574:;
	label$1576:;
	{
		FBSTRING TMP$867$1;
		FBCDETERMINEPREFIX(  );
		FBCSETUPCOMPILERPATHS(  );
		if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1580;
		{
			FBCPRINTTARGETINFO(  );
		}
		label$1580:;
		label$1579:;
		__builtin_memset( &TMP$867$1, 0, 24ll );
		fb_StrAssign( (void*)&TMP$867$1, -1ll, (void*)((uint8*)&FBC$ + 3298ll), 261ll, 0 );
		FBADDINCLUDEPATH( &TMP$867$1 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 3298ll), 261ll, (void*)&TMP$867$1, -1ll, 0 );
		fb_StrDelete( (FBSTRING*)&TMP$867$1 );
		int64 HAVE_INPUT_FILES$1;
		void* vr$11 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
		void* vr$14 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
		void* vr$18 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 528ll) );
		void* vr$22 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 464ll) );
		HAVE_INPUT_FILES$1 = (((int64)-(vr$11 != (void*)0ull) | (int64)-(vr$14 != (void*)0ull)) | (int64)-(vr$18 != (void*)0ull)) | (int64)-(vr$22 != (void*)0ull);
		if( *(int64*)((uint8*)&FBC$ + 136ll) < 0ll) goto label$1582;
		{
			{
				int64 TMP$868$3;
				TMP$868$3 = *(int64*)((uint8*)&FBC$ + 136ll);
				if( TMP$868$3 != 0ll) goto label$1584;
				label$1585:;
				{
					FBSTRING* vr$25 = FBGETHOSTID(  );
					fb_PrintString( 0, (FBSTRING*)vr$25, 1 );
				}
				goto label$1583;
				label$1584:;
				if( TMP$868$3 != 1ll) goto label$1586;
				label$1587:;
				{
					FBSTRING* vr$26 = FBGETTARGETID(  );
					fb_PrintString( 0, (FBSTRING*)vr$26, 1 );
				}
				goto label$1583;
				label$1586:;
				if( TMP$868$3 != 2ll) goto label$1588;
				label$1589:;
				{
					if( HAVE_INPUT_FILES$1 == 0ll) goto label$1591;
					{
						FBCDETERMINEMAINNAME(  );
					}
					label$1591:;
					label$1590:;
					HSETOUTNAME(  );
					FBSTRING* vr$28 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 968ll) );
					fb_PrintString( 0, (FBSTRING*)vr$28, 1 );
				}
				goto label$1583;
				label$1588:;
				if( TMP$868$3 != 3ll) goto label$1592;
				label$1593:;
				{
					FBSTRING* vr$30 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 3559ll) );
					fb_PrintString( 0, (FBSTRING*)vr$30, 1 );
				}
				goto label$1583;
				label$1592:;
				if( TMP$868$3 != 4ll) goto label$1594;
				label$1595:;
				{
					FBSTRING* vr$31 = fb_StrAllocTempDescZEx( (char*)"", 0ll );
					fb_PrintString( 0, (FBSTRING*)vr$31, 1 );
				}
				goto label$1583;
				label$1594:;
				if( TMP$868$3 != 5ll) goto label$1596;
				label$1597:;
				{
					FBSTRING* vr$32 = fb_StrAllocTempDescZEx( (char*)"", 0ll );
					fb_PrintString( 0, (FBSTRING*)vr$32, 1 );
				}
				label$1596:;
				label$1583:;
			}
			FBCEND( 0ll );
		}
		label$1582:;
		label$1581:;
		FBCDETERMINEMAINNAME(  );
		if( HAVE_INPUT_FILES$1 != 0ll) goto label$1599;
		{
			HPRINTOPTIONS( *(int64*)((uint8*)&FBC$ + 112ll) );
			FBCEND( 1ll );
		}
		label$1599:;
		label$1598:;
		HCOMPILEMODULES(  );
		int64 vr$33 = FBSHOULDRESTART(  );
		if( vr$33 != 0ll) goto label$1601;
		{
			goto label$1577;
		}
		label$1601:;
		label$1600:;
		FBRESTARTENDREQUEST( 8ll );
		ERRPREINIT(  );
		HCHECKARGS(  );
		if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1603;
		{
			FBSTRING* vr$34 = fb_StrAllocTempDescZEx( (char*)"Restarting fbc ...", 18ll );
			fb_PrintString( 0, (FBSTRING*)vr$34, 1 );
		}
		label$1603:;
		label$1602:;
	}
	label$1578:;
	goto label$1576;
	label$1577:;
	int64 vr$35 = HCOMPILEXPM(  );
	if( vr$35 != 0ll) goto label$1605;
	{
		FBCEND( 1ll );
	}
	label$1605:;
	label$1604:;
	if( *(int64*)((uint8*)&FBC$ + 72ll) == 0ll) goto label$1607;
	{
		FBCEND( 0ll );
	}
	label$1607:;
	label$1606:;
	int64 vr$36 = FBGETOPTION( 2ll );
	int64 vr$38 = FBGETOPTION( 2ll );
	if( ((int64)-(vr$36 != 0ll) & (int64)-(vr$38 != 4ll)) == 0ll) goto label$1609;
	{
		HCOMPILESTAGE2MODULES(  );
	}
	label$1609:;
	label$1608:;
	if( *(int64*)((uint8*)&FBC$ + 88ll) == 0ll) goto label$1611;
	{
		FBCEND( 0ll );
	}
	label$1611:;
	label$1610:;
	HASSEMBLEMODULES(  );
	HASSEMBLERCS(  );
	HASSEMBLEXPM(  );
	int64 vr$41 = FBGETOPTION( 0ll );
	if( vr$41 != 3ll) goto label$1613;
	{
		FBCEND( 0ll );
	}
	label$1613:;
	label$1612:;
	HSETDEFAULTLIBPATHS(  );
	int64 vr$42 = FBGETOPTION( 40ll );
	int64 vr$43 = FBISCROSSCOMP(  );
	if( (vr$42 & ~vr$43) == 0ll) goto label$1615;
	{
		HCOLLECTOBJINFO(  );
	}
	label$1615:;
	label$1614:;
	int64 vr$46 = FBGETOPTION( 0ll );
	if( vr$46 != 1ll) goto label$1617;
	{
		int64 vr$47 = HARCHIVEFILES(  );
		if( vr$47 != 0ll) goto label$1619;
		{
			FBCEND( 1ll );
		}
		label$1619:;
		label$1618:;
		FBCEND( 0ll );
	}
	label$1617:;
	label$1616:;
	if( *(int64*)((uint8*)&FBC$ + 2744ll) != 0ll) goto label$1621;
	{
		HADDDEFAULTLIBS(  );
	}
	label$1621:;
	label$1620:;
	HEXCLUDELIBSFROMLINK(  );
	int64 vr$48 = HLINKFILES(  );
	if( vr$48 != 0ll) goto label$1623;
	{
		FBCEND( 1ll );
	}
	label$1623:;
	label$1622:;
	FBCEND( 0ll );
	label$1:;
	fb_End( 0 );
	return fb$result$0;
}

static void _ZN11TSTRSETITEMaSERKS_( struct $11TSTRSETITEM* THIS$1, struct $11TSTRSETITEM* __FB_RHS__$1 )
{
	label$4:;
	fb_StrAssign( (void*)THIS$1, -1ll, (void*)__FB_RHS__$1, -1ll, 0 );
	*(int64*)((uint8*)THIS$1 + 24ll) = *(int64*)((uint8*)__FB_RHS__$1 + 24ll);
	*(struct $8HASHITEM**)((uint8*)THIS$1 + 32ll) = *(struct $8HASHITEM**)((uint8*)__FB_RHS__$1 + 32ll);
	label$5:;
}

static void _ZN10FBC_EXTOPTC1Ev( struct $10FBC_EXTOPT* THIS$1 )
{
	__builtin_memset( (FBSTRING*)THIS$1, 0, 24ll );
	__builtin_memset( (FBSTRING*)((uint8*)THIS$1 + 24ll), 0, 24ll );
	__builtin_memset( (FBSTRING*)((uint8*)THIS$1 + 48ll), 0, 24ll );
	label$10:;
	label$11:;
}

static void _ZN10FBC_EXTOPTaSERKS_( struct $10FBC_EXTOPT* THIS$1, struct $10FBC_EXTOPT* __FB_RHS__$1 )
{
	label$12:;
	fb_StrAssign( (void*)THIS$1, -1ll, (void*)__FB_RHS__$1, -1ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 24ll), -1ll, (void*)((uint8*)__FB_RHS__$1 + 24ll), -1ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 48ll), -1ll, (void*)((uint8*)__FB_RHS__$1 + 48ll), -1ll, 0 );
	label$13:;
}

static void _ZN10FBC_EXTOPTD1Ev( struct $10FBC_EXTOPT* THIS$1 )
{
	label$16:;
	label$17:;
	fb_StrDelete( (FBSTRING*)((uint8*)THIS$1 + 48ll) );
	fb_StrDelete( (FBSTRING*)((uint8*)THIS$1 + 24ll) );
	fb_StrDelete( (FBSTRING*)THIS$1 );
}

static void _ZN9FBCIOFILEC1Ev( struct $9FBCIOFILE* THIS$1 )
{
	__builtin_memset( (FBSTRING*)THIS$1, 0, 24ll );
	__builtin_memset( (FBSTRING**)((uint8*)THIS$1 + 24ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 32ll), 0, 8ll );
	label$18:;
	label$19:;
}

static void _ZN9FBCIOFILEaSERKS_( struct $9FBCIOFILE* THIS$1, struct $9FBCIOFILE* __FB_RHS__$1 )
{
	label$20:;
	fb_StrAssign( (void*)THIS$1, -1ll, (void*)__FB_RHS__$1, -1ll, 0 );
	*(FBSTRING**)((uint8*)THIS$1 + 24ll) = *(FBSTRING**)((uint8*)__FB_RHS__$1 + 24ll);
	*(int64*)((uint8*)THIS$1 + 32ll) = *(int64*)((uint8*)__FB_RHS__$1 + 32ll);
	label$21:;
}

static void _ZN9FBCIOFILED1Ev( struct $9FBCIOFILE* THIS$1 )
{
	label$24:;
	label$25:;
	fb_StrDelete( (FBSTRING*)THIS$1 );
}

static void _ZN6FBCCTXC1Ev( struct $6FBCCTX* THIS$1 )
{
	__builtin_memset( (int64*)THIS$1, 0, 8ll );
	__builtin_memset( (struct $9FBCIOFILE**)((uint8*)THIS$1 + 8ll), 0, 8ll );
	__builtin_memset( (FBSTRING*)((uint8*)THIS$1 + 16ll), 0, 24ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 40ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 48ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 56ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 64ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 72ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 80ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 88ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 96ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 104ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 112ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 120ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 128ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 136ll), 0, 8ll );
	__builtin_memset( (struct $5TLIST*)((uint8*)THIS$1 + 144ll), 0, 64ll );
	__builtin_memset( (struct $5TLIST*)((uint8*)THIS$1 + 208ll), 0, 64ll );
	_ZN9FBCIOFILEC1Ev( (struct $9FBCIOFILE*)((uint8*)THIS$1 + 272ll) );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 312ll), 0, 88ll );
	__builtin_memset( (struct $5TLIST*)((uint8*)THIS$1 + 400ll), 0, 64ll );
	__builtin_memset( (struct $5TLIST*)((uint8*)THIS$1 + 464ll), 0, 64ll );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 528ll), 0, 88ll );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 616ll), 0, 88ll );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 704ll), 0, 88ll );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 792ll), 0, 88ll );
	__builtin_memset( (struct $7TSTRSET*)((uint8*)THIS$1 + 880ll), 0, 88ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 968ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 1229ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 1490ll), 0, 129ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 1624ll), 0, 8ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 1632ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 1893ll), 0, 129ll );
	_ZN10FBC_EXTOPTC1Ev( (struct $10FBC_EXTOPT*)((uint8*)THIS$1 + 2024ll) );
	__builtin_memset( (char*)((uint8*)THIS$1 + 2096ll), 0, 129ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 2225ll), 0, 129ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 2354ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 2615ll), 0, 129ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 2744ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 2752ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 2760ll), 0, 8ll );
	__builtin_memset( (int64*)((uint8*)THIS$1 + 2768ll), 0, 8ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 2776ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 3037ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 3298ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 3559ll), 0, 261ll );
	__builtin_memset( (char*)((uint8*)THIS$1 + 3820ll), 0, 261ll );
	__builtin_memset( (struct $10FBC_OBJINF*)((uint8*)THIS$1 + 4088ll), 0, 16ll );
	label$26:;
	label$27:;
}

static void _ZN6FBCCTXaSERKS_( struct $6FBCCTX* THIS$1, struct $6FBCCTX* __FB_RHS__$1 )
{
	label$28:;
	*(int64*)THIS$1 = *(int64*)__FB_RHS__$1;
	*(struct $9FBCIOFILE**)((uint8*)THIS$1 + 8ll) = *(struct $9FBCIOFILE**)((uint8*)__FB_RHS__$1 + 8ll);
	fb_StrAssign( (void*)((uint8*)THIS$1 + 16ll), -1ll, (void*)((uint8*)__FB_RHS__$1 + 16ll), -1ll, 0 );
	*(int64*)((uint8*)THIS$1 + 40ll) = *(int64*)((uint8*)__FB_RHS__$1 + 40ll);
	*(int64*)((uint8*)THIS$1 + 48ll) = *(int64*)((uint8*)__FB_RHS__$1 + 48ll);
	*(int64*)((uint8*)THIS$1 + 56ll) = *(int64*)((uint8*)__FB_RHS__$1 + 56ll);
	*(int64*)((uint8*)THIS$1 + 64ll) = *(int64*)((uint8*)__FB_RHS__$1 + 64ll);
	*(int64*)((uint8*)THIS$1 + 72ll) = *(int64*)((uint8*)__FB_RHS__$1 + 72ll);
	*(int64*)((uint8*)THIS$1 + 80ll) = *(int64*)((uint8*)__FB_RHS__$1 + 80ll);
	*(int64*)((uint8*)THIS$1 + 88ll) = *(int64*)((uint8*)__FB_RHS__$1 + 88ll);
	*(int64*)((uint8*)THIS$1 + 96ll) = *(int64*)((uint8*)__FB_RHS__$1 + 96ll);
	*(int64*)((uint8*)THIS$1 + 104ll) = *(int64*)((uint8*)__FB_RHS__$1 + 104ll);
	*(int64*)((uint8*)THIS$1 + 112ll) = *(int64*)((uint8*)__FB_RHS__$1 + 112ll);
	*(int64*)((uint8*)THIS$1 + 120ll) = *(int64*)((uint8*)__FB_RHS__$1 + 120ll);
	*(int64*)((uint8*)THIS$1 + 128ll) = *(int64*)((uint8*)__FB_RHS__$1 + 128ll);
	*(int64*)((uint8*)THIS$1 + 136ll) = *(int64*)((uint8*)__FB_RHS__$1 + 136ll);
	__builtin_memcpy( (struct $5TLIST*)((uint8*)THIS$1 + 144ll), (struct $5TLIST*)((uint8*)__FB_RHS__$1 + 144ll), 64 );
	__builtin_memcpy( (struct $5TLIST*)((uint8*)THIS$1 + 208ll), (struct $5TLIST*)((uint8*)__FB_RHS__$1 + 208ll), 64 );
	_ZN9FBCIOFILEaSERKS_( (struct $9FBCIOFILE*)((uint8*)THIS$1 + 272ll), (struct $9FBCIOFILE*)((uint8*)__FB_RHS__$1 + 272ll) );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 312ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 312ll), 88 );
	__builtin_memcpy( (struct $5TLIST*)((uint8*)THIS$1 + 400ll), (struct $5TLIST*)((uint8*)__FB_RHS__$1 + 400ll), 64 );
	__builtin_memcpy( (struct $5TLIST*)((uint8*)THIS$1 + 464ll), (struct $5TLIST*)((uint8*)__FB_RHS__$1 + 464ll), 64 );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 528ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 528ll), 88 );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 616ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 616ll), 88 );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 704ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 704ll), 88 );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 792ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 792ll), 88 );
	__builtin_memcpy( (struct $7TSTRSET*)((uint8*)THIS$1 + 880ll), (struct $7TSTRSET*)((uint8*)__FB_RHS__$1 + 880ll), 88 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 968ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 968ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 1229ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 1229ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 1490ll), 129ll, (void*)((uint8*)__FB_RHS__$1 + 1490ll), 129ll, 0 );
	*(int64*)((uint8*)THIS$1 + 1624ll) = *(int64*)((uint8*)__FB_RHS__$1 + 1624ll);
	fb_StrAssign( (void*)((uint8*)THIS$1 + 1632ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 1632ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 1893ll), 129ll, (void*)((uint8*)__FB_RHS__$1 + 1893ll), 129ll, 0 );
	_ZN10FBC_EXTOPTaSERKS_( (struct $10FBC_EXTOPT*)((uint8*)THIS$1 + 2024ll), (struct $10FBC_EXTOPT*)((uint8*)__FB_RHS__$1 + 2024ll) );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 2096ll), 129ll, (void*)((uint8*)__FB_RHS__$1 + 2096ll), 129ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 2225ll), 129ll, (void*)((uint8*)__FB_RHS__$1 + 2225ll), 129ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 2354ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 2354ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 2615ll), 129ll, (void*)((uint8*)__FB_RHS__$1 + 2615ll), 129ll, 0 );
	*(int64*)((uint8*)THIS$1 + 2744ll) = *(int64*)((uint8*)__FB_RHS__$1 + 2744ll);
	*(int64*)((uint8*)THIS$1 + 2752ll) = *(int64*)((uint8*)__FB_RHS__$1 + 2752ll);
	*(int64*)((uint8*)THIS$1 + 2760ll) = *(int64*)((uint8*)__FB_RHS__$1 + 2760ll);
	*(int64*)((uint8*)THIS$1 + 2768ll) = *(int64*)((uint8*)__FB_RHS__$1 + 2768ll);
	fb_StrAssign( (void*)((uint8*)THIS$1 + 2776ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 2776ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 3037ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 3037ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 3298ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 3298ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 3559ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 3559ll), 261ll, 0 );
	fb_StrAssign( (void*)((uint8*)THIS$1 + 3820ll), 261ll, (void*)((uint8*)__FB_RHS__$1 + 3820ll), 261ll, 0 );
	__builtin_memcpy( (struct $10FBC_OBJINF*)((uint8*)THIS$1 + 4088ll), (struct $10FBC_OBJINF*)((uint8*)__FB_RHS__$1 + 4088ll), 16 );
	label$29:;
}

static void _ZN6FBCCTXD1Ev( struct $6FBCCTX* THIS$1 )
{
	label$32:;
	label$33:;
	_ZN10FBC_EXTOPTD1Ev( (struct $10FBC_EXTOPT*)((uint8*)THIS$1 + 2024ll) );
	_ZN9FBCIOFILED1Ev( (struct $9FBCIOFILE*)((uint8*)THIS$1 + 272ll) );
	fb_StrDelete( (FBSTRING*)((uint8*)THIS$1 + 16ll) );
}

static void FBCINIT( void )
{
	label$34:;
	*(int64*)((uint8*)&FBC$ + 40ll) = -1ll;
	*(int64*)((uint8*)&FBC$ + 48ll) = -1ll;
	*(int64*)((uint8*)&FBC$ + 64ll) = -1ll;
	LISTINIT( (struct $5TLIST*)((uint8*)&FBC$ + 144ll), 64ll, 40ll, 4294967295ll );
	LISTINIT( (struct $5TLIST*)((uint8*)&FBC$ + 208ll), 16ll, 40ll, 4294967295ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 312ll), 16ll );
	STRLISTINIT( (struct $5TLIST*)((uint8*)&FBC$ + 400ll), 64ll );
	STRLISTINIT( (struct $5TLIST*)((uint8*)&FBC$ + 464ll), 16ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 528ll), 16ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 616ll), 16ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 704ll), 16ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), 32ll );
	STRSETINIT( (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll), 32ll );
	FBGLOBALINIT(  );
	int64 vr$10 = FBGETOPTION( 10ll );
	*($7FB_LANG*)((uint8*)&FBC$ + 4088ll) = vr$10;
	*(int64*)((uint8*)&FBC$ + 136ll) = -1ll;
	label$35:;
}

static void HSETOUTNAME( void )
{
	label$36:;
	int64 vr$1 = fb_StrLen( (void*)((uint8*)&FBC$ + 968ll), 261ll );
	if( vr$1 <= 0ll) goto label$39;
	{
		goto label$37;
	}
	label$39:;
	label$38:;
	int64 vr$2 = FBGETOPTION( 0ll );
	if( vr$2 != 1ll) goto label$41;
	{
		FBSTRING TMP$55$2;
		FBSTRING TMP$56$2;
		FBSTRING TMP$57$2;
		FBSTRING* vr$4 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 1229ll) );
		FBSTRING* vr$6 = HSTRIPFILENAME( (char*)((uint8*)&FBC$ + 1229ll) );
		__builtin_memset( &TMP$55$2, 0, 24ll );
		FBSTRING* vr$9 = fb_StrConcat( &TMP$55$2, (void*)vr$6, -1ll, (void*)"lib", 4ll );
		__builtin_memset( &TMP$56$2, 0, 24ll );
		FBSTRING* vr$12 = fb_StrConcat( &TMP$56$2, (void*)vr$9, -1ll, (void*)vr$4, -1ll );
		__builtin_memset( &TMP$57$2, 0, 24ll );
		FBSTRING* vr$15 = fb_StrConcat( &TMP$57$2, (void*)vr$12, -1ll, (void*)".a", 3ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$15, -1ll, 0 );
		goto label$37;
	}
	label$41:;
	label$40:;
	fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)((uint8*)&FBC$ + 1229ll), 261ll, 0 );
	{
		int64 TMP$58$2;
		int64 vr$19 = FBGETOPTION( 0ll );
		TMP$58$2 = vr$19;
		if( TMP$58$2 != 0ll) goto label$43;
		label$44:;
		{
			{
				int64 TMP$59$4;
				int64 vr$20 = FBGETOPTION( 3ll );
				TMP$59$4 = vr$20;
				if( TMP$59$4 == 4ll) goto label$47;
				label$48:;
				if( TMP$59$4 == 1ll) goto label$47;
				label$49:;
				if( TMP$59$4 == 0ll) goto label$47;
				label$50:;
				if( TMP$59$4 != 5ll) goto label$46;
				label$47:;
				{
					FBSTRING TMP$61$5;
					__builtin_memset( &TMP$61$5, 0, 24ll );
					FBSTRING* vr$24 = fb_StrConcat( &TMP$61$5, (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)".exe", 5ll );
					fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$24, -1ll, 0 );
				}
				goto label$45;
				label$46:;
				if( TMP$59$4 != 12ll) goto label$51;
				label$52:;
				{
					FBSTRING TMP$63$5;
					__builtin_memset( &TMP$63$5, 0, 24ll );
					FBSTRING* vr$29 = fb_StrConcat( &TMP$63$5, (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)".html", 6ll );
					fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$29, -1ll, 0 );
				}
				label$51:;
				label$45:;
			}
		}
		goto label$42;
		label$43:;
		if( TMP$58$2 != 2ll) goto label$53;
		label$54:;
		{
			{
				int64 TMP$64$4;
				int64 vr$31 = FBGETOPTION( 3ll );
				TMP$64$4 = vr$31;
				if( TMP$64$4 == 1ll) goto label$57;
				label$58:;
				if( TMP$64$4 != 0ll) goto label$56;
				label$57:;
				{
					FBSTRING TMP$66$5;
					__builtin_memset( &TMP$66$5, 0, 24ll );
					FBSTRING* vr$35 = fb_StrConcat( &TMP$66$5, (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)".dll", 5ll );
					fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$35, -1ll, 0 );
				}
				goto label$55;
				label$56:;
				if( TMP$64$4 == 2ll) goto label$60;
				label$61:;
				if( TMP$64$4 == 10ll) goto label$60;
				label$62:;
				if( TMP$64$4 == 6ll) goto label$60;
				label$63:;
				if( TMP$64$4 == 9ll) goto label$60;
				label$64:;
				if( TMP$64$4 == 11ll) goto label$60;
				label$65:;
				if( TMP$64$4 == 7ll) goto label$60;
				label$66:;
				if( TMP$64$4 == 8ll) goto label$60;
				label$67:;
				if( TMP$64$4 != 3ll) goto label$59;
				label$60:;
				{
					FBSTRING TMP$68$5;
					FBSTRING TMP$69$5;
					FBSTRING TMP$70$5;
					FBSTRING* vr$38 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 968ll) );
					FBSTRING* vr$40 = HSTRIPFILENAME( (char*)((uint8*)&FBC$ + 968ll) );
					__builtin_memset( &TMP$68$5, 0, 24ll );
					FBSTRING* vr$43 = fb_StrConcat( &TMP$68$5, (void*)vr$40, -1ll, (void*)"lib", 4ll );
					__builtin_memset( &TMP$69$5, 0, 24ll );
					FBSTRING* vr$46 = fb_StrConcat( &TMP$69$5, (void*)vr$43, -1ll, (void*)vr$38, -1ll );
					__builtin_memset( &TMP$70$5, 0, 24ll );
					FBSTRING* vr$49 = fb_StrConcat( &TMP$70$5, (void*)vr$46, -1ll, (void*)".so", 4ll );
					fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$49, -1ll, 0 );
				}
				goto label$55;
				label$59:;
				if( TMP$64$4 != 4ll) goto label$68;
				label$69:;
				{
					FBSTRING TMP$72$5;
					__builtin_memset( &TMP$72$5, 0, 24ll );
					FBSTRING* vr$54 = fb_StrConcat( &TMP$72$5, (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)".dxe", 5ll );
					fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)vr$54, -1ll, 0 );
				}
				label$68:;
				label$55:;
			}
		}
		label$53:;
		label$42:;
	}
	label$37:;
}

static void FBCEND( int64 ERRNUM$1 )
{
	label$70:;
	struct $11TSTRSETITEM* FILE$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 312ll) );
	FILE$1 = (struct $11TSTRSETITEM*)vr$1;
	label$72:;
	if( FILE$1 == (struct $11TSTRSETITEM*)0ull) goto label$73;
	{
		int32 vr$4 = fb_FileKill( (FBSTRING*)FILE$1 );
		if( (int64)vr$4 == 0ll) goto label$75;
		{
		}
		label$75:;
		label$74:;
		void* vr$6 = LISTGETNEXT( (void*)FILE$1 );
		FILE$1 = (struct $11TSTRSETITEM*)vr$6;
	}
	goto label$72;
	label$73:;
	fb_End( (int32)ERRNUM$1 );
	label$71:;
}

static void FBCADDTEMP( FBSTRING* FILE$1 )
{
	label$76:;
	STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 312ll), FILE$1, 0ll );
	label$77:;
}

static void FBCREMOVETEMP( FBSTRING* FILE$1 )
{
	label$78:;
	STRSETDEL( (struct $7TSTRSET*)((uint8*)&FBC$ + 312ll), (FBSTRING*)FILE$1 );
	label$79:;
}

static FBSTRING* FBCADDOBJ( FBSTRING* FILE$1 )
{
	FBSTRING* fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$80:;
	FBSTRING* S$1;
	void* vr$2 = LISTNEWNODE( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
	S$1 = (FBSTRING*)vr$2;
	fb_StrAssign( (void*)S$1, -1ll, (void*)FILE$1, -1ll, 0 );
	fb$result$1 = S$1;
	label$81:;
	return fb$result$1;
}

static FBSTRING* HGET1STOUTPUTLINEFROMCOMMAND( FBSTRING* CMD$1 )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$82:;
	int32 F$1;
	int32 vr$1 = fb_FileFree(  );
	F$1 = vr$1;
	int32 vr$2 = fb_FileOpenPipe( (FBSTRING*)CMD$1, 2u, 0u, 0u, F$1, 0, (char*)0ull );
	if( (int64)vr$2 == 0ll) goto label$85;
	{
		goto label$83;
	}
	label$85:;
	label$84:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	fb_FileInput( F$1 );
	fb_InputString( (void*)&LN$1, -1ll, 0 );
	int32 vr$6 = fb_FileClose( F$1 );
	if( (int64)vr$6 == 0ll) goto label$86;
	void* vr$8 = fb_ErrorThrowAt( 310, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$8;
	label$86:;
	fb_StrInit( (void*)&fb$result$1, -1ll, (void*)&LN$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&LN$1 );
	goto label$83;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$83:;
	FBSTRING* vr$14 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$14;
}

static FBSTRING* FBCQUERYCC( FBSTRING* OPTIONS$1 )
{
	FBSTRING TMP$78$1;
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$87:;
	FBSTRING PATH$1;
	__builtin_memset( &PATH$1, 0, 24ll );
	{
		int64 TMP$74$2;
		int64 vr$2 = FBGETOPTION( 2ll );
		TMP$74$2 = vr$2;
		if( TMP$74$2 != 2ll) goto label$90;
		label$91:;
		{
			FBCFINDBIN( 6ll, &PATH$1 );
		}
		goto label$89;
		label$90:;
		{
			FBCFINDBIN( 4ll, &PATH$1 );
		}
		label$92:;
		label$89:;
	}
	{
		int64 TMP$75$2;
		int64 vr$5 = FBGETCPUFAMILY(  );
		TMP$75$2 = vr$5;
		if( TMP$75$2 != 0ll) goto label$94;
		label$95:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m32", 6ll, 0 );
		}
		goto label$93;
		label$94:;
		if( TMP$75$2 != 1ll) goto label$96;
		label$97:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m64", 6ll, 0 );
		}
		goto label$93;
		label$96:;
		if( TMP$75$2 != 4ll) goto label$98;
		label$99:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m32", 6ll, 0 );
		}
		goto label$93;
		label$98:;
		if( TMP$75$2 == 5ll) goto label$101;
		label$102:;
		if( TMP$75$2 != 6ll) goto label$100;
		label$101:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m64", 6ll, 0 );
		}
		label$100:;
		label$93:;
	}
	__builtin_memset( &TMP$78$1, 0, 24ll );
	FBSTRING* vr$13 = fb_StrConcat( &TMP$78$1, (void*)&PATH$1, -1ll, (void*)OPTIONS$1, -1ll );
	fb_StrAssign( (void*)&PATH$1, -1ll, (void*)vr$13, -1ll, 0 );
	int64 FF$1;
	int32 vr$15 = fb_FileFree(  );
	FF$1 = (int64)vr$15;
	int32 vr$19 = fb_FileOpenPipe( (FBSTRING*)&PATH$1, 2u, 0u, 0u, (int32)FF$1, 0, (char*)0ull );
	if( (int64)vr$19 == 0ll) goto label$104;
	{
		fb_StrDelete( (FBSTRING*)&PATH$1 );
		goto label$88;
	}
	label$104:;
	label$103:;
	FBSTRING RET$1;
	__builtin_memset( &RET$1, 0, 24ll );
	fb_FileInput( (int32)FF$1 );
	fb_InputString( (void*)&RET$1, -1ll, 0 );
	int32 vr$26 = fb_FileClose( (int32)FF$1 );
	if( (int64)vr$26 == 0ll) goto label$105;
	void* vr$28 = fb_ErrorThrowAt( 349, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$28;
	label$105:;
	fb_StrInit( (void*)&fb$result$1, -1ll, (void*)&RET$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&RET$1 );
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	goto label$88;
	fb_StrDelete( (FBSTRING*)&RET$1 );
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	label$88:;
	FBSTRING* vr$36 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$36;
}

static FBSTRING* FBCBUILDPATHTOLIBFILE( char* FILE$1 )
{
	FBSTRING TMP$79$1;
	FBSTRING TMP$80$1;
	FBSTRING TMP$85$1;
	FBSTRING TMP$86$1;
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$106:;
	FBSTRING FOUND$1;
	__builtin_memset( &FOUND$1, 0, 24ll );
	__builtin_memset( &TMP$79$1, 0, 24ll );
	FBSTRING* vr$5 = fb_StrConcat( &TMP$79$1, (void*)((uint8*)&FBC$ + 3559ll), 261ll, (void*)"/", 2ll );
	__builtin_memset( &TMP$80$1, 0, 24ll );
	FBSTRING* vr$8 = fb_StrConcat( &TMP$80$1, (void*)vr$5, -1ll, (void*)FILE$1, 0ll );
	fb_StrAssign( (void*)&FOUND$1, -1ll, (void*)vr$8, -1ll, 0 );
	int64 vr$10 = HFILEEXISTS( (char*)*(char**)&FOUND$1 );
	if( vr$10 == 0ll) goto label$109;
	{
		fb_StrInit( (void*)&fb$result$1, -1ll, (void*)&FOUND$1, -1ll, 0 );
		fb_StrDelete( (FBSTRING*)&FOUND$1 );
		goto label$107;
	}
	label$109:;
	label$108:;
	FBSTRING PATH$1;
	__builtin_memset( &PATH$1, 0, 24ll );
	{
		int64 TMP$81$2;
		int64 vr$15 = FBGETOPTION( 2ll );
		TMP$81$2 = vr$15;
		if( TMP$81$2 != 2ll) goto label$111;
		label$112:;
		{
			FBCFINDBIN( 6ll, &PATH$1 );
		}
		goto label$110;
		label$111:;
		{
			FBCFINDBIN( 4ll, &PATH$1 );
		}
		label$113:;
		label$110:;
	}
	{
		int64 TMP$82$2;
		int64 vr$18 = FBGETCPUFAMILY(  );
		TMP$82$2 = vr$18;
		if( TMP$82$2 != 0ll) goto label$115;
		label$116:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m32", 6ll, 0 );
		}
		goto label$114;
		label$115:;
		if( TMP$82$2 != 1ll) goto label$117;
		label$118:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m64", 6ll, 0 );
		}
		goto label$114;
		label$117:;
		if( TMP$82$2 != 4ll) goto label$119;
		label$120:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m32", 6ll, 0 );
		}
		goto label$114;
		label$119:;
		if( TMP$82$2 == 5ll) goto label$122;
		label$123:;
		if( TMP$82$2 != 6ll) goto label$121;
		label$122:;
		{
			fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" -m64", 6ll, 0 );
		}
		label$121:;
		label$114:;
	}
	int64 vr$24 = fb_StrLen( (void*)((uint8*)&FBC$ + 2354ll), 261ll );
	if( vr$24 == 0ll) goto label$125;
	{
		fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" --sysroot=", 12ll, 0 );
		fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)((uint8*)&FBC$ + 2354ll), 261ll, 0 );
	}
	label$125:;
	label$124:;
	__builtin_memset( &TMP$85$1, 0, 24ll );
	FBSTRING* vr$30 = fb_StrConcat( &TMP$85$1, (void*)" -print-file-name=", 19ll, (void*)FILE$1, 0ll );
	__builtin_memset( &TMP$86$1, 0, 24ll );
	FBSTRING* vr$34 = fb_StrConcat( &TMP$86$1, (void*)&PATH$1, -1ll, (void*)vr$30, -1ll );
	fb_StrAssign( (void*)&PATH$1, -1ll, (void*)vr$34, -1ll, 0 );
	FBSTRING* vr$37 = HGET1STOUTPUTLINEFROMCOMMAND( &PATH$1 );
	fb_StrAssign( (void*)&FOUND$1, -1ll, (void*)vr$37, -1ll, 0 );
	int64 vr$40 = fb_StrLen( (void*)&FOUND$1, -1ll );
	if( vr$40 != 0ll) goto label$127;
	{
		fb_StrDelete( (FBSTRING*)&PATH$1 );
		fb_StrDelete( (FBSTRING*)&FOUND$1 );
		goto label$107;
	}
	label$127:;
	label$126:;
	FBSTRING* vr$43 = HSTRIPPATH( (char*)*(char**)&FOUND$1 );
	int32 vr$45 = fb_StrCompare( (void*)&FOUND$1, -1ll, (void*)vr$43, -1ll );
	if( (int64)vr$45 != 0ll) goto label$129;
	{
		fb_StrDelete( (FBSTRING*)&PATH$1 );
		fb_StrDelete( (FBSTRING*)&FOUND$1 );
		goto label$107;
	}
	label$129:;
	label$128:;
	fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)&FOUND$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	fb_StrDelete( (FBSTRING*)&FOUND$1 );
	label$107:;
	FBSTRING* vr$54 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$54;
}

static FBSTRING* FBCFINDSYSROOT( void )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$130:;
	FBSTRING PATH$1;
	__builtin_memset( &PATH$1, 0, 24ll );
	{
		int64 TMP$87$2;
		int64 vr$2 = FBGETOPTION( 2ll );
		TMP$87$2 = vr$2;
		if( TMP$87$2 != 2ll) goto label$133;
		label$134:;
		{
			FBCFINDBIN( 6ll, &PATH$1 );
		}
		goto label$132;
		label$133:;
		{
			FBCFINDBIN( 4ll, &PATH$1 );
		}
		label$135:;
		label$132:;
	}
	fb_StrConcatAssign( (void*)&PATH$1, -1ll, (void*)" --print-sysroot", 17ll, 0 );
	FBSTRING* vr$7 = HGET1STOUTPUTLINEFROMCOMMAND( &PATH$1 );
	fb_StrInit( (void*)&fb$result$1, -1ll, (void*)vr$7, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	goto label$131;
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	label$131:;
	FBSTRING* vr$12 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$12;
}

static FBSTRING* FBCFINDLIBFILE( char* FILE$1 )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$136:;
	FBSTRING FOUND$1;
	__builtin_memset( &FOUND$1, 0, 24ll );
	FBSTRING* vr$2 = FBCBUILDPATHTOLIBFILE( FILE$1 );
	fb_StrAssign( (void*)&FOUND$1, -1ll, (void*)vr$2, -1ll, 0 );
	int64 vr$5 = fb_StrLen( (void*)&FOUND$1, -1ll );
	if( vr$5 <= 0ll) goto label$139;
	{
		int64 vr$6 = HFILEEXISTS( (char*)*(char**)&FOUND$1 );
		if( vr$6 != 0ll) goto label$141;
		{
			fb_StrAssign( (void*)&FOUND$1, -1ll, (void*)"", 1ll, 0 );
		}
		label$141:;
		label$140:;
	}
	label$139:;
	label$138:;
	fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)&FOUND$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&FOUND$1 );
	label$137:;
	FBSTRING* vr$12 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$12;
}

static void FBCADDDEFLIBPATH( FBSTRING* PATH$1 )
{
	label$142:;
	STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll), PATH$1, -1ll );
	label$143:;
}

static void FBCADDLIBPATHFOR( char* LIBNAME$1 )
{
	FBSTRING TMP$89$1;
	label$144:;
	FBSTRING PATH$1;
	__builtin_memset( &PATH$1, 0, 24ll );
	__builtin_memset( &TMP$89$1, 0, 24ll );
	FBSTRING* vr$2 = FBCBUILDPATHTOLIBFILE( LIBNAME$1 );
	fb_StrAssign( (void*)&TMP$89$1, -1ll, (void*)vr$2, -1ll, 0 );
	FBSTRING* vr$4 = HSTRIPFILENAME( (char*)*(char**)&TMP$89$1 );
	fb_StrAssign( (void*)&PATH$1, -1ll, (void*)vr$4, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&TMP$89$1 );
	FBSTRING* vr$8 = PATHSTRIPDIV( &PATH$1 );
	fb_StrAssign( (void*)&PATH$1, -1ll, (void*)vr$8, -1ll, 0 );
	int64 vr$11 = fb_StrLen( (void*)&PATH$1, -1ll );
	if( vr$11 <= 0ll) goto label$147;
	{
		FBCADDDEFLIBPATH( &PATH$1 );
	}
	label$147:;
	label$146:;
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	label$145:;
}

static void FBCFINDBIN( int64 TOOL$1, FBSTRING* PATH$1 )
{
	label$148:;
	if( (*(int64*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) & 4ll) == 0ll) goto label$151;
	{
		fb_StrAssign( (void*)PATH$1, -1ll, (void*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 40ll), 261ll, 0 );
		goto label$149;
	}
	label$151:;
	label$150:;
	*($11FBCTOOLFLAG*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) = *(int64*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) & -9ll;
	if( (*(int64*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) & 2ll) == 0ll) goto label$153;
	{
		FBSTRING* vr$11 = fb_StrAllocTempDescZ( (char*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 16ll) );
		FBSTRING* vr$12 = fb_GetEnviron( (FBSTRING*)vr$11 );
		fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$12, -1ll, 0 );
	}
	label$153:;
	label$152:;
	int64 vr$13 = fb_StrLen( (void*)PATH$1, -1ll );
	if( vr$13 != 0ll) goto label$155;
	{
		FBSTRING TMP$90$2;
		FBSTRING TMP$91$2;
		__builtin_memset( &TMP$90$2, 0, 24ll );
		FBSTRING* vr$19 = fb_StrConcat( &TMP$90$2, (void*)((uint8*)&FBC$ + 3037ll), 261ll, (void*)((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)), 16ll );
		__builtin_memset( &TMP$91$2, 0, 24ll );
		FBSTRING* vr$22 = fb_StrConcat( &TMP$91$2, (void*)vr$19, -1ll, (void*)"", 1ll );
		fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$22, -1ll, 0 );
		int64 vr$24 = HFILEEXISTS( (char*)*(char**)PATH$1 );
		if( vr$24 != 0ll) goto label$157;
		{
			{
				int64 TMP$92$4;
				int64 vr$25 = FBGETOPTION( 2ll );
				TMP$92$4 = vr$25;
				if( TMP$92$4 == 1ll) goto label$160;
				label$161:;
				if( TMP$92$4 != 2ll) goto label$159;
				label$160:;
				{
					if( TOOL$1 != 1ll) goto label$163;
					{
						FBSTRING TMP$94$6;
						__builtin_memset( &TMP$94$6, 0, 24ll );
						fb_StrAssign( (void*)&TMP$94$6, -1ll, (void*)" -print-prog-name=as", 21ll, 0 );
						FBSTRING* vr$29 = FBCQUERYCC( &TMP$94$6 );
						fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$29, -1ll, 0 );
						fb_StrDelete( (FBSTRING*)&TMP$94$6 );
					}
					goto label$162;
					label$163:;
					if( TOOL$1 != 3ll) goto label$164;
					{
						FBSTRING TMP$96$6;
						__builtin_memset( &TMP$96$6, 0, 24ll );
						fb_StrAssign( (void*)&TMP$96$6, -1ll, (void*)" -print-prog-name=ld", 21ll, 0 );
						FBSTRING* vr$34 = FBCQUERYCC( &TMP$96$6 );
						fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$34, -1ll, 0 );
						fb_StrDelete( (FBSTRING*)&TMP$96$6 );
					}
					label$164:;
					label$162:;
				}
				goto label$158;
				label$159:;
				if( TMP$92$4 == 0ll) goto label$166;
				label$167:;
				if( TMP$92$4 != 4ll) goto label$165;
				label$166:;
				{
				}
				label$165:;
				label$158:;
			}
		}
		label$157:;
		label$156:;
		int64 vr$37 = HFILEEXISTS( (char*)*(char**)PATH$1 );
		if( vr$37 != 0ll) goto label$169;
		{
			int64 vr$38 = FBGETOPTION( 3ll );
			if( vr$38 == 12ll) goto label$171;
			{
				int64 vr$40 = fb_StrLen( (void*)((uint8*)&FBC$ + 3820ll), 261ll );
				if( vr$40 <= 0ll) goto label$173;
				{
					FBSTRING TMP$97$5;
					FBSTRING TMP$98$5;
					__builtin_memset( &TMP$97$5, 0, 24ll );
					FBSTRING* vr$46 = fb_StrConcat( &TMP$97$5, (void*)((uint8*)&FBC$ + 3820ll), 261ll, (void*)((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)), 16ll );
					__builtin_memset( &TMP$98$5, 0, 24ll );
					FBSTRING* vr$49 = fb_StrConcat( &TMP$98$5, (void*)vr$46, -1ll, (void*)"", 1ll );
					fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$49, -1ll, 0 );
				}
				goto label$172;
				label$173:;
				{
					FBSTRING TMP$99$5;
					FBSTRING TMP$100$5;
					__builtin_memset( &TMP$99$5, 0, 24ll );
					FBSTRING* vr$55 = fb_StrConcat( &TMP$99$5, (void*)((uint8*)&FBC$ + 2225ll), 129ll, (void*)((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)), 16ll );
					__builtin_memset( &TMP$100$5, 0, 24ll );
					FBSTRING* vr$58 = fb_StrConcat( &TMP$100$5, (void*)vr$55, -1ll, (void*)"", 1ll );
					fb_StrAssign( (void*)PATH$1, -1ll, (void*)vr$58, -1ll, 0 );
				}
				label$172:;
			}
			goto label$170;
			label$171:;
			{
				fb_StrAssign( (void*)PATH$1, -1ll, (void*)((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)), 16ll, 0 );
			}
			label$170:;
			*($11FBCTOOLFLAG*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) = *(int64*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) | 8ll;
		}
		label$169:;
		label$168:;
	}
	label$155:;
	label$154:;
	fb_StrAssign( (void*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 40ll), 261ll, (void*)PATH$1, -1ll, 0 );
	*($11FBCTOOLFLAG*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) = *(int64*)(((int64)(struct $11FBCTOOLINFO*)FBCTOOLTB$ + (TOOL$1 * 304ll)) + 32ll) | 4ll;
	label$149:;
}

static int64 FBCRUNBIN( char* ACTION$1, int64 TOOL$1, FBSTRING* LN$1 )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$174:;
	int64 RESULT$1;
	FBSTRING PATH$1;
	__builtin_memset( &PATH$1, 0, 24ll );
	FBCFINDBIN( TOOL$1, &PATH$1 );
	if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$177;
	{
		FBSTRING TMP$102$2;
		FBSTRING TMP$104$2;
		FBSTRING TMP$105$2;
		__builtin_memset( &TMP$102$2, 0, 24ll );
		FBSTRING* vr$5 = fb_StrConcat( &TMP$102$2, (void*)ACTION$1, 0ll, (void*)": ", 3ll );
		fb_PrintString( 0, (FBSTRING*)vr$5, 2 );
		__builtin_memset( &TMP$104$2, 0, 24ll );
		FBSTRING* vr$9 = fb_StrConcat( &TMP$104$2, (void*)&PATH$1, -1ll, (void*)" ", 2ll );
		__builtin_memset( &TMP$105$2, 0, 24ll );
		FBSTRING* vr$12 = fb_StrConcat( &TMP$105$2, (void*)vr$9, -1ll, (void*)LN$1, -1ll );
		fb_PrintString( 0, (FBSTRING*)vr$12, 1 );
	}
	label$177:;
	label$176:;
	int32 vr$14 = fb_Exec( (FBSTRING*)&PATH$1, (FBSTRING*)LN$1 );
	RESULT$1 = (int64)vr$14;
	if( RESULT$1 != 0ll) goto label$179;
	{
		fb$result$1 = -1ll;
	}
	goto label$178;
	label$179:;
	if( RESULT$1 >= 0ll) goto label$180;
	{
		ERRREPORTEX( 91ll, (char*)*(char**)&PATH$1, -1ll, 6ll, (char*)0ull );
	}
	goto label$178;
	label$180:;
	{
		if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$182;
		{
			FBSTRING TMP$108$3;
			FBSTRING TMP$109$3;
			FBSTRING TMP$110$3;
			FBSTRING TMP$111$3;
			FBSTRING* vr$16 = fb_LongintToStr( RESULT$1 );
			__builtin_memset( &TMP$108$3, 0, 24ll );
			FBSTRING* vr$20 = fb_StrConcat( &TMP$108$3, (void*)ACTION$1, 0ll, (void*)" failed: '", 11ll );
			__builtin_memset( &TMP$109$3, 0, 24ll );
			FBSTRING* vr$23 = fb_StrConcat( &TMP$109$3, (void*)vr$20, -1ll, (void*)&PATH$1, -1ll );
			__builtin_memset( &TMP$110$3, 0, 24ll );
			FBSTRING* vr$26 = fb_StrConcat( &TMP$110$3, (void*)vr$23, -1ll, (void*)"' terminated with exit code ", 29ll );
			__builtin_memset( &TMP$111$3, 0, 24ll );
			FBSTRING* vr$29 = fb_StrConcat( &TMP$111$3, (void*)vr$26, -1ll, (void*)vr$16, -1ll );
			fb_PrintString( 0, (FBSTRING*)vr$29, 1 );
		}
		label$182:;
		label$181:;
	}
	label$178:;
	fb_StrDelete( (FBSTRING*)&PATH$1 );
	label$175:;
	return fb$result$1;
}

static int64 CLEARDEFLIST( FBSTRING* DEFFILE$1 )
{
	FBSTRING TMP$113$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$183:;
	int64 FI$1;
	int32 vr$1 = fb_FileFree(  );
	FI$1 = (int64)vr$1;
	int32 vr$4 = fb_FileOpen( (FBSTRING*)DEFFILE$1, 2u, 0u, 0u, (int32)FI$1, 0 );
	if( (int64)vr$4 == 0ll) goto label$186;
	{
		fb$result$1 = 0ll;
		goto label$184;
	}
	label$186:;
	label$185:;
	FBSTRING CLEANED$1;
	FBSTRING* vr$6 = HSTRIPEXT( DEFFILE$1 );
	__builtin_memset( &TMP$113$1, 0, 24ll );
	FBSTRING* vr$9 = fb_StrConcat( &TMP$113$1, (void*)vr$6, -1ll, (void*)".clean.def", 11ll );
	fb_StrInit( (void*)&CLEANED$1, -1ll, (void*)vr$9, -1ll, 0 );
	int64 FO$1;
	int32 vr$11 = fb_FileFree(  );
	FO$1 = (int64)vr$11;
	int32 vr$15 = fb_FileOpen( (FBSTRING*)&CLEANED$1, 3u, 0u, 0u, (int32)FO$1, 0 );
	if( (int64)vr$15 == 0ll) goto label$188;
	{
		int32 vr$18 = fb_FileClose( (int32)FI$1 );
		if( (int64)vr$18 == 0ll) goto label$189;
		void* vr$20 = fb_ErrorThrowAt( 661, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
		goto *vr$20;
		label$189:;
		fb$result$1 = 0ll;
		fb_StrDelete( (FBSTRING*)&CLEANED$1 );
		goto label$184;
	}
	label$188:;
	label$187:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	label$190:;
	int32 vr$24 = fb_FileEof( (int32)FI$1 );
	if( (int64)vr$24 != 0ll) goto label$191;
	{
		int64 TMP$115$2;
		fb_FileLineInput( (int32)FI$1, (void*)&LN$1, -1ll, 0 );
		FBSTRING* vr$29 = fb_RIGHT( (FBSTRING*)&LN$1, 4ll );
		int32 vr$30 = fb_StrCompare( (void*)vr$29, -1ll, (void*)"DATA", 5ll );
		if( (int64)vr$30 != 0ll) goto label$193;
		{
			int64 vr$33 = fb_StrLen( (void*)&LN$1, -1ll );
			FBSTRING* vr$36 = fb_LEFT( (FBSTRING*)&LN$1, vr$33 + -4ll );
			fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$36, -1ll, 0 );
		}
		label$193:;
		label$192:;
		TMP$115$2 = FO$1;
		fb_PrintString( (int32)TMP$115$2, (FBSTRING*)&LN$1, 1 );
	}
	goto label$190;
	label$191:;
	int32 vr$41 = fb_FileClose( (int32)FO$1 );
	if( (int64)vr$41 == 0ll) goto label$194;
	void* vr$43 = fb_ErrorThrowAt( 676, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$43;
	label$194:;
	int32 vr$45 = fb_FileClose( (int32)FI$1 );
	if( (int64)vr$45 == 0ll) goto label$195;
	void* vr$47 = fb_ErrorThrowAt( 677, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$47;
	label$195:;
	fb_FileKill( (FBSTRING*)DEFFILE$1 );
	int32 vr$49 = rename( (char*)*(char**)&CLEANED$1, (char*)*(char**)DEFFILE$1 );
	fb$result$1 = (int64)-((int64)vr$49 == 0ll);
	fb_StrDelete( (FBSTRING*)&LN$1 );
	fb_StrDelete( (FBSTRING*)&CLEANED$1 );
	goto label$184;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	fb_StrDelete( (FBSTRING*)&CLEANED$1 );
	label$184:;
	return fb$result$1;
}

static int64 HGENERATEEMPTYDEFFILE( FBSTRING* DEFFILE$1 )
{
	int32 TMP$116$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$196:;
	int32 F$1;
	int32 vr$1 = fb_FileFree(  );
	F$1 = vr$1;
	int32 vr$2 = fb_FileOpen( (FBSTRING*)DEFFILE$1, 3u, 0u, 0u, F$1, 0 );
	if( (int64)vr$2 == 0ll) goto label$199;
	{
		goto label$197;
	}
	label$199:;
	label$198:;
	TMP$116$1 = F$1;
	FBSTRING* vr$4 = fb_StrAllocTempDescZEx( (char*)"EXPORTS", 7ll );
	fb_PrintString( TMP$116$1, (FBSTRING*)vr$4, 1 );
	int32 vr$5 = fb_FileClose( F$1 );
	if( (int64)vr$5 == 0ll) goto label$200;
	void* vr$7 = fb_ErrorThrowAt( 691, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$7;
	label$200:;
	fb$result$1 = -1ll;
	label$197:;
	return fb$result$1;
}

static int64 MAKEIMPLIB( FBSTRING* DLLNAME$1, FBSTRING* DEFFILE$1 )
{
	FBSTRING TMP$120$1;
	FBSTRING TMP$121$1;
	FBSTRING TMP$122$1;
	FBSTRING TMP$126$1;
	FBSTRING TMP$127$1;
	FBSTRING TMP$128$1;
	FBSTRING TMP$129$1;
	FBSTRING TMP$130$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$201:;
	int64 vr$1 = CLEARDEFLIST( DEFFILE$1 );
	if( vr$1 != 0ll) goto label$204;
	{
		goto label$202;
	}
	label$204:;
	label$203:;
	int64 vr$3 = fb_FileLen( (char*)*(char**)DEFFILE$1 );
	if( vr$3 != 0ll) goto label$206;
	{
		int64 vr$4 = HGENERATEEMPTYDEFFILE( DEFFILE$1 );
		if( vr$4 != 0ll) goto label$208;
		{
			goto label$202;
		}
		label$208:;
		label$207:;
	}
	label$206:;
	label$205:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	__builtin_memset( &TMP$120$1, 0, 24ll );
	FBSTRING* vr$8 = fb_StrConcat( &TMP$120$1, (void*)"--def \x22", 8ll, (void*)DEFFILE$1, -1ll );
	__builtin_memset( &TMP$121$1, 0, 24ll );
	FBSTRING* vr$11 = fb_StrConcat( &TMP$121$1, (void*)vr$8, -1ll, (void*)"\x22", 2ll );
	__builtin_memset( &TMP$122$1, 0, 24ll );
	FBSTRING* vr$15 = fb_StrConcat( &TMP$122$1, (void*)&LN$1, -1ll, (void*)vr$11, -1ll );
	fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$15, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)" --dllname \x22", 13ll, 0 );
	FBSTRING* vr$19 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 968ll) );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$19, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22", 2ll, 0 );
	FBSTRING* vr$23 = HSTRIPFILENAME( (char*)((uint8*)&FBC$ + 968ll) );
	__builtin_memset( &TMP$126$1, 0, 24ll );
	FBSTRING* vr$26 = fb_StrConcat( &TMP$126$1, (void*)" --output-lib \x22", 16ll, (void*)vr$23, -1ll );
	__builtin_memset( &TMP$127$1, 0, 24ll );
	FBSTRING* vr$29 = fb_StrConcat( &TMP$127$1, (void*)vr$26, -1ll, (void*)"lib", 4ll );
	__builtin_memset( &TMP$128$1, 0, 24ll );
	FBSTRING* vr$32 = fb_StrConcat( &TMP$128$1, (void*)vr$29, -1ll, (void*)DLLNAME$1, -1ll );
	__builtin_memset( &TMP$129$1, 0, 24ll );
	FBSTRING* vr$35 = fb_StrConcat( &TMP$129$1, (void*)vr$32, -1ll, (void*)".dll.a\x22", 8ll );
	__builtin_memset( &TMP$130$1, 0, 24ll );
	FBSTRING* vr$39 = fb_StrConcat( &TMP$130$1, (void*)&LN$1, -1ll, (void*)vr$35, -1ll );
	fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$39, -1ll, 0 );
	int64 vr$42 = FBCRUNBIN( (char*)"creating import library", 7ll, &LN$1 );
	if( vr$42 != 0ll) goto label$210;
	{
		fb_StrDelete( (FBSTRING*)&LN$1 );
		goto label$202;
	}
	label$210:;
	label$209:;
	if( *(int64*)((uint8*)&FBC$ + 80ll) != 0ll) goto label$212;
	{
		FBCADDTEMP( DEFFILE$1 );
	}
	label$212:;
	label$211:;
	fb$result$1 = -1ll;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$202:;
	return fb$result$1;
}

static FBSTRING* HFINDLIB( char* FILE$1 )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$213:;
	FBSTRING FOUND$1;
	FBSTRING* vr$1 = FBCBUILDPATHTOLIBFILE( FILE$1 );
	fb_StrInit( (void*)&FOUND$1, -1ll, (void*)vr$1, -1ll, 0 );
	int64 vr$4 = fb_StrLen( (void*)&FOUND$1, -1ll );
	if( vr$4 <= 0ll) goto label$216;
	{
		fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)" \x22", 3ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)&FOUND$1, -1ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)"\x22", 2ll, 0 );
	}
	goto label$215;
	label$216:;
	{
		ERRREPORTEX( 23ll, (char*)FILE$1, -1ll, 1ll, (char*)0ull );
	}
	label$215:;
	fb_StrDelete( (FBSTRING*)&FOUND$1 );
	label$214:;
	FBSTRING* vr$11 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$11;
}

static int64 FBCLINKERISGOLD( void )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$217:;
	int64 vr$1 = FBGETOPTION( 3ll );
	if( vr$1 != 8ll) goto label$220;
	{
		fb$result$1 = 0ll;
		goto label$218;
	}
	goto label$219;
	label$220:;
	{
		FBSTRING LDCMD$2;
		__builtin_memset( &LDCMD$2, 0, 24ll );
		FBCFINDBIN( 3ll, &LDCMD$2 );
		fb_StrConcatAssign( (void*)&LDCMD$2, -1ll, (void*)" --version", 11ll, 0 );
		FBSTRING* vr$5 = fb_StrAllocTempDescZEx( (char*)"GNU gold", 8ll );
		FBSTRING* vr$7 = HGET1STOUTPUTLINEFROMCOMMAND( &LDCMD$2 );
		int64 vr$8 = fb_StrInstr( 1ll, (FBSTRING*)vr$7, (FBSTRING*)vr$5 );
		fb$result$1 = (int64)-(vr$8 > 0ll);
		fb_StrDelete( (FBSTRING*)&LDCMD$2 );
		goto label$218;
		fb_StrDelete( (FBSTRING*)&LDCMD$2 );
	}
	label$219:;
	label$218:;
	return fb$result$1;
}

static int64 FBCISUSINGGOLDLINKER( void )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$221:;
	int64 vr$1 = FBTARGETSUPPORTSELF(  );
	if( vr$1 == 0ll) goto label$224;
	{
		int64 vr$2 = FBCLINKERISGOLD(  );
		fb$result$1 = vr$2;
		goto label$222;
	}
	label$224:;
	label$223:;
	fb$result$1 = 0ll;
	goto label$222;
	label$222:;
	return fb$result$1;
}

static FBSTRING* HDARWINMINVERSION( void )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$225:;
	FBSTRING MINVER$1;
	FBSTRING* vr$1 = fb_StrAllocTempDescZEx( (char*)"MACOSX_DEPLOYMENT_TARGET", 24ll );
	FBSTRING* vr$2 = fb_GetEnviron( (FBSTRING*)vr$1 );
	fb_StrInit( (void*)&MINVER$1, -1ll, (void*)vr$2, -1ll, 0 );
	int64 vr$5 = fb_StrLen( (void*)&MINVER$1, -1ll );
	if( vr$5 != 0ll) goto label$228;
	{
		fb_StrAssign( (void*)&MINVER$1, -1ll, (void*)"11.0", 5ll, 0 );
	}
	label$228:;
	label$227:;
	fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)&MINVER$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&MINVER$1 );
	label$226:;
	FBSTRING* vr$11 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$11;
}

static FBSTRING* HDARWINLINKERFLAGS( void )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$229:;
	FBSTRING SDK$1;
	FBSTRING* vr$1 = fb_StrAllocTempDescZEx( (char*)"SDKROOT", 7ll );
	FBSTRING* vr$2 = fb_GetEnviron( (FBSTRING*)vr$1 );
	fb_StrInit( (void*)&SDK$1, -1ll, (void*)vr$2, -1ll, 0 );
	FBSTRING MINVER$1;
	FBSTRING* vr$4 = HDARWINMINVERSION(  );
	fb_StrInit( (void*)&MINVER$1, -1ll, (void*)vr$4, -1ll, 0 );
	int64 vr$7 = fb_StrLen( (void*)&SDK$1, -1ll );
	if( vr$7 != 0ll) goto label$232;
	{
		int64 F$2;
		int32 vr$8 = fb_FileFree(  );
		F$2 = (int64)vr$8;
		FBSTRING* vr$11 = fb_StrAllocTempDescZEx( (char*)"xcrun --show-sdk-path", 21ll );
		int32 vr$12 = fb_FileOpenPipe( (FBSTRING*)vr$11, 2u, 0u, 0u, (int32)F$2, 0, (char*)0ull );
		if( (int64)vr$12 != 0ll) goto label$234;
		{
			fb_FileLineInput( (int32)F$2, (void*)&SDK$1, -1ll, 0 );
			int32 vr$17 = fb_FileClose( (int32)F$2 );
			if( (int64)vr$17 == 0ll) goto label$235;
			void* vr$19 = fb_ErrorThrowAt( 785, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
			goto *vr$19;
			label$235:;
		}
		label$234:;
		label$233:;
	}
	label$232:;
	label$231:;
	int64 vr$21 = fb_StrLen( (void*)&SDK$1, -1ll );
	if( vr$21 <= 0ll) goto label$237;
	{
		fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)"-macos_version_min ", 20ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)&MINVER$1, -1ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)" -syslibroot ", 14ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)"\x22", 2ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)&SDK$1, -1ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)"\x22", 2ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)" ", 2ll, 0 );
	}
	goto label$236;
	label$237:;
	{
		fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)"-macos_version_min ", 20ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)&MINVER$1, -1ll, 0 );
		fb_StrConcatAssign( (void*)&fb$result$1, -1ll, (void*)" ", 2ll, 0 );
	}
	label$236:;
	fb_StrDelete( (FBSTRING*)&MINVER$1 );
	fb_StrDelete( (FBSTRING*)&SDK$1 );
	label$230:;
	FBSTRING* vr$38 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$38;
}

static int64 HLINKFILES( void )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$238:;
	FBSTRING LDCLINE$1;
	__builtin_memset( &LDCLINE$1, 0, 24ll );
	FBSTRING DLLNAME$1;
	__builtin_memset( &DLLNAME$1, 0, 24ll );
	FBSTRING DEFFILE$1;
	__builtin_memset( &DEFFILE$1, 0, 24ll );
	fb$result$1 = 0ll;
	HSETOUTNAME(  );
	{
		int64 TMP$142$2;
		int64 vr$4 = FBGETOPTION( 3ll );
		TMP$142$2 = vr$4;
		if( TMP$142$2 != 0ll) goto label$241;
		label$242:;
		{
			{
				int64 TMP$143$4;
				int64 vr$5 = FBGETCPUFAMILY(  );
				TMP$143$4 = vr$5;
				if( TMP$143$4 != 0ll) goto label$244;
				label$245:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-m i386pe ", 11ll, 0 );
				}
				goto label$243;
				label$244:;
				if( TMP$143$4 != 1ll) goto label$246;
				label$247:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-m i386pep ", 12ll, 0 );
				}
				label$246:;
				label$243:;
			}
		}
		goto label$240;
		label$241:;
		if( TMP$142$2 != 2ll) goto label$248;
		label$249:;
		{
			{
				int64 TMP$146$4;
				int64 vr$8 = FBGETCPUFAMILY(  );
				TMP$146$4 = vr$8;
				if( TMP$146$4 != 0ll) goto label$251;
				label$252:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-m elf_i386 ", 13ll, 0 );
				}
				goto label$250;
				label$251:;
				if( TMP$146$4 != 1ll) goto label$253;
				label$254:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-m elf_x86_64 ", 15ll, 0 );
				}
				goto label$250;
				label$253:;
				if( TMP$146$4 != 2ll) goto label$255;
				label$256:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-m armelf_linux_eabi ", 22ll, 0 );
				}
				label$255:;
				label$250:;
			}
		}
		goto label$240;
		label$248:;
		if( TMP$142$2 != 3ll) goto label$257;
		label$258:;
		{
			int64 vr$13 = fb_StrLen( (void*)((uint8*)&FBC$ + 2354ll), 261ll );
			int64 vr$15 = FBGETOPTION( 2ll );
			if( ((int64)-(vr$13 == 0ll) & (int64)-(vr$15 == 1ll)) == 0ll) goto label$260;
			{
				FBSTRING* vr$18 = FBCFINDSYSROOT(  );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 2354ll), 261ll, (void*)vr$18, -1ll, 0 );
				FBSTRING* vr$21 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 2354ll) );
				FBSTRING* vr$22 = fb_LEFT( (FBSTRING*)vr$21, 5ll );
				int32 vr$23 = fb_StrCompare( (void*)vr$22, -1ll, (void*)"/tmp/", 6ll );
				if( (int64)vr$23 != 0ll) goto label$262;
				{
					ERRREPORTWARNEX( 51ll, (char*)0ull, 0ll, 1ll, (char*)0ull );
				}
				label$262:;
				label$261:;
			}
			label$260:;
			label$259:;
			FBSTRING ARGS$3;
			fb_StrInit( (void*)&ARGS$3, -1ll, (void*)"", 1ll, 0 );
			int64 vr$27 = fb_StrLen( (void*)((uint8*)&FBC$ + 2096ll), 129ll );
			if( vr$27 <= 0ll) goto label$264;
			{
				fb_StrAssign( (void*)&ARGS$3, -1ll, (void*)" -target ", 10ll, 0 );
				fb_StrConcatAssign( (void*)&ARGS$3, -1ll, (void*)((uint8*)&FBC$ + 2096ll), 129ll, 0 );
			}
			label$264:;
			label$263:;
			fb_StrConcatAssign( (void*)&ARGS$3, -1ll, (void*)" -print-libgcc-file-name", 25ll, 0 );
			FBSTRING PATH$3;
			FBSTRING* vr$33 = FBCQUERYCC( &ARGS$3 );
			fb_StrInit( (void*)&PATH$3, -1ll, (void*)vr$33, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)&PATH$3, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" ", 2ll, 0 );
			int64 vr$38 = FBGETOPTION( 4ll );
			if( vr$38 != 17ll) goto label$266;
			{
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"--fix-cortex-a8 ", 17ll, 0 );
			}
			label$266:;
			label$265:;
			fb_StrDelete( (FBSTRING*)&PATH$3 );
			fb_StrDelete( (FBSTRING*)&ARGS$3 );
		}
		goto label$240;
		label$257:;
		if( TMP$142$2 != 10ll) goto label$267;
		label$268:;
		{
			{
				int64 TMP$154$4;
				int64 vr$42 = FBGETCPUFAMILY(  );
				TMP$154$4 = vr$42;
				if( TMP$154$4 != 0ll) goto label$270;
				label$271:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-arch i386 ", 12ll, 0 );
				}
				goto label$269;
				label$270:;
				if( TMP$154$4 != 1ll) goto label$272;
				label$273:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-arch x86_64 ", 14ll, 0 );
				}
				goto label$269;
				label$272:;
				if( TMP$154$4 != 2ll) goto label$274;
				label$275:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-arch armv6 ", 13ll, 0 );
				}
				goto label$269;
				label$274:;
				if( TMP$154$4 != 3ll) goto label$276;
				label$277:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-arch arm64 ", 13ll, 0 );
				}
				label$276:;
				label$269:;
			}
			FBSTRING* vr$47 = HDARWINLINKERFLAGS(  );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$47, -1ll, 0 );
		}
		label$267:;
		label$240:;
	}
	fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"-o \x22", 5ll, 0 );
	fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
	fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"\x22", 2ll, 0 );
	int64 vr$53 = FBGETOPTION( 3ll );
	int64 vr$55 = FBGETOPTION( 0ll );
	if( ((int64)-(vr$53 == 4ll) & (int64)-(vr$55 == 2ll)) == 0ll) goto label$279;
	{
		FBSTRING TMP$162$2;
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -I \x22lib", 9ll, 0 );
		__builtin_memset( &TMP$162$2, 0, 24ll );
		fb_StrAssign( (void*)&TMP$162$2, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
		FBSTRING* vr$63 = HSTRIPEXT( &TMP$162$2 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$162$2, -1ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$63, -1ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"_il.a\x22", 7ll, 0 );
		fb_StrDelete( (FBSTRING*)&TMP$162$2 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -U", 4ll, 0 );
		{
			FBSTRING* OBJFILE$3;
			void* vr$71 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
			OBJFILE$3 = (FBSTRING*)vr$71;
			label$280:;
			if( OBJFILE$3 == (FBSTRING*)0ull) goto label$281;
			{
				FBSTRING TMP$165$4;
				FBSTRING TMP$166$4;
				FBSTRING TMP$167$4;
				__builtin_memset( &TMP$165$4, 0, 24ll );
				FBSTRING* vr$74 = fb_StrConcat( &TMP$165$4, (void*)" \x22", 3ll, (void*)OBJFILE$3, -1ll );
				__builtin_memset( &TMP$166$4, 0, 24ll );
				FBSTRING* vr$77 = fb_StrConcat( &TMP$166$4, (void*)vr$74, -1ll, (void*)"\x22", 2ll );
				__builtin_memset( &TMP$167$4, 0, 24ll );
				FBSTRING* vr$81 = fb_StrConcat( &TMP$167$4, (void*)&LDCLINE$1, -1ll, (void*)vr$77, -1ll );
				fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$81, -1ll, 0 );
				void* vr$83 = LISTGETNEXT( (void*)OBJFILE$3 );
				OBJFILE$3 = (FBSTRING*)vr$83;
			}
			goto label$280;
			label$281:;
		}
		{
			FBSTRING* LIBFILE$3;
			void* vr$85 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 464ll) );
			LIBFILE$3 = (FBSTRING*)vr$85;
			if( LIBFILE$3 == (FBSTRING*)0ull) goto label$283;
			{
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -lc", 5ll, 0 );
			}
			label$283:;
			label$282:;
			label$284:;
			if( LIBFILE$3 == (FBSTRING*)0ull) goto label$285;
			{
				FBSTRING TMP$169$4;
				FBSTRING TMP$170$4;
				FBSTRING TMP$171$4;
				__builtin_memset( &TMP$169$4, 0, 24ll );
				FBSTRING* vr$89 = fb_StrConcat( &TMP$169$4, (void*)" \x22", 3ll, (void*)LIBFILE$3, -1ll );
				__builtin_memset( &TMP$170$4, 0, 24ll );
				FBSTRING* vr$92 = fb_StrConcat( &TMP$170$4, (void*)vr$89, -1ll, (void*)"\x22", 2ll );
				__builtin_memset( &TMP$171$4, 0, 24ll );
				FBSTRING* vr$96 = fb_StrConcat( &TMP$171$4, (void*)&LDCLINE$1, -1ll, (void*)vr$92, -1ll );
				fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$96, -1ll, 0 );
				void* vr$98 = LISTGETNEXT( (void*)LIBFILE$3 );
				LIBFILE$3 = (FBSTRING*)vr$98;
			}
			goto label$284;
			label$285:;
		}
		int64 vr$100 = FBCRUNBIN( (char*)"making DXE", 11ll, &LDCLINE$1 );
		fb$result$1 = vr$100;
		fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
		fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
		fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
		goto label$239;
	}
	label$279:;
	label$278:;
	{
		uint64 TMP$173$2;
		int64 vr$104 = FBGETOPTION( 3ll );
		TMP$173$2 = (uint64)vr$104;
		goto label$287;
		label$288:;
		{
			int64 vr$106 = fb_StrLen( (void*)((uint8*)&FBC$ + 1893ll), 129ll );
			if( vr$106 != 0ll) goto label$290;
			{
				fb_StrAssign( (void*)((uint8*)&FBC$ + 1893ll), 129ll, (void*)"console", 8ll, 0 );
			}
			goto label$289;
			label$290:;
			{
				int32 vr$109 = fb_StrCompare( (void*)((uint8*)&FBC$ + 1893ll), 129ll, (void*)"gui", 4ll );
				if( (int64)vr$109 != 0ll) goto label$292;
				{
					fb_StrAssign( (void*)((uint8*)&FBC$ + 1893ll), 129ll, (void*)"windows", 8ll, 0 );
				}
				label$292:;
				label$291:;
			}
			label$289:;
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -subsystem ", 13ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 1893ll), 129ll, 0 );
			int64 vr$115 = FBGETOPTION( 0ll );
			if( vr$115 != 2ll) goto label$294;
			{
				FBSTRING TMP$178$4;
				FBSTRING TMP$179$4;
				__builtin_memset( &TMP$179$4, 0, 24ll );
				__builtin_memset( &TMP$178$4, 0, 24ll );
				fb_StrAssign( (void*)&TMP$178$4, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
				FBSTRING* vr$121 = HSTRIPEXT( &TMP$178$4 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$178$4, -1ll, 0 );
				fb_StrAssign( (void*)&TMP$179$4, -1ll, (void*)vr$121, -1ll, 0 );
				FBSTRING* vr$125 = HSTRIPPATH( (char*)*(char**)&TMP$179$4 );
				fb_StrAssign( (void*)&DLLNAME$1, -1ll, (void*)vr$125, -1ll, 0 );
				fb_StrDelete( (FBSTRING*)&TMP$179$4 );
				fb_StrDelete( (FBSTRING*)&TMP$178$4 );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --dll --enable-stdcall-fixup", 30ll, 0 );
				int64 vr$130 = FBGETCPUFAMILY(  );
				if( vr$130 != 0ll) goto label$296;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -e _DllMainCRTStartup@12", 26ll, 0 );
				}
				goto label$295;
				label$296:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -e DllMainCRTStartup", 22ll, 0 );
				}
				label$295:;
			}
			label$294:;
			label$293:;
		}
		goto label$286;
		label$297:;
		{
			int64 vr$133 = FBGETOPTION( 0ll );
			if( vr$133 != 2ll) goto label$299;
			{
				FBSTRING TMP$183$4;
				FBSTRING TMP$184$4;
				__builtin_memset( &TMP$184$4, 0, 24ll );
				__builtin_memset( &TMP$183$4, 0, 24ll );
				fb_StrAssign( (void*)&TMP$183$4, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
				FBSTRING* vr$139 = HSTRIPEXT( &TMP$183$4 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$183$4, -1ll, 0 );
				fb_StrAssign( (void*)&TMP$184$4, -1ll, (void*)vr$139, -1ll, 0 );
				FBSTRING* vr$143 = HSTRIPPATH( (char*)*(char**)&TMP$184$4 );
				fb_StrAssign( (void*)&DLLNAME$1, -1ll, (void*)vr$143, -1ll, 0 );
				fb_StrDelete( (FBSTRING*)&TMP$184$4 );
				fb_StrDelete( (FBSTRING*)&TMP$183$4 );
				int64 vr$147 = FBGETOPTION( 3ll );
				if( vr$147 != 10ll) goto label$301;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dylib -install_name \x22", 24ll, 0 );
					FBSTRING* vr$150 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 968ll) );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$150, -1ll, 0 );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"\x22", 2ll, 0 );
				}
				goto label$300;
				label$301:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -shared -h", 12ll, 0 );
					FBSTRING* vr$155 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 968ll) );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$155, -1ll, 0 );
				}
				label$300:;
				FBSTRING* vr$158 = fb_LEFT( (FBSTRING*)&DLLNAME$1, 3ll );
				int32 vr$159 = fb_StrCompare( (void*)vr$158, -1ll, (void*)"lib", 4ll );
				if( (int64)vr$159 != 0ll) goto label$303;
				{
					int64 vr$162 = fb_StrLen( (void*)&DLLNAME$1, -1ll );
					FBSTRING* vr$165 = fb_RIGHT( (FBSTRING*)&DLLNAME$1, vr$162 + -3ll );
					fb_StrAssign( (void*)&DLLNAME$1, -1ll, (void*)vr$165, -1ll, 0 );
				}
				label$303:;
				label$302:;
			}
			goto label$298;
			label$299:;
			{
				{
					uint64 TMP$188$5;
					int64 vr$167 = FBGETOPTION( 3ll );
					TMP$188$5 = (uint64)vr$167;
					goto label$305;
					label$306:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /libexec/ld-elf.so.1", 38ll, 0 );
					}
					goto label$304;
					label$307:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /libexec/ld-elf.so.2", 38ll, 0 );
					}
					goto label$304;
					label$308:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --dynamic-linker /lib/64/ld.so.1", 34ll, 0 );
					}
					goto label$304;
					label$309:;
					{
						{
							int64 TMP$192$7;
							int64 vr$171 = FBGETCPUFAMILY(  );
							TMP$192$7 = vr$171;
							if( TMP$192$7 != 0ll) goto label$311;
							label$312:;
							{
								fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /lib/ld-linux.so.2", 36ll, 0 );
							}
							goto label$310;
							label$311:;
							if( TMP$192$7 != 1ll) goto label$313;
							label$314:;
							{
								fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /lib64/ld-linux-x86-64.so.2", 45ll, 0 );
							}
							goto label$310;
							label$313:;
							if( TMP$192$7 != 2ll) goto label$315;
							label$316:;
							{
								fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /lib/ld-linux-armhf.so.3", 42ll, 0 );
							}
							goto label$310;
							label$315:;
							if( TMP$192$7 != 3ll) goto label$317;
							label$318:;
							{
								fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /lib/ld-linux-aarch64.so.1", 44ll, 0 );
							}
							label$317:;
							label$310:;
						}
					}
					goto label$304;
					label$319:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /usr/libexec/ld.elf_so", 40ll, 0 );
					}
					goto label$304;
					label$320:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /usr/libexec/ld.so", 36ll, 0 );
					}
					goto label$304;
					label$321:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -dynamic-linker /system/bin/linker", 36ll, 0 );
					}
					goto label$304;
					label$305:;
					static const void* tmp$870[10ll] = {
						&&label$309,
						&&label$321,
						&&label$304,
						&&label$304,
						&&label$306,
						&&label$307,
						&&label$308,
						&&label$320,
						&&label$304,
						&&label$319,
					};
					if( (TMP$188$5 - 2ull) > 9ull ) goto label$304;
					goto *tmp$870[TMP$188$5 - 2ull];
					label$304:;
				}
			}
			label$298:;
			int64 vr$179 = FBGETOPTION( 0ll );
			int64 vr$181 = FBGETOPTION( 34ll );
			int64 vr$183 = FBGETOPTION( 3ll );
			if( (((int64)-(vr$179 == 2ll) | vr$181) & (int64)-(vr$183 != 8ll)) == 0ll) goto label$323;
			{
				int64 vr$186 = FBGETOPTION( 3ll );
				if( vr$186 != 10ll) goto label$325;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -export_dynamic", 17ll, 0 );
				}
				goto label$324;
				label$325:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --export-dynamic", 18ll, 0 );
				}
				label$324:;
			}
			label$323:;
			label$322:;
		}
		goto label$286;
		label$326:;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -nostdlib --file-alignment 0x20 --section-alignment 0x20 -shared", 66ll, 0 );
		}
		goto label$286;
		label$327:;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -O", 4ll, 0 );
			int64 vr$191 = FBGETOPTION( 8ll );
			FBSTRING* vr$192 = fb_LongintToStr( vr$191 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$192, -1ll, 0 );
			static char EMSCRIPTEN_OPTIONS$3[5][32] = { "CASE_INSENSITIVE_FS=1", "TOTAL_MEMORY=67108864", "ALLOW_MEMORY_GROWTH=1", "RETAIN_COMPILER_SETTINGS=1", "ASYNCIFY=1" };
			static struct $8FBARRAY1IcE tmp$209$3 = { (char*)EMSCRIPTEN_OPTIONS$3, (char*)EMSCRIPTEN_OPTIONS$3, 160ll, 32ll, 1ll, 49ll, { { 5ll, 0ll, 4ll } } };
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -Wno-warn-absolute-paths", 26ll, 0 );
			{
				int64 I$4;
				I$4 = 0ll;
				label$331:;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -s ", 5ll, 0 );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((int64)(char*)EMSCRIPTEN_OPTIONS$3 + (I$4 << (5ll & 63ll))), 32ll, 0 );
				}
				label$329:;
				I$4 = I$4 + 1ll;
				label$328:;
				if( I$4 <= 4ll) goto label$331;
				label$330:;
			}
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --shell-file", 14ll, 0 );
			FBSTRING* vr$201 = HFINDLIB( (char*)"fb_shell.html" );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$201, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --post-js", 11ll, 0 );
			FBSTRING* vr$204 = HFINDLIB( (char*)"fb_rtlib.js" );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$204, -1ll, 0 );
			int64 vr$207 = fb_StrLen( (void*)((uint8*)&FBC$ + 1893ll), 129ll );
			if( vr$207 != 0ll) goto label$333;
			{
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --post-js", 11ll, 0 );
				FBSTRING* vr$209 = HFINDLIB( (char*)"termlib_min.js" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$209, -1ll, 0 );
			}
			label$333:;
			label$332:;
		}
		goto label$286;
		label$287:;
		static const void* tmp$871[13ll] = {
			&&label$288,
			&&label$288,
			&&label$297,
			&&label$297,
			&&label$286,
			&&label$326,
			&&label$297,
			&&label$297,
			&&label$297,
			&&label$297,
			&&label$297,
			&&label$297,
			&&label$327,
		};
		if( TMP$173$2 > 12ull ) goto label$286;
		goto *tmp$871[TMP$173$2 - 0ull];
		label$286:;
	}
	int64 vr$211 = FBGETOPTION( 3ll );
	if( vr$211 != 4ll) goto label$335;
	{
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -T \x22", 6ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 3559ll), 261ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"/i386go32.x\x22", 13ll, 0 );
	}
	goto label$334;
	label$335:;
	{
		int64 vr$216 = FBGETOPTION( 40ll );
		int64 vr$217 = FBGETOPTION( 3ll );
		int64 vr$220 = FBGETOPTION( 3ll );
		int64 vr$223 = FBGETOPTION( 3ll );
		int64 vr$226 = FBCISUSINGGOLDLINKER(  );
		if( ((((vr$216 & (int64)-(vr$217 != 10ll)) & (int64)-(vr$220 != 8ll)) & (int64)-(vr$223 != 12ll)) & ~vr$226) == 0ll) goto label$337;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -T \x22", 6ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 3559ll), 261ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"/fbextra.x\x22", 12ll, 0 );
		}
		label$337:;
		label$336:;
	}
	label$334:;
	{
		uint64 TMP$222$2;
		int64 vr$233 = FBGETOPTION( 3ll );
		TMP$222$2 = (uint64)vr$233;
		goto label$339;
		label$340:;
		{
			int64 STACKSIZE$3;
			int64 vr$234 = FBGETOPTION( 39ll );
			STACKSIZE$3 = vr$234;
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --stack ", 10ll, 0 );
			FBSTRING* vr$236 = fb_LongintToStr( STACKSIZE$3 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$236, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)",", 2ll, 0 );
			FBSTRING* vr$239 = fb_LongintToStr( STACKSIZE$3 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$239, -1ll, 0 );
			int64 vr$241 = FBGETOPTION( 0ll );
			if( vr$241 != 2ll) goto label$342;
			{
				FBSTRING TMP$225$4;
				__builtin_memset( &TMP$225$4, 0, 24ll );
				fb_StrAssign( (void*)&TMP$225$4, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
				FBSTRING* vr$246 = HSTRIPEXT( &TMP$225$4 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$225$4, -1ll, 0 );
				fb_StrAssign( (void*)&DEFFILE$1, -1ll, (void*)vr$246, -1ll, 0 );
				fb_StrConcatAssign( (void*)&DEFFILE$1, -1ll, (void*)".def", 5ll, 0 );
				fb_StrDelete( (FBSTRING*)&TMP$225$4 );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --output-def \x22", 16ll, 0 );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)&DEFFILE$1, -1ll, 0 );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"\x22", 2ll, 0 );
			}
			label$342:;
			label$341:;
		}
		goto label$338;
		label$343:;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -e _WinMainCRTStartup", 23ll, 0 );
		}
		goto label$338;
		label$339:;
		static const void* tmp$872[6ll] = {
			&&label$340,
			&&label$340,
			&&label$338,
			&&label$338,
			&&label$338,
			&&label$343,
		};
		if( TMP$222$2 > 5ull ) goto label$338;
		goto *tmp$872[TMP$222$2 - 0ull];
		label$338:;
	}
	if( *(int64*)((uint8*)&FBC$ + 2760ll) == 0ll) goto label$345;
	{
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -Bstatic", 10ll, 0 );
	}
	label$345:;
	label$344:;
	int64 vr$258 = FBGETOPTION( 38ll );
	if( vr$258 == 0ll) goto label$347;
	{
		int64 vr$259 = FBGETOPTION( 0ll );
		if( vr$259 != 0ll) goto label$349;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -pie", 6ll, 0 );
		}
		goto label$348;
		label$349:;
		{
		}
		label$348:;
	}
	label$347:;
	label$346:;
	int64 vr$262 = fb_StrLen( (void*)((uint8*)&FBC$ + 1632ll), 261ll );
	if( vr$262 <= 0ll) goto label$351;
	{
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -Map ", 7ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 1632ll), 261ll, 0 );
	}
	label$351:;
	label$350:;
	int64 vr$266 = FBGETOPTION( 14ll );
	if( vr$266 != 0ll) goto label$353;
	{
		int64 vr$267 = FBGETOPTION( 24ll );
		if( vr$267 == 1ll) goto label$355;
		{
			int64 vr$268 = FBGETOPTION( 3ll );
			int64 vr$270 = FBGETOPTION( 3ll );
			if( ((int64)-(vr$268 != 10ll) & (int64)-(vr$270 != 12ll)) == 0ll) goto label$357;
			{
				if( *(int64*)((uint8*)&FBC$ + 2768ll) == 0ll) goto label$359;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -s", 4ll, 0 );
				}
				label$359:;
				label$358:;
			}
			label$357:;
			label$356:;
		}
		label$355:;
		label$354:;
	}
	label$353:;
	label$352:;
	{
		struct $11TSTRSETITEM* I$2;
		void* vr$275 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 880ll) );
		I$2 = (struct $11TSTRSETITEM*)vr$275;
		FBSTRING L$2;
		__builtin_memset( &L$2, 0, 24ll );
		int64 vr$277 = FBGETOPTION( 3ll );
		if( vr$277 == 12ll) goto label$361;
		{
			fb_StrAssign( (void*)&L$2, -1ll, (void*)" -L \x22", 6ll, 0 );
		}
		goto label$360;
		label$361:;
		{
			fb_StrAssign( (void*)&L$2, -1ll, (void*)" -L\x22", 5ll, 0 );
		}
		label$360:;
		label$362:;
		if( I$2 == (struct $11TSTRSETITEM*)0ull) goto label$363;
		{
			FBSTRING TMP$235$3;
			FBSTRING TMP$236$3;
			FBSTRING TMP$237$3;
			__builtin_memset( &TMP$235$3, 0, 24ll );
			FBSTRING* vr$285 = fb_StrConcat( &TMP$235$3, (void*)&L$2, -1ll, (void*)I$2, -1ll );
			__builtin_memset( &TMP$236$3, 0, 24ll );
			FBSTRING* vr$288 = fb_StrConcat( &TMP$236$3, (void*)vr$285, -1ll, (void*)"\x22", 2ll );
			__builtin_memset( &TMP$237$3, 0, 24ll );
			FBSTRING* vr$292 = fb_StrConcat( &TMP$237$3, (void*)&LDCLINE$1, -1ll, (void*)vr$288, -1ll );
			fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$292, -1ll, 0 );
			void* vr$294 = LISTGETNEXT( (void*)I$2 );
			I$2 = (struct $11TSTRSETITEM*)vr$294;
		}
		goto label$362;
		label$363:;
		fb_StrDelete( (FBSTRING*)&L$2 );
	}
	int64 vr$297 = fb_StrLen( (void*)((uint8*)&FBC$ + 2354ll), 261ll );
	if( vr$297 == 0ll) goto label$365;
	{
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --sysroot=", 12ll, 0 );
		fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 2354ll), 261ll, 0 );
	}
	label$365:;
	label$364:;
	{
		uint64 TMP$238$2;
		int64 vr$301 = FBGETOPTION( 3ll );
		TMP$238$2 = (uint64)vr$301;
		goto label$367;
		label$368:;
		{
			int64 vr$302 = FBGETOPTION( 0ll );
			if( vr$302 != 2ll) goto label$370;
			{
				FBSTRING* vr$303 = HFINDLIB( (char*)"crt0.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$303, -1ll, 0 );
			}
			goto label$369;
			label$370:;
			{
				FBSTRING* vr$305 = HFINDLIB( (char*)"crt0.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$305, -1ll, 0 );
				int64 vr$307 = FBGETOPTION( 24ll );
				if( vr$307 != 1ll) goto label$372;
				{
					FBSTRING* vr$308 = HFINDLIB( (char*)"gcrt0.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$308, -1ll, 0 );
				}
				label$372:;
				label$371:;
			}
			label$369:;
		}
		goto label$366;
		label$373:;
		{
			int64 vr$310 = FBGETOPTION( 0ll );
			if( vr$310 != 2ll) goto label$375;
			{
				FBSTRING* vr$311 = HFINDLIB( (char*)"dllcrt2.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$311, -1ll, 0 );
			}
			goto label$374;
			label$375:;
			{
				FBSTRING* vr$313 = HFINDLIB( (char*)"crt2.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$313, -1ll, 0 );
				int64 vr$315 = FBGETOPTION( 24ll );
				if( vr$315 != 1ll) goto label$377;
				{
					FBSTRING* vr$316 = HFINDLIB( (char*)"gcrt2.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$316, -1ll, 0 );
				}
				label$377:;
				label$376:;
			}
			label$374:;
			FBSTRING* vr$318 = HFINDLIB( (char*)"crtbegin.o" );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$318, -1ll, 0 );
		}
		goto label$366;
		label$378:;
		{
			int64 vr$320 = FBGETOPTION( 24ll );
			if( vr$320 != 1ll) goto label$380;
			{
				FBSTRING* vr$321 = HFINDLIB( (char*)"gcrt0.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$321, -1ll, 0 );
			}
			goto label$379;
			label$380:;
			{
				FBSTRING* vr$323 = HFINDLIB( (char*)"crt0.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$323, -1ll, 0 );
			}
			label$379:;
		}
		goto label$366;
		label$381:;
		{
		}
		goto label$366;
		label$382:;
		{
			int64 vr$325 = FBGETOPTION( 0ll );
			if( vr$325 != 0ll) goto label$384;
			{
				int64 vr$326 = FBGETOPTION( 24ll );
				if( vr$326 == 0ll) goto label$386;
				{
					{
						uint64 TMP$245$6;
						int64 vr$327 = FBGETOPTION( 3ll );
						TMP$245$6 = (uint64)vr$327;
						goto label$388;
						label$389:;
						{
							FBSTRING* vr$328 = HFINDLIB( (char*)"gcrt0.o" );
							fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$328, -1ll, 0 );
						}
						goto label$387;
						label$390:;
						{
							FBSTRING* vr$330 = HFINDLIB( (char*)"gcrt1.o" );
							fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$330, -1ll, 0 );
						}
						goto label$387;
						label$388:;
						static const void* tmp$873[3ll] = {
							&&label$389,
							&&label$390,
							&&label$389,
						};
						if( (TMP$245$6 - 9ull) > 2ull ) goto label$390;
						goto *tmp$873[TMP$245$6 - 9ull];
						label$387:;
					}
				}
				goto label$385;
				label$386:;
				{
					{
						uint64 TMP$247$6;
						int64 vr$332 = FBGETOPTION( 3ll );
						TMP$247$6 = (uint64)vr$332;
						goto label$392;
						label$393:;
						{
							FBSTRING* vr$333 = HFINDLIB( (char*)"crt0.o" );
							fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$333, -1ll, 0 );
						}
						goto label$391;
						label$394:;
						{
							FBSTRING* vr$335 = HFINDLIB( (char*)"crt1.o" );
							fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$335, -1ll, 0 );
						}
						goto label$391;
						label$392:;
						static const void* tmp$874[3ll] = {
							&&label$393,
							&&label$394,
							&&label$393,
						};
						if( (TMP$247$6 - 9ull) > 2ull ) goto label$394;
						goto *tmp$874[TMP$247$6 - 9ull];
						label$391:;
					}
				}
				label$385:;
			}
			label$384:;
			label$383:;
			int64 vr$337 = FBGETOPTION( 3ll );
			if( vr$337 == 10ll) goto label$396;
			{
				int64 vr$338 = FBGETOPTION( 3ll );
				if( vr$338 == 9ll) goto label$398;
				{
					FBSTRING* vr$339 = HFINDLIB( (char*)"crti.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$339, -1ll, 0 );
				}
				label$398:;
				label$397:;
				int64 vr$341 = FBGETOPTION( 38ll );
				if( vr$341 == 0ll) goto label$400;
				{
					FBSTRING* vr$342 = HFINDLIB( (char*)"crtbeginS.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$342, -1ll, 0 );
				}
				goto label$399;
				label$400:;
				{
					FBSTRING* vr$344 = HFINDLIB( (char*)"crtbegin.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$344, -1ll, 0 );
				}
				label$399:;
			}
			label$396:;
			label$395:;
		}
		goto label$366;
		label$401:;
		{
			int64 vr$346 = FBGETOPTION( 0ll );
			if( vr$346 != 0ll) goto label$403;
			{
				if( *(int64*)((uint8*)&FBC$ + 2760ll) == 0ll) goto label$405;
				{
					FBSTRING* vr$347 = HFINDLIB( (char*)"crtbegin_static.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$347, -1ll, 0 );
				}
				goto label$404;
				label$405:;
				{
					FBSTRING* vr$349 = HFINDLIB( (char*)"crtbegin_dynamic.o" );
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$349, -1ll, 0 );
				}
				label$404:;
			}
			goto label$402;
			label$403:;
			{
				FBSTRING* vr$351 = HFINDLIB( (char*)"crtbegin_so.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$351, -1ll, 0 );
			}
			label$402:;
		}
		goto label$366;
		label$406:;
		{
			FBSTRING* vr$353 = HFINDLIB( (char*)"crt0.o" );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$353, -1ll, 0 );
		}
		goto label$366;
		label$367:;
		static const void* tmp$875[12ll] = {
			&&label$373,
			&&label$368,
			&&label$382,
			&&label$401,
			&&label$378,
			&&label$406,
			&&label$382,
			&&label$382,
			&&label$382,
			&&label$382,
			&&label$381,
			&&label$382,
		};
		if( TMP$238$2 > 11ull ) goto label$366;
		goto *tmp$875[TMP$238$2 - 0ull];
		label$366:;
	}
	if( *(int64*)((uint8*)&FBC$ + 2752ll) != 0ll) goto label$408;
	{
		int64 vr$355 = FBGETOPTION( 3ll );
		if( vr$355 == 12ll) goto label$410;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" \x22", 3ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 3559ll), 261ll, 0 );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"/", 2ll, 0 );
			{
				int64 TMP$254$4;
				int64 vr$360 = FBGETOPTION( 24ll );
				TMP$254$4 = vr$360;
				if( TMP$254$4 != 2ll) goto label$412;
				label$413:;
				{
					int64 vr$361 = FBGETOPTION( 38ll );
					if( vr$361 == 0ll) goto label$415;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt1pic.o", 11ll, 0 );
					}
					goto label$414;
					label$415:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt1.o", 8ll, 0 );
					}
					label$414:;
				}
				goto label$411;
				label$412:;
				if( TMP$254$4 != 3ll) goto label$416;
				label$417:;
				{
					int64 vr$364 = FBGETOPTION( 38ll );
					if( vr$364 == 0ll) goto label$419;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt2pic.o", 11ll, 0 );
					}
					goto label$418;
					label$419:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt2.o", 8ll, 0 );
					}
					label$418:;
				}
				goto label$411;
				label$416:;
				{
					int64 vr$367 = FBGETOPTION( 38ll );
					if( vr$367 == 0ll) goto label$422;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt0pic.o", 11ll, 0 );
					}
					goto label$421;
					label$422:;
					{
						fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"fbrt0.o", 8ll, 0 );
					}
					label$421:;
				}
				label$420:;
				label$411:;
			}
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)"\x22", 2ll, 0 );
		}
		label$410:;
		label$409:;
	}
	label$408:;
	label$407:;
	{
		FBSTRING* OBJFILE$2;
		void* vr$372 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
		OBJFILE$2 = (FBSTRING*)vr$372;
		label$423:;
		if( OBJFILE$2 == (FBSTRING*)0ull) goto label$424;
		{
			FBSTRING TMP$261$3;
			FBSTRING TMP$262$3;
			FBSTRING TMP$263$3;
			__builtin_memset( &TMP$261$3, 0, 24ll );
			FBSTRING* vr$375 = fb_StrConcat( &TMP$261$3, (void*)" \x22", 3ll, (void*)OBJFILE$2, -1ll );
			__builtin_memset( &TMP$262$3, 0, 24ll );
			FBSTRING* vr$378 = fb_StrConcat( &TMP$262$3, (void*)vr$375, -1ll, (void*)"\x22", 2ll );
			__builtin_memset( &TMP$263$3, 0, 24ll );
			FBSTRING* vr$382 = fb_StrConcat( &TMP$263$3, (void*)&LDCLINE$1, -1ll, (void*)vr$378, -1ll );
			fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$382, -1ll, 0 );
			void* vr$384 = LISTGETNEXT( (void*)OBJFILE$2 );
			OBJFILE$2 = (FBSTRING*)vr$384;
		}
		goto label$423;
		label$424:;
	}
	int64 vr$385 = FBGETOPTION( 3ll );
	if( vr$385 == 10ll) goto label$426;
	{
		int64 vr$386 = FBGETOPTION( 3ll );
		if( vr$386 == 12ll) goto label$428;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" \x22-(\x22", 6ll, 0 );
		}
		label$428:;
		label$427:;
	}
	label$426:;
	label$425:;
	{
		FBSTRING* LIBFILE$2;
		void* vr$389 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 464ll) );
		LIBFILE$2 = (FBSTRING*)vr$389;
		label$429:;
		if( LIBFILE$2 == (FBSTRING*)0ull) goto label$430;
		{
			FBSTRING TMP$265$3;
			FBSTRING TMP$266$3;
			FBSTRING TMP$267$3;
			__builtin_memset( &TMP$265$3, 0, 24ll );
			FBSTRING* vr$392 = fb_StrConcat( &TMP$265$3, (void*)" \x22", 3ll, (void*)LIBFILE$2, -1ll );
			__builtin_memset( &TMP$266$3, 0, 24ll );
			FBSTRING* vr$395 = fb_StrConcat( &TMP$266$3, (void*)vr$392, -1ll, (void*)"\x22", 2ll );
			__builtin_memset( &TMP$267$3, 0, 24ll );
			FBSTRING* vr$399 = fb_StrConcat( &TMP$267$3, (void*)&LDCLINE$1, -1ll, (void*)vr$395, -1ll );
			fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$399, -1ll, 0 );
			void* vr$401 = LISTGETNEXT( (void*)LIBFILE$2 );
			LIBFILE$2 = (FBSTRING*)vr$401;
		}
		goto label$429;
		label$430:;
	}
	{
		struct $11TSTRSETITEM* I$2;
		void* vr$403 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 792ll) );
		I$2 = (struct $11TSTRSETITEM*)vr$403;
		int64 CHECKDLLNAME$2;
		int64 vr$404 = FBGETOPTION( 0ll );
		CHECKDLLNAME$2 = (int64)-(vr$404 == 2ll);
		label$431:;
		if( I$2 == (struct $11TSTRSETITEM*)0ull) goto label$432;
		{
			int64 TMP$268$3;
			if( CHECKDLLNAME$2 == 0ll) goto label$433;
			int32 vr$409 = fb_StrCompare( (void*)I$2, -1ll, (void*)&DLLNAME$1, -1ll );
			TMP$268$3 = (int64)-((int64)vr$409 != 0ll);
			goto label$1630;
			label$433:;
			TMP$268$3 = -1ll;
			label$1630:;
			if( TMP$268$3 == 0ll) goto label$435;
			{
				int64 TMP$270$4;
				int64 vr$412 = FBGETOPTION( 3ll );
				if( vr$412 != 10ll) goto label$436;
				FBSTRING* vr$415 = fb_LEFT( (FBSTRING*)I$2, 10ll );
				int32 vr$416 = fb_StrCompare( (void*)vr$415, -1ll, (void*)"framework:", 11ll );
				TMP$270$4 = (int64)-((int64)vr$416 == 0ll);
				goto label$1631;
				label$436:;
				TMP$270$4 = 0ll;
				label$1631:;
				if( TMP$270$4 == 0ll) goto label$438;
				{
					FBSTRING TMP$272$5;
					FBSTRING TMP$273$5;
					FBSTRING* vr$421 = fb_StrMid( (FBSTRING*)I$2, 11ll, -1ll );
					__builtin_memset( &TMP$272$5, 0, 24ll );
					FBSTRING* vr$424 = fb_StrConcat( &TMP$272$5, (void*)" -framework ", 13ll, (void*)vr$421, -1ll );
					__builtin_memset( &TMP$273$5, 0, 24ll );
					FBSTRING* vr$428 = fb_StrConcat( &TMP$273$5, (void*)&LDCLINE$1, -1ll, (void*)vr$424, -1ll );
					fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$428, -1ll, 0 );
				}
				goto label$437;
				label$438:;
				{
					FBSTRING TMP$275$5;
					FBSTRING TMP$276$5;
					__builtin_memset( &TMP$275$5, 0, 24ll );
					FBSTRING* vr$434 = fb_StrConcat( &TMP$275$5, (void*)" -l", 4ll, (void*)I$2, -1ll );
					__builtin_memset( &TMP$276$5, 0, 24ll );
					FBSTRING* vr$438 = fb_StrConcat( &TMP$276$5, (void*)&LDCLINE$1, -1ll, (void*)vr$434, -1ll );
					fb_StrAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$438, -1ll, 0 );
				}
				label$437:;
			}
			label$435:;
			label$434:;
			void* vr$440 = LISTGETNEXT( (void*)I$2 );
			I$2 = (struct $11TSTRSETITEM*)vr$440;
		}
		goto label$431;
		label$432:;
	}
	int64 vr$441 = FBGETOPTION( 3ll );
	if( vr$441 == 10ll) goto label$440;
	{
		int64 vr$442 = FBGETOPTION( 3ll );
		if( vr$442 == 12ll) goto label$442;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" \x22-)\x22", 6ll, 0 );
		}
		goto label$441;
		label$442:;
		{
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" -lfb", 6ll, 0 );
		}
		label$441:;
	}
	label$440:;
	label$439:;
	{
		uint64 TMP$279$2;
		int64 vr$445 = FBGETOPTION( 3ll );
		TMP$279$2 = (uint64)vr$445;
		goto label$444;
		label$445:;
		{
			int64 vr$446 = FBGETOPTION( 38ll );
			if( vr$446 == 0ll) goto label$447;
			{
				FBSTRING* vr$447 = HFINDLIB( (char*)"crtendS.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$447, -1ll, 0 );
			}
			goto label$446;
			label$447:;
			{
				FBSTRING* vr$449 = HFINDLIB( (char*)"crtend.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$449, -1ll, 0 );
			}
			label$446:;
			int64 vr$451 = FBGETOPTION( 3ll );
			if( vr$451 == 9ll) goto label$449;
			{
				FBSTRING* vr$452 = HFINDLIB( (char*)"crtn.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$452, -1ll, 0 );
			}
			label$449:;
			label$448:;
		}
		goto label$443;
		label$450:;
		{
			int64 vr$454 = FBGETOPTION( 0ll );
			if( vr$454 != 0ll) goto label$452;
			{
				FBSTRING* vr$455 = HFINDLIB( (char*)"crtend_android.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$455, -1ll, 0 );
			}
			goto label$451;
			label$452:;
			{
				FBSTRING* vr$457 = HFINDLIB( (char*)"crtend_so.o" );
				fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$457, -1ll, 0 );
			}
			label$451:;
		}
		goto label$443;
		label$453:;
		{
			FBSTRING* vr$459 = HFINDLIB( (char*)"crtend.o" );
			fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)vr$459, -1ll, 0 );
		}
		goto label$443;
		label$444:;
		static const void* tmp$876[12ll] = {
			&&label$453,
			&&label$443,
			&&label$445,
			&&label$450,
			&&label$443,
			&&label$443,
			&&label$445,
			&&label$445,
			&&label$445,
			&&label$445,
			&&label$443,
			&&label$445,
		};
		if( TMP$279$2 > 11ull ) goto label$443;
		goto *tmp$876[TMP$279$2 - 0ull];
		label$443:;
	}
	{
		uint64 TMP$285$2;
		int64 vr$461 = FBGETOPTION( 3ll );
		TMP$285$2 = (uint64)vr$461;
		goto label$455;
		label$456:;
		{
			int64 TMP$286$3;
			int32 OUTTYPE$3;
			int64 vr$462 = FBGETOPTION( 0ll );
			OUTTYPE$3 = (int32)vr$462;
			if( (int64)OUTTYPE$3 == 0ll) goto label$457;
			TMP$286$3 = (int64)-((int64)OUTTYPE$3 == 2ll);
			goto label$1632;
			label$457:;
			TMP$286$3 = -1ll;
			label$1632:;
			if( TMP$286$3 == 0ll) goto label$459;
			{
				int64 TMP$287$4;
				int64 TMP$288$4;
				int64 TMP$289$4;
				int32 CPUFAMILY$4;
				int64 vr$467 = FBGETCPUFAMILY(  );
				CPUFAMILY$4 = (int32)vr$467;
				if( (int64)CPUFAMILY$4 == 1ll) goto label$460;
				TMP$287$4 = (int64)-((int64)CPUFAMILY$4 == 3ll);
				goto label$1633;
				label$460:;
				TMP$287$4 = -1ll;
				label$1633:;
				if( TMP$287$4 != 0ll) goto label$461;
				TMP$288$4 = (int64)-((int64)CPUFAMILY$4 == 5ll);
				goto label$1634;
				label$461:;
				TMP$288$4 = -1ll;
				label$1634:;
				if( TMP$288$4 != 0ll) goto label$462;
				TMP$289$4 = (int64)-((int64)CPUFAMILY$4 == 6ll);
				goto label$1635;
				label$462:;
				TMP$289$4 = -1ll;
				label$1635:;
				if( TMP$289$4 == 0ll) goto label$464;
				{
					fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" --eh-frame-hdr", 16ll, 0 );
				}
				label$464:;
				label$463:;
			}
			label$459:;
			label$458:;
		}
		goto label$454;
		label$455:;
		static const void* tmp$877[10ll] = {
			&&label$456,
			&&label$454,
			&&label$454,
			&&label$454,
			&&label$456,
			&&label$456,
			&&label$456,
			&&label$456,
			&&label$454,
			&&label$456,
		};
		if( (TMP$285$2 - 2ull) > 9ull ) goto label$454;
		goto *tmp$877[TMP$285$2 - 2ull];
		label$454:;
	}
	fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)" ", 2ll, 0 );
	fb_StrConcatAssign( (void*)&LDCLINE$1, -1ll, (void*)((uint8*)&FBC$ + 2048ll), -1ll, 0 );
	$7FBCTOOL LD$1;
	LD$1 = 3ll;
	int64 vr$480 = FBGETOPTION( 3ll );
	if( vr$480 != 12ll) goto label$466;
	{
		LD$1 = 14ll;
	}
	label$466:;
	label$465:;
	int64 vr$482 = FBCRUNBIN( (char*)"linking", LD$1, &LDCLINE$1 );
	if( vr$482 != 0ll) goto label$468;
	{
		fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
		fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
		fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
		goto label$239;
	}
	label$468:;
	label$467:;
	{
		uint64 TMP$292$2;
		int64 vr$486 = FBGETOPTION( 3ll );
		TMP$292$2 = (uint64)vr$486;
		goto label$470;
		label$471:;
		{
			int64 F$3;
			int32 vr$487 = fb_FileFree(  );
			F$3 = (int64)vr$487;
			FBSTRING* vr$491 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 968ll) );
			int32 vr$492 = fb_FileOpen( (FBSTRING*)vr$491, 0u, 3u, 0u, (int32)F$3, 0 );
			if( (int64)vr$492 == 0ll) goto label$473;
			{
				fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
				fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
				fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
				goto label$239;
			}
			label$473:;
			label$472:;
			int32 VALUE$3;
			int64 vr$497 = FBGETOPTION( 39ll );
			VALUE$3 = (int32)vr$497;
			int32 vr$501 = fb_FilePutLarge( (int32)F$3, 533ll, (void*)&VALUE$3, 4ull );
			if( (int64)vr$501 == 0ll) goto label$474;
			void* vr$503 = fb_ErrorThrowAt( 1471, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
			goto *vr$503;
			label$474:;
			int32 vr$505 = fb_FileClose( (int32)F$3 );
			if( (int64)vr$505 == 0ll) goto label$475;
			void* vr$507 = fb_ErrorThrowAt( 1473, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
			goto *vr$507;
			label$475:;
		}
		goto label$469;
		label$476:;
		{
			int64 vr$508 = FBGETOPTION( 0ll );
			if( vr$508 != 2ll) goto label$478;
			{
				int64 vr$511 = MAKEIMPLIB( &DLLNAME$1, &DEFFILE$1 );
				if( vr$511 != 0ll) goto label$480;
				{
					fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
					fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
					fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
					goto label$239;
				}
				label$480:;
				label$479:;
			}
			label$478:;
			label$477:;
		}
		goto label$469;
		label$481:;
		{
			FBSTRING TMP$304$3;
			FBSTRING TMP$309$3;
			FBSTRING TMP$310$3;
			FBSTRING CXBEPATH$3;
			__builtin_memset( &CXBEPATH$3, 0, 24ll );
			FBSTRING CXBECLINE$3;
			__builtin_memset( &CXBECLINE$3, 0, 24ll );
			int64 RES$3;
			int64 vr$518 = fb_StrLen( (void*)((uint8*)&FBC$ + 2615ll), 129ll );
			if( vr$518 != 0ll) goto label$483;
			{
				FBSTRING TMP$293$4;
				__builtin_memset( &TMP$293$4, 0, 24ll );
				fb_StrAssign( (void*)&TMP$293$4, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
				FBSTRING* vr$523 = HSTRIPEXT( &TMP$293$4 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$293$4, -1ll, 0 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 2615ll), 129ll, (void*)vr$523, -1ll, 0 );
				fb_StrDelete( (FBSTRING*)&TMP$293$4 );
			}
			label$483:;
			label$482:;
			fb_StrAssign( (void*)&CXBECLINE$3, -1ll, (void*)"-TITLE:\x22", 9ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)((uint8*)&FBC$ + 2615ll), 129ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)"\x22 ", 3ll, 0 );
			int64 vr$532 = FBGETOPTION( 14ll );
			if( vr$532 == 0ll) goto label$485;
			{
				FBSTRING TMP$299$4;
				fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)"-DUMPINFO:\x22", 12ll, 0 );
				__builtin_memset( &TMP$299$4, 0, 24ll );
				fb_StrAssign( (void*)&TMP$299$4, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
				FBSTRING* vr$538 = HSTRIPEXT( &TMP$299$4 );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$299$4, -1ll, 0 );
				fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)vr$538, -1ll, 0 );
				fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)".cxbe\x22", 7ll, 0 );
				fb_StrDelete( (FBSTRING*)&TMP$299$4 );
			}
			label$485:;
			label$484:;
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)" -OUT:\x22", 8ll, 0 );
			__builtin_memset( &TMP$304$3, 0, 24ll );
			fb_StrAssign( (void*)&TMP$304$3, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
			FBSTRING* vr$549 = HSTRIPEXT( &TMP$304$3 );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)&TMP$304$3, -1ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)vr$549, -1ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)".xbe", 5ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)"\x22", 2ll, 0 );
			fb_StrDelete( (FBSTRING*)&TMP$304$3 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)" \x22", 3ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)((uint8*)&FBC$ + 968ll), 261ll, 0 );
			fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)"\x22", 2ll, 0 );
			if( *(int64*)((uint8*)&FBC$ + 112ll) != 0ll) goto label$487;
			{
				fb_StrConcatAssign( (void*)&CXBECLINE$3, -1ll, (void*)" >nul", 6ll, 0 );
			}
			label$487:;
			label$486:;
			if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$489;
			{
				FBSTRING* vr$561 = fb_StrAllocTempDescZEx( (char*)"cxbe: ", 6ll );
				fb_PrintString( 0, (FBSTRING*)vr$561, 2 );
				fb_PrintString( 0, (FBSTRING*)&CXBECLINE$3, 1 );
			}
			label$489:;
			label$488:;
			FBCFINDBIN( 10ll, &CXBEPATH$3 );
			__builtin_memset( &TMP$309$3, 0, 24ll );
			FBSTRING* vr$568 = fb_StrConcat( &TMP$309$3, (void*)&CXBEPATH$3, -1ll, (void*)" ", 2ll );
			__builtin_memset( &TMP$310$3, 0, 24ll );
			FBSTRING* vr$571 = fb_StrConcat( &TMP$310$3, (void*)vr$568, -1ll, (void*)&CXBECLINE$3, -1ll );
			int32 vr$572 = fb_Shell( (FBSTRING*)vr$571 );
			RES$3 = (int64)vr$572;
			if( RES$3 == 0ll) goto label$491;
			{
				if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$493;
				{
					FBSTRING TMP$312$5;
					FBSTRING* vr$574 = fb_LongintToStr( RES$3 );
					__builtin_memset( &TMP$312$5, 0, 24ll );
					FBSTRING* vr$577 = fb_StrConcat( &TMP$312$5, (void*)"cxbe failed: exit code ", 24ll, (void*)vr$574, -1ll );
					fb_PrintString( 0, (FBSTRING*)vr$577, 1 );
				}
				label$493:;
				label$492:;
				fb_StrDelete( (FBSTRING*)&CXBECLINE$3 );
				fb_StrDelete( (FBSTRING*)&CXBEPATH$3 );
				fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
				fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
				fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
				goto label$239;
			}
			label$491:;
			label$490:;
			FBSTRING* vr$584 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 968ll) );
			fb_FileKill( (FBSTRING*)vr$584 );
			fb_StrDelete( (FBSTRING*)&CXBECLINE$3 );
			fb_StrDelete( (FBSTRING*)&CXBEPATH$3 );
		}
		goto label$469;
		label$470:;
		static const void* tmp$878[6ll] = {
			&&label$476,
			&&label$476,
			&&label$469,
			&&label$469,
			&&label$471,
			&&label$481,
		};
		if( TMP$292$2 > 5ull ) goto label$469;
		goto *tmp$878[TMP$292$2 - 0ull];
		label$469:;
	}
	fb$result$1 = -1ll;
	fb_StrDelete( (FBSTRING*)&DEFFILE$1 );
	fb_StrDelete( (FBSTRING*)&DLLNAME$1 );
	fb_StrDelete( (FBSTRING*)&LDCLINE$1 );
	label$239:;
	return fb$result$1;
}

static void HREADOBJINFO( void )
{
	label$494:;
	FBSTRING DAT$1;
	__builtin_memset( &DAT$1, 0, 24ll );
	int64 LANG$1;
	label$496:;
	{
		{
			uint64 TMP$313$3;
			int64 vr$2 = OBJINFOREADNEXT( &DAT$1 );
			TMP$313$3 = (uint64)vr$2;
			goto label$500;
			label$501:;
			{
				STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), &DAT$1, 0ll );
			}
			goto label$499;
			label$502:;
			{
				STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll), &DAT$1, 0ll );
			}
			goto label$499;
			label$503:;
			{
				if( *(int64*)((uint8*)&FBC$ + 4096ll) != 0ll) goto label$505;
				{
					char* vr$7 = OBJINFOGETFILENAME(  );
					ERRREPORTWARNEX( 20ll, (char*)vr$7, -1ll, 1ll, (char*)0ull );
					*(int64*)((uint8*)&FBC$ + 4096ll) = -1ll;
					FBSETOPTION( 36ll, -1ll );
				}
				label$505:;
				label$504:;
			}
			goto label$499;
			label$506:;
			{
				FBSETOPTION( 37ll, -1ll );
			}
			goto label$499;
			label$507:;
			{
				$7FB_LANG vr$8 = FBGETLANGID( (char*)*(char**)&DAT$1 );
				LANG$1 = vr$8;
				if( LANG$1 != -1ll) goto label$509;
				{
					LANG$1 = 0ll;
				}
				label$509:;
				label$508:;
				if( LANG$1 == *(int64*)((uint8*)&FBC$ + 4088ll)) goto label$511;
				{
					char* vr$9 = OBJINFOGETFILENAME(  );
					ERRREPORTWARNEX( 21ll, (char*)vr$9, -1ll, 1ll, (char*)0ull );
					*($7FB_LANG*)((uint8*)&FBC$ + 4088ll) = LANG$1;
					FBSETOPTION( 10ll, LANG$1 );
				}
				label$511:;
				label$510:;
			}
			goto label$499;
			label$512:;
			{
				goto label$497;
			}
			goto label$499;
			label$500:;
			static const void* tmp$879[5ll] = {
				&&label$501,
				&&label$502,
				&&label$503,
				&&label$506,
				&&label$507,
			};
			if( TMP$313$3 > 4ull ) goto label$512;
			goto *tmp$879[TMP$313$3 - 0ull];
			label$499:;
		}
	}
	label$498:;
	goto label$496;
	label$497:;
	OBJINFOREADEND(  );
	fb_StrDelete( (FBSTRING*)&DAT$1 );
	label$495:;
}

static void HCOLLECTOBJINFO( void )
{
	label$513:;
	FBSTRING* S$1;
	struct $11TSTRSETITEM* I$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
	S$1 = (FBSTRING*)vr$1;
	label$515:;
	if( S$1 == (FBSTRING*)0ull) goto label$516;
	{
		OBJINFOREADOBJ( S$1 );
		HREADOBJINFO(  );
		void* vr$2 = LISTGETNEXT( (void*)S$1 );
		S$1 = (FBSTRING*)vr$2;
	}
	goto label$515;
	label$516:;
	void* vr$4 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 792ll) );
	I$1 = (struct $11TSTRSETITEM*)vr$4;
	label$517:;
	if( I$1 == (struct $11TSTRSETITEM*)0ull) goto label$518;
	{
		if( *(int64*)((uint8*)I$1 + 24ll) != 0ll) goto label$520;
		{
			OBJINFOREADLIB( (FBSTRING*)I$1, (struct $5TLIST*)((uint8*)&FBC$ + 880ll) );
			HREADOBJINFO(  );
		}
		label$520:;
		label$519:;
		void* vr$9 = LISTGETNEXT( (void*)I$1 );
		I$1 = (struct $11TSTRSETITEM*)vr$9;
	}
	goto label$517;
	label$518:;
	void* vr$11 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 464ll) );
	S$1 = (FBSTRING*)vr$11;
	label$521:;
	if( S$1 == (FBSTRING*)0ull) goto label$522;
	{
		OBJINFOREADLIBFILE( S$1 );
		HREADOBJINFO(  );
		void* vr$12 = LISTGETNEXT( (void*)S$1 );
		S$1 = (FBSTRING*)vr$12;
	}
	goto label$521;
	label$522:;
	label$514:;
}

static void HFATALINVALIDOPTION( FBSTRING* ARG$1, int64 IS_SOURCE$1 )
{
	FBSTRING TMP$314$1;
	FBSTRING TMP$315$1;
	FBSTRING TMP$316$1;
	int64 TMP$317$1;
	label$523:;
	if( IS_SOURCE$1 == 0ll) goto label$525;
	TMP$317$1 = 0ll;
	goto label$1636;
	label$525:;
	TMP$317$1 = -1ll;
	label$1636:;
	__builtin_memset( &TMP$316$1, 0, 24ll );
	__builtin_memset( &TMP$314$1, 0, 24ll );
	FBSTRING* vr$3 = fb_StrConcat( &TMP$314$1, (void*)"\x22", 2ll, (void*)ARG$1, -1ll );
	__builtin_memset( &TMP$315$1, 0, 24ll );
	FBSTRING* vr$6 = fb_StrConcat( &TMP$315$1, (void*)vr$3, -1ll, (void*)"\x22", 2ll );
	fb_StrAssign( (void*)&TMP$316$1, -1ll, (void*)vr$6, -1ll, 0 );
	ERRREPORTEX( 81ll, (char*)*(char**)&TMP$316$1, TMP$317$1, 1ll, (char*)0ull );
	fb_StrDelete( (FBSTRING*)&TMP$316$1 );
	FBCEND( 1ll );
	label$524:;
}

static void HCHECKWAITINGOBJFILE( void )
{
	label$526:;
	int64 vr$1 = fb_StrLen( (void*)((uint8*)&FBC$ + 16ll), -1ll );
	if( vr$1 <= 0ll) goto label$529;
	{
		FBSTRING TMP$318$2;
		FBSTRING TMP$319$2;
		__builtin_memset( &TMP$319$2, 0, 24ll );
		__builtin_memset( &TMP$318$2, 0, 24ll );
		FBSTRING* vr$6 = fb_StrConcat( &TMP$318$2, (void*)"-o ", 4ll, (void*)((uint8*)&FBC$ + 16ll), -1ll );
		fb_StrAssign( (void*)&TMP$319$2, -1ll, (void*)vr$6, -1ll, 0 );
		ERRREPORTEX( 292ll, (char*)*(char**)&TMP$319$2, -1ll, 1ll, (char*)0ull );
		fb_StrDelete( (FBSTRING*)&TMP$319$2 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 16ll), -1ll, (void*)"", 1ll, 0 );
	}
	label$529:;
	label$528:;
	label$527:;
}

static void HSETIOFILE( struct $9FBCIOFILE* MODULE$1, FBSTRING* SRCFILE$1, int64 IS_RC$1 )
{
	label$530:;
	fb_StrAssign( (void*)MODULE$1, -1ll, (void*)SRCFILE$1, -1ll, 0 );
	int64 vr$3 = fb_StrLen( (void*)((uint8*)&FBC$ + 16ll), -1ll );
	if( vr$3 != 0ll) goto label$533;
	{
		*(int64*)((uint8*)MODULE$1 + 32ll) = 0ll;
		if( IS_RC$1 == 0ll) goto label$535;
		{
			FBSTRING TMP$321$3;
			__builtin_memset( &TMP$321$3, 0, 24ll );
			FBSTRING* vr$7 = fb_StrConcat( &TMP$321$3, (void*)SRCFILE$1, -1ll, (void*)".o", 3ll );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 16ll), -1ll, (void*)vr$7, -1ll, 0 );
		}
		goto label$534;
		label$535:;
		{
			FBSTRING TMP$322$3;
			FBSTRING* vr$9 = HSTRIPEXT( SRCFILE$1 );
			__builtin_memset( &TMP$322$3, 0, 24ll );
			FBSTRING* vr$12 = fb_StrConcat( &TMP$322$3, (void*)vr$9, -1ll, (void*)".o", 3ll );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 16ll), -1ll, (void*)vr$12, -1ll, 0 );
		}
		label$534:;
		*(struct $9FBCIOFILE**)((uint8*)&FBC$ + 8ll) = MODULE$1;
	}
	goto label$532;
	label$533:;
	{
		*(int64*)((uint8*)MODULE$1 + 32ll) = -1ll;
	}
	label$532:;
	FBSTRING* vr$16 = FBCADDOBJ( (FBSTRING*)((uint8*)&FBC$ + 16ll) );
	*(FBSTRING**)((uint8*)MODULE$1 + 24ll) = vr$16;
	fb_StrAssign( (void*)((uint8*)&FBC$ + 16ll), -1ll, (void*)"", 1ll, 0 );
	label$531:;
}

static void HADDBAS( FBSTRING* BASFILE$1 )
{
	label$536:;
	void* vr$1 = LISTNEWNODE( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
	HSETIOFILE( (struct $9FBCIOFILE*)vr$1, BASFILE$1, 0ll );
	label$537:;
}

static void HPARSEGNUTRIPLET( FBSTRING* ARG$1, int64 SEPARATOR$1, int64* OS$1, int64* CPUTYPE$1 )
{
	label$538:;
	FBSTRING ARCH$1;
	__builtin_memset( &ARCH$1, 0, 24ll );
	{
		int64 I$2;
		I$2 = 0ll;
		label$543:;
		{
			FBSTRING* vr$2 = fb_StrAllocTempDescZ( (char*)*(char**)((int64)(struct $11FBGNUOSINFO*)GNUOSMAP$ + (I$2 << (4ll & 63ll))) );
			int64 vr$3 = fb_StrInstr( 1ll, (FBSTRING*)ARG$1, (FBSTRING*)vr$2 );
			if( vr$3 <= 0ll) goto label$545;
			{
				*OS$1 = *(int64*)(((int64)(struct $11FBGNUOSINFO*)GNUOSMAP$ + (I$2 << (4ll & 63ll))) + 8ll);
				goto label$542;
			}
			label$545:;
			label$544:;
		}
		label$541:;
		I$2 = I$2 + 1ll;
		label$540:;
		if( I$2 <= 12ll) goto label$543;
		label$542:;
	}
	if( SEPARATOR$1 <= 0ll) goto label$547;
	{
		FBSTRING* vr$8 = fb_LEFT( (FBSTRING*)ARG$1, SEPARATOR$1 + -1ll );
		fb_StrAssign( (void*)&ARCH$1, -1ll, (void*)vr$8, -1ll, 0 );
		{
			int64 I$3;
			I$3 = 0ll;
			label$551:;
			{
				int32 vr$12 = fb_StrCompare( (void*)&ARCH$1, -1ll, *(void**)((int64)(struct $13FBGNUARCHINFO*)GNUARCHMAP$ + (I$3 << (4ll & 63ll))), 0ll );
				if( (int64)vr$12 != 0ll) goto label$553;
				{
					*CPUTYPE$1 = *(int64*)(((int64)(struct $13FBGNUARCHINFO*)GNUARCHMAP$ + (I$3 << (4ll & 63ll))) + 8ll);
					goto label$550;
				}
				label$553:;
				label$552:;
			}
			label$549:;
			I$3 = I$3 + 1ll;
			label$548:;
			if( I$3 <= 19ll) goto label$551;
			label$550:;
		}
	}
	label$547:;
	label$546:;
	fb_StrDelete( (FBSTRING*)&ARCH$1 );
	label$539:;
}

static void HPARSETARGETARG( FBSTRING* ARG$1, int64* OS$1, int64* CPUTYPE$1, int64* IS_GNU_TRIPLET$1 )
{
	label$562:;
	*OS$1 = -1ll;
	*CPUTYPE$1 = -1ll;
	*IS_GNU_TRIPLET$1 = 0ll;
	FBSTRING LCASEARG$1;
	FBSTRING* vr$3 = fb_StrLcase2( (FBSTRING*)ARG$1, 0 );
	fb_StrInit( (void*)&LCASEARG$1, -1ll, (void*)vr$3, -1ll, 0 );
	{
		int64 I$2;
		I$2 = 0ll;
		label$567:;
		{
			int32 vr$7 = fb_StrCompare( (void*)&LCASEARG$1, -1ll, *(void**)((int64)(struct $12FBOSARCHINFO*)FBOSARCHMAP$ + (I$2 * 24ll)), 0ll );
			if( (int64)vr$7 != 0ll) goto label$569;
			{
				*OS$1 = *(int64*)(((int64)(struct $12FBOSARCHINFO*)FBOSARCHMAP$ + (I$2 * 24ll)) + 8ll);
				*CPUTYPE$1 = *(int64*)(((int64)(struct $12FBOSARCHINFO*)FBOSARCHMAP$ + (I$2 * 24ll)) + 16ll);
				fb_StrDelete( (FBSTRING*)&LCASEARG$1 );
				goto label$563;
			}
			label$569:;
			label$568:;
		}
		label$565:;
		I$2 = I$2 + 1ll;
		label$564:;
		if( I$2 <= 12ll) goto label$567;
		label$566:;
	}
	int64 SEPARATOR$1;
	FBSTRING* vr$15 = fb_StrAllocTempDescZEx( (char*)"-", 1ll );
	int64 vr$16 = fb_StrInstr( 1ll, (FBSTRING*)ARG$1, (FBSTRING*)vr$15 );
	SEPARATOR$1 = vr$16;
	if( SEPARATOR$1 <= 0ll) goto label$571;
	{
		FBSTRING TMP$363$2;
		FBSTRING TMP$364$2;
		__builtin_memset( &TMP$363$2, 0, 24ll );
		FBSTRING* vr$20 = fb_LEFT( (FBSTRING*)&LCASEARG$1, SEPARATOR$1 + -1ll );
		fb_StrAssign( (void*)&TMP$363$2, -1ll, (void*)vr$20, -1ll, 0 );
		int64 vr$23 = FBIDENTIFYOS( &TMP$363$2 );
		*OS$1 = vr$23;
		fb_StrDelete( (FBSTRING*)&TMP$363$2 );
		__builtin_memset( &TMP$364$2, 0, 24ll );
		int64 vr$28 = fb_StrLen( (void*)&LCASEARG$1, -1ll );
		FBSTRING* vr$31 = fb_RIGHT( (FBSTRING*)&LCASEARG$1, vr$28 - SEPARATOR$1 );
		fb_StrAssign( (void*)&TMP$364$2, -1ll, (void*)vr$31, -1ll, 0 );
		int64 vr$35 = FBDEFAULTCPUTYPEFROMCPUFAMILYID( *OS$1, &TMP$364$2 );
		*CPUTYPE$1 = vr$35;
		fb_StrDelete( (FBSTRING*)&TMP$364$2 );
	}
	label$571:;
	label$570:;
	if( ((int64)-(*OS$1 < 0ll) & (int64)-(*CPUTYPE$1 < 0ll)) == 0ll) goto label$573;
	{
		HPARSEGNUTRIPLET( ARG$1, SEPARATOR$1, OS$1, CPUTYPE$1 );
		*IS_GNU_TRIPLET$1 = -1ll;
	}
	label$573:;
	label$572:;
	fb_StrDelete( (FBSTRING*)&LCASEARG$1 );
	label$563:;
}

static void HANDLEOPT( int64 OPTID$1, FBSTRING* ARG$1, int64 IS_SOURCE$1 )
{
	label$574:;
	{
		uint64 TMP$367$2;
		TMP$367$2 = (uint64)OPTID$1;
		goto label$577;
		label$578:;
		{
			FBCADDOBJ( ARG$1 );
		}
		goto label$576;
		label$579:;
		{
			int32 vr$0 = fb_StrCompare( (void*)ARG$1, -1ll, (void*)"native", 7ll );
			*(int64*)((uint8*)&FBC$ + 56ll) = (int64)-((int64)vr$0 == 0ll);
			int64 vr$3 = FBIDENTIFYFBCARCH( ARG$1 );
			*(int64*)((uint8*)&FBC$ + 48ll) = vr$3;
			if( *(int64*)((uint8*)&FBC$ + 48ll) >= 0ll) goto label$581;
			{
				FBSTRING TMP$370$4;
				FBSTRING TMP$371$4;
				__builtin_memset( &TMP$371$4, 0, 24ll );
				__builtin_memset( &TMP$370$4, 0, 24ll );
				FBSTRING* vr$7 = fb_StrConcat( &TMP$370$4, (void*)"-arch ", 7ll, (void*)ARG$1, -1ll );
				fb_StrAssign( (void*)&TMP$371$4, -1ll, (void*)vr$7, -1ll, 0 );
				HFATALINVALIDOPTION( &TMP$371$4, IS_SOURCE$1 );
				fb_StrDelete( (FBSTRING*)&TMP$371$4 );
			}
			label$581:;
			label$580:;
		}
		goto label$576;
		label$582:;
		{
			{
				FBSTRING TMP$372$4;
				fb_StrInit( (void*)&TMP$372$4, -1ll, (void*)ARG$1, -1ll, 0 );
				int32 vr$13 = fb_StrCompare( (void*)&TMP$372$4, -1ll, (void*)"att", 4ll );
				if( (int64)vr$13 != 0ll) goto label$584;
				label$585:;
				{
					*(int64*)((uint8*)&FBC$ + 64ll) = 1ll;
				}
				goto label$583;
				label$584:;
				int32 vr$16 = fb_StrCompare( (void*)&TMP$372$4, -1ll, (void*)"intel", 6ll );
				if( (int64)vr$16 != 0ll) goto label$586;
				label$587:;
				{
					*(int64*)((uint8*)&FBC$ + 64ll) = 0ll;
				}
				goto label$583;
				label$586:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$588:;
				label$583:;
				fb_StrDelete( (FBSTRING*)&TMP$372$4 );
			}
		}
		goto label$576;
		label$589:;
		{
			HADDBAS( ARG$1 );
		}
		goto label$576;
		label$590:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 3820ll), 261ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$591:;
		{
			FBSETOPTION( 0ll, 3ll );
			*(int64*)((uint8*)&FBC$ + 104ll) = -1ll;
		}
		goto label$576;
		label$592:;
		{
			*(int64*)((uint8*)&FBC$ + 104ll) = -1ll;
		}
		goto label$576;
		label$593:;
		{
			FBADDPREDEFINE( ARG$1 );
		}
		goto label$576;
		label$594:;
		{
			FBSETOPTION( 0ll, 2ll );
		}
		goto label$576;
		label$595:;
		{
			FBSETOPTION( 16ll, -1ll );
			FBSETOPTION( 21ll, -1ll );
		}
		goto label$576;
		label$596:;
		{
			FBSETOPTION( 22ll, -1ll );
		}
		goto label$576;
		label$597:;
		{
			FBSETOPTION( 23ll, -1ll );
		}
		goto label$576;
		label$598:;
		{
			FBSETOPTION( 15ll, -1ll );
		}
		goto label$576;
		label$599:;
		{
			FBSETOPTION( 13ll, -1ll );
		}
		goto label$576;
		label$600:;
		{
			FBSETOPTION( 14ll, -1ll );
		}
		goto label$576;
		label$601:;
		{
			FBSETOPTION( 19ll, -1ll );
		}
		goto label$576;
		label$602:;
		{
			FBSETOPTION( 20ll, -1ll );
		}
		goto label$576;
		label$603:;
		{
			FBSETOPTION( 21ll, -1ll );
		}
		goto label$576;
		label$604:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 1490ll), 129ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$605:;
		{
			FBSETOPTION( 16ll, -1ll );
			FBSETOPTION( 17ll, -1ll );
			FBSETOPTION( 21ll, -1ll );
		}
		goto label$576;
		label$606:;
		{
			FBSETOPTION( 16ll, -1ll );
			FBSETOPTION( 17ll, -1ll );
			FBSETOPTION( 18ll, -1ll );
			FBSETOPTION( 19ll, -1ll );
			FBSETOPTION( 22ll, -1ll );
			FBSETOPTION( 23ll, -1ll );
			FBSETOPTION( 20ll, -1ll );
			FBSETOPTION( 21ll, -1ll );
		}
		goto label$576;
		label$607:;
		{
			FBSETOPTION( 34ll, -1ll );
		}
		goto label$576;
		label$608:;
		{
			FBSETOPTION( 37ll, -1ll );
		}
		goto label$576;
		label$609:;
		{
			int64 VALUE$3;
			$7FB_LANG vr$22 = FBGETLANGID( (char*)*(char**)ARG$1 );
			VALUE$3 = vr$22;
			if( VALUE$3 != -1ll) goto label$611;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$611:;
			label$610:;
			int64 vr$23 = FBGETOPTION( 11ll );
			if( (IS_SOURCE$1 & vr$23) == 0ll) goto label$613;
			{
				ERRREPORTWARN( 30ll, (char*)0ull, 1ll, (char*)0ull );
			}
			goto label$612;
			label$613:;
			{
				FBSETOPTION( 10ll, VALUE$3 );
				FBSETOPTION( 11ll, -1ll );
				*($7FB_LANG*)((uint8*)&FBC$ + 4088ll) = VALUE$3;
				if( IS_SOURCE$1 == 0ll) goto label$615;
				{
					FBSETOPTION( 12ll, VALUE$3 );
				}
				label$615:;
				label$614:;
			}
			label$612:;
		}
		goto label$576;
		label$616:;
		{
			int64 VALUE$3;
			{
				FBSTRING TMP$375$4;
				FBSTRING* vr$25 = fb_StrUcase2( (FBSTRING*)ARG$1, 0 );
				fb_StrInit( (void*)&TMP$375$4, -1ll, (void*)vr$25, -1ll, 0 );
				int32 vr$28 = fb_StrCompare( (void*)&TMP$375$4, -1ll, (void*)"PRECISE", 8ll );
				if( (int64)vr$28 != 0ll) goto label$618;
				label$619:;
				{
					VALUE$3 = 0ll;
				}
				goto label$617;
				label$618:;
				int32 vr$31 = fb_StrCompare( (void*)&TMP$375$4, -1ll, (void*)"FAST", 5ll );
				if( (int64)vr$31 != 0ll) goto label$620;
				label$621:;
				{
					VALUE$3 = 1ll;
				}
				goto label$617;
				label$620:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$622:;
				label$617:;
				fb_StrDelete( (FBSTRING*)&TMP$375$4 );
			}
			FBSETOPTION( 6ll, VALUE$3 );
		}
		goto label$576;
		label$623:;
		{
			int64 VALUE$3;
			{
				FBSTRING TMP$378$4;
				FBSTRING* vr$34 = fb_StrUcase2( (FBSTRING*)ARG$1, 0 );
				fb_StrInit( (void*)&TMP$378$4, -1ll, (void*)vr$34, -1ll, 0 );
				int32 vr$37 = fb_StrCompare( (void*)&TMP$378$4, -1ll, (void*)"X87", 4ll );
				if( (int64)vr$37 == 0ll) goto label$626;
				label$627:;
				int32 vr$40 = fb_StrCompare( (void*)&TMP$378$4, -1ll, (void*)"FPU", 4ll );
				if( (int64)vr$40 != 0ll) goto label$625;
				label$626:;
				{
					VALUE$3 = 0ll;
				}
				goto label$624;
				label$625:;
				int32 vr$43 = fb_StrCompare( (void*)&TMP$378$4, -1ll, (void*)"SSE", 4ll );
				if( (int64)vr$43 != 0ll) goto label$628;
				label$629:;
				{
					VALUE$3 = 1ll;
				}
				goto label$624;
				label$628:;
				int32 vr$46 = fb_StrCompare( (void*)&TMP$378$4, -1ll, (void*)"NEON", 5ll );
				if( (int64)vr$46 != 0ll) goto label$630;
				label$631:;
				{
					VALUE$3 = 2ll;
				}
				goto label$624;
				label$630:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$632:;
				label$624:;
				fb_StrDelete( (FBSTRING*)&TMP$378$4 );
			}
			FBSETOPTION( 5ll, VALUE$3 );
		}
		goto label$576;
		label$633:;
		{
			FBSETOPTION( 13ll, -1ll );
			FBSETOPTION( 14ll, -1ll );
			FBSETOPTION( 15ll, -1ll );
		}
		goto label$576;
		label$634:;
		{
			{
				FBSTRING TMP$383$4;
				FBSTRING* vr$49 = fb_StrLcase2( (FBSTRING*)ARG$1, 0 );
				fb_StrInit( (void*)&TMP$383$4, -1ll, (void*)vr$49, -1ll, 0 );
				int32 vr$52 = fb_StrCompare( (void*)&TMP$383$4, -1ll, (void*)"gas", 4ll );
				if( (int64)vr$52 != 0ll) goto label$636;
				label$637:;
				{
					*(int64*)((uint8*)&FBC$ + 40ll) = 0ll;
				}
				goto label$635;
				label$636:;
				int32 vr$55 = fb_StrCompare( (void*)&TMP$383$4, -1ll, (void*)"gcc", 4ll );
				if( (int64)vr$55 != 0ll) goto label$638;
				label$639:;
				{
					*(int64*)((uint8*)&FBC$ + 40ll) = 1ll;
				}
				goto label$635;
				label$638:;
				int32 vr$58 = fb_StrCompare( (void*)&TMP$383$4, -1ll, (void*)"clang", 6ll );
				if( (int64)vr$58 != 0ll) goto label$640;
				label$641:;
				{
					*(int64*)((uint8*)&FBC$ + 40ll) = 2ll;
				}
				goto label$635;
				label$640:;
				int32 vr$61 = fb_StrCompare( (void*)&TMP$383$4, -1ll, (void*)"llvm", 5ll );
				if( (int64)vr$61 != 0ll) goto label$642;
				label$643:;
				{
					*(int64*)((uint8*)&FBC$ + 40ll) = 3ll;
				}
				goto label$635;
				label$642:;
				int32 vr$64 = fb_StrCompare( (void*)&TMP$383$4, -1ll, (void*)"gas64", 6ll );
				if( (int64)vr$64 != 0ll) goto label$644;
				label$645:;
				{
					*(int64*)((uint8*)&FBC$ + 40ll) = 4ll;
				}
				goto label$635;
				label$644:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$646:;
				label$635:;
				fb_StrDelete( (FBSTRING*)&TMP$383$4 );
			}
		}
		goto label$576;
		label$647:;
		{
			*(int64*)((uint8*)&FBC$ + 128ll) = -1ll;
		}
		goto label$576;
		label$648:;
		{
			FBSTRING TMP$387$3;
			__builtin_memset( &TMP$387$3, 0, 24ll );
			FBSTRING* vr$68 = PATHSTRIPDIV( ARG$1 );
			fb_StrAssign( (void*)&TMP$387$3, -1ll, (void*)vr$68, -1ll, 0 );
			FBADDINCLUDEPATH( &TMP$387$3 );
			fb_StrDelete( (FBSTRING*)&TMP$387$3 );
		}
		goto label$576;
		label$649:;
		{
			FBADDPREINCLUDE( ARG$1 );
		}
		goto label$576;
		label$650:;
		{
			STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 528ll), ARG$1, 0ll );
		}
		goto label$576;
		label$651:;
		{
			int64 VALUE$3;
			$7FB_LANG vr$74 = FBGETLANGID( (char*)*(char**)ARG$1 );
			VALUE$3 = vr$74;
			if( VALUE$3 != -1ll) goto label$653;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$653:;
			label$652:;
			int64 vr$75 = FBGETOPTION( 11ll );
			if( vr$75 != 0ll) goto label$655;
			{
				FBSETOPTION( 10ll, VALUE$3 );
				*($7FB_LANG*)((uint8*)&FBC$ + 4088ll) = VALUE$3;
				if( IS_SOURCE$1 == 0ll) goto label$657;
				{
					FBSETOPTION( 12ll, VALUE$3 );
				}
				label$657:;
				label$656:;
			}
			label$655:;
			label$654:;
		}
		goto label$576;
		label$658:;
		{
			FBSETOPTION( 0ll, 1ll );
		}
		goto label$576;
		label$659:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)ARG$1, -1ll, 0 );
			*(int64*)((uint8*)&FBC$ + 1624ll) = -1ll;
		}
		goto label$576;
		label$660:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 1632ll), 261ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$661:;
		{
			int64 VALUE$3;
			int32 vr$78 = fb_StrCompare( (void*)ARG$1, -1ll, (void*)"inf", 4ll );
			if( (int64)vr$78 != 0ll) goto label$663;
			{
				VALUE$3 = 2147483647ll;
			}
			goto label$662;
			label$663:;
			{
				int32 vr$80 = fb_VALINT( (FBSTRING*)ARG$1 );
				VALUE$3 = (int64)vr$80;
				if( VALUE$3 > 0ll) goto label$665;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$665:;
				label$664:;
			}
			label$662:;
			FBSETOPTION( 27ll, VALUE$3 );
		}
		goto label$576;
		label$666:;
		{
			FBSETOPTION( 36ll, -1ll );
			*(int64*)((uint8*)&FBC$ + 4096ll) = -1ll;
		}
		goto label$576;
		label$667:;
		{
			*(int64*)((uint8*)&FBC$ + 2744ll) = -1ll;
			*(int64*)((uint8*)&FBC$ + 2752ll) = -1ll;
		}
		goto label$576;
		label$668:;
		{
			FBSETOPTION( 26ll, 0ll );
		}
		goto label$576;
		label$669:;
		{
			FBSTRING TMP$389$3;
			struct $7FBARRAYI8FBSTRINGE LIBS$3;
			*(FBSTRING**)&LIBS$3 = (FBSTRING*)0ull;
			*(FBSTRING**)((uint8*)&LIBS$3 + 8ll) = (FBSTRING*)0ull;
			*(int64*)((uint8*)&LIBS$3 + 16ll) = 0ll;
			*(int64*)((uint8*)&LIBS$3 + 24ll) = 24ll;
			*(int64*)((uint8*)&LIBS$3 + 32ll) = 0ll;
			*(int64*)((uint8*)&LIBS$3 + 40ll) = 8ll;
			__builtin_memset( (void*)((uint8*)&LIBS$3 + 48ll), 0, 192ll );
			__builtin_memset( &TMP$389$3, 0, 24ll );
			fb_StrAssign( (void*)&TMP$389$3, -1ll, (void*)",", 2ll, 0 );
			HSPLITSTR( ARG$1, &TMP$389$3, &LIBS$3 );
			fb_StrDelete( (FBSTRING*)&TMP$389$3 );
			{
				int64 I$4;
				int64 vr$89 = fb_ArrayLBound( (struct $7FBARRAYIKvE*)&LIBS$3, 1ll );
				I$4 = vr$89;
				int64 TMP$390$4;
				int64 vr$91 = fb_ArrayUBound( (struct $7FBARRAYIKvE*)&LIBS$3, 1ll );
				TMP$390$4 = vr$91;
				goto label$670;
				label$673:;
				{
					int64 vr$95 = fb_StrLen( (void*)((I$4 * 24ll) + *(int64*)&LIBS$3), -1ll );
					if( vr$95 <= 0ll) goto label$675;
					{
						STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 704ll), (FBSTRING*)((I$4 * 24ll) + *(int64*)&LIBS$3), 0ll );
					}
					label$675:;
					label$674:;
				}
				label$671:;
				I$4 = I$4 + 1ll;
				label$670:;
				if( I$4 <= TMP$390$4) goto label$673;
				label$672:;
			}
			fb_ArrayStrErase( (struct $7FBARRAYIvE*)&LIBS$3 );
		}
		goto label$576;
		label$676:;
		{
			FBSETOPTION( 40ll, 0ll );
		}
		goto label$576;
		label$677:;
		{
			*(int64*)((uint8*)&FBC$ + 2768ll) = 0ll;
		}
		goto label$576;
		label$678:;
		{
			HCHECKWAITINGOBJFILE(  );
			if( *(struct $9FBCIOFILE**)((uint8*)&FBC$ + 8ll) == (struct $9FBCIOFILE*)0ull) goto label$680;
			{
				fb_StrAssign( *(void**)((uint8*)*(struct $9FBCIOFILE**)((uint8*)&FBC$ + 8ll) + 24ll), -1ll, (void*)ARG$1, -1ll, 0 );
				*(int64*)((uint8*)*(struct $9FBCIOFILE**)((uint8*)&FBC$ + 8ll) + 32ll) = -1ll;
			}
			goto label$679;
			label$680:;
			{
				fb_StrAssign( (void*)((uint8*)&FBC$ + 16ll), -1ll, (void*)ARG$1, -1ll, 0 );
			}
			label$679:;
		}
		goto label$576;
		label$681:;
		{
			int64 VALUE$3;
			int32 vr$105 = fb_StrCompare( (void*)ARG$1, -1ll, (void*)"max", 4ll );
			if( (int64)vr$105 != 0ll) goto label$683;
			{
				VALUE$3 = 3ll;
			}
			goto label$682;
			label$683:;
			{
				int32 vr$107 = fb_VALINT( (FBSTRING*)ARG$1 );
				VALUE$3 = (int64)vr$107;
				if( VALUE$3 >= 0ll) goto label$685;
				{
					VALUE$3 = 0ll;
				}
				goto label$684;
				label$685:;
				if( VALUE$3 <= 3ll) goto label$686;
				{
					VALUE$3 = 3ll;
				}
				label$686:;
				label$684:;
			}
			label$682:;
			FBSETOPTION( 8ll, VALUE$3 );
		}
		goto label$576;
		label$687:;
		{
			FBSTRING TMP$392$3;
			__builtin_memset( &TMP$392$3, 0, 24ll );
			FBSTRING* vr$110 = PATHSTRIPDIV( ARG$1 );
			fb_StrAssign( (void*)&TMP$392$3, -1ll, (void*)vr$110, -1ll, 0 );
			STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 616ll), &TMP$392$3, 0ll );
			fb_StrDelete( (FBSTRING*)&TMP$392$3 );
		}
		goto label$576;
		label$688:;
		{
			FBSETOPTION( 38ll, -1ll );
		}
		goto label$576;
		label$689:;
		{
			FBSETOPTION( 1ll, -1ll );
			*(int64*)((uint8*)&FBC$ + 72ll) = -1ll;
		}
		goto label$576;
		label$690:;
		{
			FBSTRING* vr$115 = PATHSTRIPDIV( ARG$1 );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)vr$115, -1ll, 0 );
			HREPLACESLASH( (char*)((uint8*)&FBC$ + 2776ll), 47ll );
		}
		goto label$576;
		label$691:;
		{
			{
				FBSTRING TMP$393$4;
				fb_StrInit( (void*)&TMP$393$4, -1ll, (void*)ARG$1, -1ll, 0 );
				int32 vr$120 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"host", 5ll );
				if( (int64)vr$120 != 0ll) goto label$693;
				label$694:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 0ll;
				}
				goto label$692;
				label$693:;
				int32 vr$123 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"target", 7ll );
				if( (int64)vr$123 != 0ll) goto label$695;
				label$696:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 1ll;
				}
				goto label$692;
				label$695:;
				int32 vr$126 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"x", 2ll );
				if( (int64)vr$126 != 0ll) goto label$697;
				label$698:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 2ll;
				}
				goto label$692;
				label$697:;
				int32 vr$129 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"fblibdir", 9ll );
				if( (int64)vr$129 != 0ll) goto label$699;
				label$700:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 3ll;
				}
				goto label$692;
				label$699:;
				int32 vr$132 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"sha-1", 6ll );
				if( (int64)vr$132 != 0ll) goto label$701;
				label$702:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 4ll;
				}
				goto label$692;
				label$701:;
				int32 vr$135 = fb_StrCompare( (void*)&TMP$393$4, -1ll, (void*)"fork-id", 8ll );
				if( (int64)vr$135 != 0ll) goto label$703;
				label$704:;
				{
					*(int64*)((uint8*)&FBC$ + 136ll) = 5ll;
				}
				goto label$692;
				label$703:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$705:;
				label$692:;
				fb_StrDelete( (FBSTRING*)&TMP$393$4 );
			}
		}
		goto label$576;
		label$706:;
		{
			FBSETOPTION( 24ll, 1ll );
		}
		goto label$576;
		label$707:;
		{
			{
				FBSTRING TMP$400$4;
				fb_StrInit( (void*)&TMP$400$4, -1ll, (void*)ARG$1, -1ll, 0 );
				int32 vr$140 = fb_StrCompare( (void*)&TMP$400$4, -1ll, (void*)"default", 8ll );
				if( (int64)vr$140 == 0ll) goto label$710;
				label$711:;
				int32 vr$143 = fb_StrCompare( (void*)&TMP$400$4, -1ll, (void*)"gmon", 5ll );
				if( (int64)vr$143 != 0ll) goto label$709;
				label$710:;
				{
					FBSETOPTION( 24ll, 1ll );
				}
				goto label$708;
				label$709:;
				int32 vr$146 = fb_StrCompare( (void*)&TMP$400$4, -1ll, (void*)"fb", 3ll );
				if( (int64)vr$146 != 0ll) goto label$712;
				label$713:;
				{
					FBSETOPTION( 24ll, 2ll );
				}
				goto label$708;
				label$712:;
				int32 vr$149 = fb_StrCompare( (void*)&TMP$400$4, -1ll, (void*)"cycles", 7ll );
				if( (int64)vr$149 != 0ll) goto label$714;
				label$715:;
				{
					FBSETOPTION( 24ll, 3ll );
				}
				goto label$708;
				label$714:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$716:;
				label$708:;
				fb_StrDelete( (FBSTRING*)&TMP$400$4 );
			}
		}
		goto label$576;
		label$717:;
		{
			FBSETOPTION( 0ll, 3ll );
			*(int64*)((uint8*)&FBC$ + 72ll) = -1ll;
			*(int64*)((uint8*)&FBC$ + 80ll) = -1ll;
		}
		goto label$576;
		label$718:;
		{
			*(int64*)((uint8*)&FBC$ + 80ll) = -1ll;
		}
		goto label$576;
		label$719:;
		{
			FBSETOPTION( 0ll, 3ll );
			*(int64*)((uint8*)&FBC$ + 88ll) = -1ll;
			*(int64*)((uint8*)&FBC$ + 96ll) = -1ll;
		}
		goto label$576;
		label$720:;
		{
			*(int64*)((uint8*)&FBC$ + 96ll) = -1ll;
		}
		goto label$576;
		label$721:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 1893ll), 129ll, (void*)ARG$1, -1ll, 0 );
			{
				FBSTRING TMP$404$4;
				fb_StrInit( (void*)&TMP$404$4, -1ll, (void*)ARG$1, -1ll, 0 );
				int32 vr$155 = fb_StrCompare( (void*)&TMP$404$4, -1ll, (void*)"gui", 4ll );
				if( (int64)vr$155 != 0ll) goto label$723;
				label$724:;
				{
					FBSETOPTION( 42ll, 1ll );
				}
				label$723:;
				label$722:;
				fb_StrDelete( (FBSTRING*)&TMP$404$4 );
			}
		}
		goto label$576;
		label$725:;
		{
			FBSETOPTION( 41ll, -1ll );
		}
		goto label$576;
		label$726:;
		{
			*(int64*)((uint8*)&FBC$ + 2760ll) = -1ll;
		}
		goto label$576;
		label$727:;
		{
			*(int64*)((uint8*)&FBC$ + 2768ll) = -1ll;
		}
		goto label$576;
		label$728:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2354ll), 261ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$729:;
		{
			int32 vr$159 = fb_VALINT( (FBSTRING*)ARG$1 );
			FBSETOPTION( 39ll, (int64)vr$159 << (10ll & 63ll) );
		}
		goto label$576;
		label$730:;
		{
			int64 OS$3;
			__builtin_memset( &OS$3, 0, 8ll );
			int64 CPUTYPE$3;
			__builtin_memset( &CPUTYPE$3, 0, 8ll );
			int64 IS_GNU_TRIPLET$3;
			__builtin_memset( &IS_GNU_TRIPLET$3, 0, 8ll );
			HPARSETARGETARG( ARG$1, &OS$3, &CPUTYPE$3, &IS_GNU_TRIPLET$3 );
			if( ((int64)-(OS$3 < 0ll) | (int64)-(CPUTYPE$3 < 0ll)) == 0ll) goto label$732;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$732:;
			label$731:;
			FBSETOPTION( 3ll, OS$3 );
			FBSETOPTION( 4ll, CPUTYPE$3 );
			if( (((int64)-(OS$3 != 10ll) | (int64)-(CPUTYPE$3 != 19ll)) | IS_GNU_TRIPLET$3) == 0ll) goto label$734;
			{
				FBSTRING TMP$405$4;
				fb_StrAssign( (void*)((uint8*)&FBC$ + 2096ll), 129ll, (void*)ARG$1, -1ll, 0 );
				__builtin_memset( &TMP$405$4, 0, 24ll );
				FBSTRING* vr$179 = fb_StrConcat( &TMP$405$4, (void*)((uint8*)&FBC$ + 2096ll), 129ll, (void*)"-", 2ll );
				fb_StrAssign( (void*)((uint8*)&FBC$ + 2225ll), 129ll, (void*)vr$179, -1ll, 0 );
			}
			label$734:;
			label$733:;
		}
		goto label$576;
		label$735:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2615ll), 129ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$736:;
		{
			*(int64*)((uint8*)&FBC$ + 112ll) = -1ll;
		}
		goto label$576;
		label$737:;
		{
			int64 VALUE$3;
			{
				FBSTRING TMP$406$4;
				FBSTRING* vr$182 = fb_StrUcase2( (FBSTRING*)ARG$1, 0 );
				fb_StrInit( (void*)&TMP$406$4, -1ll, (void*)vr$182, -1ll, 0 );
				int32 vr$185 = fb_StrCompare( (void*)&TMP$406$4, -1ll, (void*)"NONE", 5ll );
				if( (int64)vr$185 == 0ll) goto label$740;
				label$741:;
				int32 vr$188 = fb_StrCompare( (void*)&TMP$406$4, -1ll, (void*)"0", 2ll );
				if( (int64)vr$188 != 0ll) goto label$739;
				label$740:;
				{
					VALUE$3 = 0ll;
				}
				goto label$738;
				label$739:;
				int32 vr$191 = fb_StrCompare( (void*)&TMP$406$4, -1ll, (void*)"1", 2ll );
				if( (int64)vr$191 != 0ll) goto label$742;
				label$743:;
				{
					VALUE$3 = 1ll;
				}
				goto label$738;
				label$742:;
				int32 vr$194 = fb_StrCompare( (void*)&TMP$406$4, -1ll, (void*)"2", 2ll );
				if( (int64)vr$194 != 0ll) goto label$744;
				label$745:;
				{
					VALUE$3 = 2ll;
				}
				goto label$738;
				label$744:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$746:;
				label$738:;
				fb_StrDelete( (FBSTRING*)&TMP$406$4 );
			}
			FBSETOPTION( 7ll, VALUE$3 );
		}
		goto label$576;
		label$747:;
		{
			if( IS_SOURCE$1 == 0ll) goto label$749;
			{
				if( *(int64*)((uint8*)&FBC$ + 120ll) != 0ll) goto label$751;
				{
					HPRINTVERSION( *(int64*)((uint8*)&FBC$ + 112ll) );
				}
				label$751:;
				label$750:;
			}
			label$749:;
			label$748:;
			*(int64*)((uint8*)&FBC$ + 120ll) = -1ll;
		}
		goto label$576;
		label$752:;
		{
			int64 VALUE$3;
			VALUE$3 = -1ll;
			{
				FBSTRING TMP$409$4;
				fb_StrInit( (void*)&TMP$409$4, -1ll, (void*)ARG$1, -1ll, 0 );
				int32 vr$199 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"all", 4ll );
				if( (int64)vr$199 != 0ll) goto label$754;
				label$755:;
				{
					VALUE$3 = 0ll;
				}
				goto label$753;
				label$754:;
				int32 vr$202 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"none", 5ll );
				if( (int64)vr$202 != 0ll) goto label$756;
				label$757:;
				{
					VALUE$3 = 4ll;
				}
				goto label$753;
				label$756:;
				int32 vr$205 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"param", 6ll );
				if( (int64)vr$205 != 0ll) goto label$758;
				label$759:;
				{
					int64 vr$207 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$207 | 2ll );
				}
				goto label$753;
				label$758:;
				int32 vr$210 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"escape", 7ll );
				if( (int64)vr$210 != 0ll) goto label$760;
				label$761:;
				{
					int64 vr$212 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$212 | 1ll );
				}
				goto label$753;
				label$760:;
				int32 vr$215 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"next", 5ll );
				if( (int64)vr$215 != 0ll) goto label$762;
				label$763:;
				{
					int64 vr$217 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$217 | 8ll );
				}
				goto label$753;
				label$762:;
				int32 vr$220 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"signedness", 11ll );
				if( (int64)vr$220 != 0ll) goto label$764;
				label$765:;
				{
					int64 vr$222 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$222 | 32ll );
				}
				goto label$753;
				label$764:;
				int32 vr$225 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"constness", 10ll );
				if( (int64)vr$225 != 0ll) goto label$766;
				label$767:;
				{
					int64 vr$227 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$227 | 128ll );
					VALUE$3 = 0ll;
				}
				goto label$753;
				label$766:;
				int32 vr$230 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"funcptr", 8ll );
				if( (int64)vr$230 != 0ll) goto label$768;
				label$769:;
				{
					int64 vr$232 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$232 | 64ll );
					VALUE$3 = 0ll;
				}
				goto label$753;
				label$768:;
				int32 vr$235 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"suffix", 7ll );
				if( (int64)vr$235 != 0ll) goto label$770;
				label$771:;
				{
					int64 vr$237 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$237 | 256ll );
				}
				goto label$753;
				label$770:;
				int32 vr$240 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"pedantic", 9ll );
				if( (int64)vr$240 != 0ll) goto label$772;
				label$773:;
				{
					FBSETOPTION( 28ll, 4294965527ll );
					if( VALUE$3 <= 1ll) goto label$775;
					{
						VALUE$3 = 1ll;
					}
					label$775:;
					label$774:;
				}
				goto label$753;
				label$772:;
				int32 vr$243 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"error", 6ll );
				if( (int64)vr$243 != 0ll) goto label$776;
				label$777:;
				{
					int64 vr$245 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$245 | 512ll );
				}
				goto label$753;
				label$776:;
				int32 vr$248 = fb_StrCompare( (void*)&TMP$409$4, -1ll, (void*)"upcast", 7ll );
				if( (int64)vr$248 != 0ll) goto label$778;
				label$779:;
				{
					int64 vr$250 = FBGETOPTION( 28ll );
					FBSETOPTION( 28ll, vr$250 | 1024ll );
				}
				goto label$753;
				label$778:;
				{
					int32 vr$252 = fb_VALINT( (FBSTRING*)ARG$1 );
					VALUE$3 = (int64)vr$252;
				}
				label$780:;
				label$753:;
				fb_StrDelete( (FBSTRING*)&TMP$409$4 );
			}
			if( VALUE$3 < 0ll) goto label$782;
			{
				FBSETOPTION( 25ll, VALUE$3 );
			}
			label$782:;
			label$781:;
		}
		goto label$576;
		label$783:;
		{
			FBSTRING TMP$422$3;
			FBSTRING TMP$423$3;
			FBSTRING TMP$424$3;
			FBSTRING* vr$256 = HREPLACE( (char*)*(char**)ARG$1, (char*)",", (char*)" " );
			__builtin_memset( &TMP$422$3, 0, 24ll );
			FBSTRING* vr$259 = fb_StrConcat( &TMP$422$3, (void*)" ", 2ll, (void*)vr$256, -1ll );
			__builtin_memset( &TMP$423$3, 0, 24ll );
			FBSTRING* vr$262 = fb_StrConcat( &TMP$423$3, (void*)vr$259, -1ll, (void*)" ", 2ll );
			__builtin_memset( &TMP$424$3, 0, 24ll );
			FBSTRING* vr$266 = fb_StrConcat( &TMP$424$3, (void*)((uint8*)&FBC$ + 2024ll), -1ll, (void*)vr$262, -1ll );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2024ll), -1ll, (void*)vr$266, -1ll, 0 );
		}
		goto label$576;
		label$784:;
		{
			FBSTRING TMP$425$3;
			FBSTRING TMP$426$3;
			FBSTRING TMP$427$3;
			FBSTRING* vr$269 = HREPLACE( (char*)*(char**)ARG$1, (char*)",", (char*)" " );
			__builtin_memset( &TMP$425$3, 0, 24ll );
			FBSTRING* vr$272 = fb_StrConcat( &TMP$425$3, (void*)" ", 2ll, (void*)vr$269, -1ll );
			__builtin_memset( &TMP$426$3, 0, 24ll );
			FBSTRING* vr$275 = fb_StrConcat( &TMP$426$3, (void*)vr$272, -1ll, (void*)" ", 2ll );
			__builtin_memset( &TMP$427$3, 0, 24ll );
			FBSTRING* vr$279 = fb_StrConcat( &TMP$427$3, (void*)((uint8*)&FBC$ + 2072ll), -1ll, (void*)vr$275, -1ll );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2072ll), -1ll, (void*)vr$279, -1ll, 0 );
		}
		goto label$576;
		label$785:;
		{
			FBSTRING TMP$428$3;
			FBSTRING TMP$429$3;
			FBSTRING TMP$430$3;
			FBSTRING* vr$282 = HREPLACE( (char*)*(char**)ARG$1, (char*)",", (char*)" " );
			__builtin_memset( &TMP$428$3, 0, 24ll );
			FBSTRING* vr$285 = fb_StrConcat( &TMP$428$3, (void*)" ", 2ll, (void*)vr$282, -1ll );
			__builtin_memset( &TMP$429$3, 0, 24ll );
			FBSTRING* vr$288 = fb_StrConcat( &TMP$429$3, (void*)vr$285, -1ll, (void*)" ", 2ll );
			__builtin_memset( &TMP$430$3, 0, 24ll );
			FBSTRING* vr$292 = fb_StrConcat( &TMP$430$3, (void*)((uint8*)&FBC$ + 2048ll), -1ll, (void*)vr$288, -1ll );
			fb_StrAssign( (void*)((uint8*)&FBC$ + 2048ll), -1ll, (void*)vr$292, -1ll, 0 );
		}
		goto label$576;
		label$786:;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 968ll), 261ll, (void*)ARG$1, -1ll, 0 );
		}
		goto label$576;
		label$787:;
		{
			{
				FBSTRING TMP$431$4;
				FBSTRING* vr$295 = fb_StrLcase2( (FBSTRING*)ARG$1, 0 );
				fb_StrInit( (void*)&TMP$431$4, -1ll, (void*)vr$295, -1ll, 0 );
				int32 vr$298 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"gosub-setjmp", 13ll );
				if( (int64)vr$298 != 0ll) goto label$789;
				label$790:;
				{
					FBSETOPTION( 29ll, -1ll );
				}
				goto label$788;
				label$789:;
				int32 vr$301 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"valist-as-ptr", 14ll );
				if( (int64)vr$301 != 0ll) goto label$791;
				label$792:;
				{
					FBSETOPTION( 30ll, -1ll );
				}
				goto label$788;
				label$791:;
				int32 vr$304 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"no-thiscall", 12ll );
				if( (int64)vr$304 != 0ll) goto label$793;
				label$794:;
				{
					FBSETOPTION( 31ll, -1ll );
				}
				goto label$788;
				label$793:;
				int32 vr$307 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"no-fastcall", 12ll );
				if( (int64)vr$307 != 0ll) goto label$795;
				label$796:;
				{
					FBSETOPTION( 32ll, -1ll );
				}
				goto label$788;
				label$795:;
				int32 vr$310 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"fbrt", 5ll );
				if( (int64)vr$310 != 0ll) goto label$797;
				label$798:;
				{
					FBSETOPTION( 33ll, -1ll );
				}
				goto label$788;
				label$797:;
				int32 vr$313 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"nocmdline", 10ll );
				if( (int64)vr$313 != 0ll) goto label$799;
				label$800:;
				{
					FBSETOPTION( 43ll, -1ll );
				}
				goto label$788;
				label$799:;
				int32 vr$316 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"retinflts", 10ll );
				if( (int64)vr$316 != 0ll) goto label$801;
				label$802:;
				{
					FBSETOPTION( 44ll, -1ll );
				}
				goto label$788;
				label$801:;
				int32 vr$319 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"nobuiltins", 11ll );
				if( (int64)vr$319 != 0ll) goto label$803;
				label$804:;
				{
					FBSETOPTION( 45ll, -1ll );
				}
				goto label$788;
				label$803:;
				int32 vr$322 = fb_StrCompare( (void*)&TMP$431$4, -1ll, (void*)"optabstract", 12ll );
				if( (int64)vr$322 != 0ll) goto label$805;
				label$806:;
				{
					FBSETOPTION( 46ll, -1ll );
				}
				goto label$788;
				label$805:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$807:;
				label$788:;
				fb_StrDelete( (FBSTRING*)&TMP$431$4 );
			}
		}
		goto label$576;
		label$577:;
		static const void* tmp$880[74ll] = {
			&&label$578,
			&&label$579,
			&&label$582,
			&&label$589,
			&&label$590,
			&&label$591,
			&&label$592,
			&&label$593,
			&&label$594,
			&&label$594,
			&&label$595,
			&&label$596,
			&&label$597,
			&&label$598,
			&&label$599,
			&&label$600,
			&&label$601,
			&&label$602,
			&&label$603,
			&&label$604,
			&&label$605,
			&&label$606,
			&&label$607,
			&&label$608,
			&&label$609,
			&&label$616,
			&&label$623,
			&&label$633,
			&&label$634,
			&&label$647,
			&&label$648,
			&&label$649,
			&&label$650,
			&&label$651,
			&&label$658,
			&&label$659,
			&&label$660,
			&&label$661,
			&&label$666,
			&&label$667,
			&&label$668,
			&&label$669,
			&&label$676,
			&&label$677,
			&&label$678,
			&&label$681,
			&&label$687,
			&&label$688,
			&&label$689,
			&&label$690,
			&&label$691,
			&&label$707,
			&&label$706,
			&&label$717,
			&&label$718,
			&&label$719,
			&&label$720,
			&&label$721,
			&&label$725,
			&&label$726,
			&&label$727,
			&&label$728,
			&&label$729,
			&&label$730,
			&&label$735,
			&&label$736,
			&&label$737,
			&&label$747,
			&&label$752,
			&&label$783,
			&&label$784,
			&&label$785,
			&&label$786,
			&&label$787,
		};
		if( TMP$367$2 > 73ull ) goto label$576;
		goto *tmp$880[TMP$367$2 - 0ull];
		label$576:;
	}
	label$575:;
}

static int64 PARSEOPTION( char* OPT$1 )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$808:;
	{
		uint64 TMP$441$2;
		TMP$441$2 = (uint64)*(uint8*)OPT$1;
		goto label$811;
		label$812:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$814;
			{
				fb$result$1 = 0ll;
				goto label$809;
			}
			label$814:;
			label$813:;
			int32 vr$5 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"arch", 5ll );
			if( (int64)vr$5 != 0ll) goto label$816;
			{
				fb$result$1 = 1ll;
				goto label$809;
			}
			label$816:;
			label$815:;
			int32 vr$7 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"asm", 4ll );
			if( (int64)vr$7 != 0ll) goto label$818;
			{
				fb$result$1 = 2ll;
				goto label$809;
			}
			label$818:;
			label$817:;
		}
		goto label$810;
		label$819:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$821;
			{
				fb$result$1 = 3ll;
				goto label$809;
			}
			label$821:;
			label$820:;
			int32 vr$11 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"buildprefix", 12ll );
			if( (int64)vr$11 != 0ll) goto label$823;
			{
				fb$result$1 = 4ll;
				goto label$809;
			}
			label$823:;
			label$822:;
		}
		goto label$810;
		label$824:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$826;
			{
				fb$result$1 = 5ll;
				goto label$809;
			}
			label$826:;
			label$825:;
		}
		goto label$810;
		label$827:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$829;
			{
				fb$result$1 = 6ll;
				goto label$809;
			}
			label$829:;
			label$828:;
		}
		goto label$810;
		label$830:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$832;
			{
				fb$result$1 = 7ll;
				goto label$809;
			}
			label$832:;
			label$831:;
			int32 vr$19 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"dll", 4ll );
			if( (int64)vr$19 != 0ll) goto label$834;
			{
				fb$result$1 = 8ll;
				goto label$809;
			}
			label$834:;
			label$833:;
			int32 vr$21 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"dylib", 6ll );
			if( (int64)vr$21 != 0ll) goto label$836;
			{
				fb$result$1 = 9ll;
				goto label$809;
			}
			label$836:;
			label$835:;
		}
		goto label$810;
		label$837:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$839;
			{
				fb$result$1 = 10ll;
				goto label$809;
			}
			label$839:;
			label$838:;
			int32 vr$25 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"ex", 3ll );
			if( (int64)vr$25 != 0ll) goto label$841;
			{
				fb$result$1 = 20ll;
				goto label$809;
			}
			label$841:;
			label$840:;
			int32 vr$27 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"earray", 7ll );
			if( (int64)vr$27 != 0ll) goto label$843;
			{
				fb$result$1 = 11ll;
				goto label$809;
			}
			label$843:;
			label$842:;
			int32 vr$29 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"earraydims", 11ll );
			if( (int64)vr$29 != 0ll) goto label$845;
			{
				fb$result$1 = 12ll;
				goto label$809;
			}
			label$845:;
			label$844:;
			int32 vr$31 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"eassert", 8ll );
			if( (int64)vr$31 != 0ll) goto label$847;
			{
				fb$result$1 = 13ll;
				goto label$809;
			}
			label$847:;
			label$846:;
			int32 vr$33 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"edebug", 7ll );
			if( (int64)vr$33 != 0ll) goto label$849;
			{
				fb$result$1 = 14ll;
				goto label$809;
			}
			label$849:;
			label$848:;
			int32 vr$35 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"edebuginfo", 11ll );
			if( (int64)vr$35 != 0ll) goto label$851;
			{
				fb$result$1 = 15ll;
				goto label$809;
			}
			label$851:;
			label$850:;
			int32 vr$37 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"elocation", 10ll );
			if( (int64)vr$37 != 0ll) goto label$853;
			{
				fb$result$1 = 16ll;
				goto label$809;
			}
			label$853:;
			label$852:;
			int32 vr$39 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"enullptr", 9ll );
			if( (int64)vr$39 != 0ll) goto label$855;
			{
				fb$result$1 = 17ll;
				goto label$809;
			}
			label$855:;
			label$854:;
			int32 vr$41 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"eunwind", 8ll );
			if( (int64)vr$41 != 0ll) goto label$857;
			{
				fb$result$1 = 18ll;
				goto label$809;
			}
			label$857:;
			label$856:;
			int32 vr$43 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"entry", 6ll );
			if( (int64)vr$43 != 0ll) goto label$859;
			{
				fb$result$1 = 19ll;
				goto label$809;
			}
			label$859:;
			label$858:;
			int32 vr$45 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"exx", 4ll );
			if( (int64)vr$45 != 0ll) goto label$861;
			{
				fb$result$1 = 21ll;
				goto label$809;
			}
			label$861:;
			label$860:;
			int32 vr$47 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"export", 7ll );
			if( (int64)vr$47 != 0ll) goto label$863;
			{
				fb$result$1 = 22ll;
				goto label$809;
			}
			label$863:;
			label$862:;
		}
		goto label$810;
		label$864:;
		{
			int32 vr$49 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"fbgfx", 6ll );
			if( (int64)vr$49 != 0ll) goto label$866;
			{
				fb$result$1 = 23ll;
				goto label$809;
			}
			label$866:;
			label$865:;
			int32 vr$51 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"forcelang", 10ll );
			if( (int64)vr$51 != 0ll) goto label$868;
			{
				fb$result$1 = 24ll;
				goto label$809;
			}
			label$868:;
			label$867:;
			int32 vr$53 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"fpmode", 7ll );
			if( (int64)vr$53 != 0ll) goto label$870;
			{
				fb$result$1 = 25ll;
				goto label$809;
			}
			label$870:;
			label$869:;
			int32 vr$55 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"fpu", 4ll );
			if( (int64)vr$55 != 0ll) goto label$872;
			{
				fb$result$1 = 26ll;
				goto label$809;
			}
			label$872:;
			label$871:;
		}
		goto label$810;
		label$873:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$875;
			{
				fb$result$1 = 27ll;
				goto label$809;
			}
			label$875:;
			label$874:;
			int32 vr$59 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"gen", 4ll );
			if( (int64)vr$59 != 0ll) goto label$877;
			{
				fb$result$1 = 28ll;
				goto label$809;
			}
			label$877:;
			label$876:;
		}
		goto label$810;
		label$878:;
		{
			int32 vr$61 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"help", 5ll );
			if( (int64)vr$61 != 0ll) goto label$880;
			{
				fb$result$1 = 29ll;
				goto label$809;
			}
			label$880:;
			label$879:;
		}
		goto label$810;
		label$881:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$883;
			{
				fb$result$1 = 30ll;
				goto label$809;
			}
			label$883:;
			label$882:;
			int32 vr$65 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"include", 8ll );
			if( (int64)vr$65 != 0ll) goto label$885;
			{
				fb$result$1 = 31ll;
				goto label$809;
			}
			label$885:;
			label$884:;
		}
		goto label$810;
		label$886:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$888;
			{
				fb$result$1 = 32ll;
				goto label$809;
			}
			label$888:;
			label$887:;
			int32 vr$69 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"lang", 5ll );
			if( (int64)vr$69 != 0ll) goto label$890;
			{
				fb$result$1 = 33ll;
				goto label$809;
			}
			label$890:;
			label$889:;
			int32 vr$71 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"lib", 4ll );
			if( (int64)vr$71 != 0ll) goto label$892;
			{
				fb$result$1 = 34ll;
				goto label$809;
			}
			label$892:;
			label$891:;
		}
		goto label$810;
		label$893:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$895;
			{
				fb$result$1 = 35ll;
				goto label$809;
			}
			label$895:;
			label$894:;
			int32 vr$75 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"map", 4ll );
			if( (int64)vr$75 != 0ll) goto label$897;
			{
				fb$result$1 = 36ll;
				goto label$809;
			}
			label$897:;
			label$896:;
			int32 vr$77 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"maxerr", 7ll );
			if( (int64)vr$77 != 0ll) goto label$899;
			{
				fb$result$1 = 37ll;
				goto label$809;
			}
			label$899:;
			label$898:;
			int32 vr$79 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"mt", 3ll );
			if( (int64)vr$79 != 0ll) goto label$901;
			{
				fb$result$1 = 38ll;
				goto label$809;
			}
			label$901:;
			label$900:;
		}
		goto label$810;
		label$902:;
		{
			int32 vr$81 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"noerrline", 10ll );
			if( (int64)vr$81 != 0ll) goto label$904;
			{
				fb$result$1 = 40ll;
				goto label$809;
			}
			label$904:;
			label$903:;
			int32 vr$83 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"nodeflibs", 10ll );
			if( (int64)vr$83 != 0ll) goto label$906;
			{
				fb$result$1 = 39ll;
				goto label$809;
			}
			label$906:;
			label$905:;
			int32 vr$85 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"nolib", 6ll );
			if( (int64)vr$85 != 0ll) goto label$908;
			{
				fb$result$1 = 41ll;
				goto label$809;
			}
			label$908:;
			label$907:;
			int32 vr$87 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"noobjinfo", 10ll );
			if( (int64)vr$87 != 0ll) goto label$910;
			{
				fb$result$1 = 42ll;
				goto label$809;
			}
			label$910:;
			label$909:;
			int32 vr$89 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"nostrip", 8ll );
			if( (int64)vr$89 != 0ll) goto label$912;
			{
				fb$result$1 = 43ll;
				goto label$809;
			}
			label$912:;
			label$911:;
		}
		goto label$810;
		label$913:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$915;
			{
				fb$result$1 = 44ll;
				goto label$809;
			}
			label$915:;
			label$914:;
		}
		goto label$810;
		label$916:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$918;
			{
				fb$result$1 = 45ll;
				goto label$809;
			}
			label$918:;
			label$917:;
		}
		goto label$810;
		label$919:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$921;
			{
				fb$result$1 = 46ll;
				goto label$809;
			}
			label$921:;
			label$920:;
			int32 vr$97 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"pic", 4ll );
			if( (int64)vr$97 != 0ll) goto label$923;
			{
				fb$result$1 = 47ll;
				goto label$809;
			}
			label$923:;
			label$922:;
			int32 vr$99 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"pp", 3ll );
			if( (int64)vr$99 != 0ll) goto label$925;
			{
				fb$result$1 = 48ll;
				goto label$809;
			}
			label$925:;
			label$924:;
			int32 vr$101 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"prefix", 7ll );
			if( (int64)vr$101 != 0ll) goto label$927;
			{
				fb$result$1 = 49ll;
				goto label$809;
			}
			label$927:;
			label$926:;
			int32 vr$103 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"print", 6ll );
			if( (int64)vr$103 != 0ll) goto label$929;
			{
				fb$result$1 = 50ll;
				goto label$809;
			}
			label$929:;
			label$928:;
			int32 vr$105 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"profile", 8ll );
			if( (int64)vr$105 != 0ll) goto label$931;
			{
				fb$result$1 = 52ll;
				goto label$809;
			}
			label$931:;
			label$930:;
			int32 vr$107 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"profgen", 8ll );
			if( (int64)vr$107 != 0ll) goto label$933;
			{
				fb$result$1 = 51ll;
				goto label$809;
			}
			label$933:;
			label$932:;
		}
		goto label$810;
		label$934:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$936;
			{
				fb$result$1 = 53ll;
				goto label$809;
			}
			label$936:;
			label$935:;
			int32 vr$111 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"rr", 3ll );
			if( (int64)vr$111 != 0ll) goto label$938;
			{
				fb$result$1 = 55ll;
				goto label$809;
			}
			label$938:;
			label$937:;
		}
		goto label$810;
		label$939:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$941;
			{
				fb$result$1 = 54ll;
				goto label$809;
			}
			label$941:;
			label$940:;
			int32 vr$115 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"RR", 3ll );
			if( (int64)vr$115 != 0ll) goto label$943;
			{
				fb$result$1 = 56ll;
				goto label$809;
			}
			label$943:;
			label$942:;
		}
		goto label$810;
		label$944:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$946;
			{
				fb$result$1 = 57ll;
				goto label$809;
			}
			label$946:;
			label$945:;
			int32 vr$119 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"showincludes", 13ll );
			if( (int64)vr$119 != 0ll) goto label$948;
			{
				fb$result$1 = 58ll;
				goto label$809;
			}
			label$948:;
			label$947:;
			int32 vr$121 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"static", 7ll );
			if( (int64)vr$121 != 0ll) goto label$950;
			{
				fb$result$1 = 59ll;
				goto label$809;
			}
			label$950:;
			label$949:;
			int32 vr$123 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"strip", 6ll );
			if( (int64)vr$123 != 0ll) goto label$952;
			{
				fb$result$1 = 60ll;
				goto label$809;
			}
			label$952:;
			label$951:;
			int32 vr$125 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"sysroot", 8ll );
			if( (int64)vr$125 != 0ll) goto label$954;
			{
				fb$result$1 = 61ll;
				goto label$809;
			}
			label$954:;
			label$953:;
		}
		goto label$810;
		label$955:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$957;
			{
				fb$result$1 = 62ll;
				goto label$809;
			}
			label$957:;
			label$956:;
			int32 vr$129 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"target", 7ll );
			if( (int64)vr$129 != 0ll) goto label$959;
			{
				fb$result$1 = 63ll;
				goto label$809;
			}
			label$959:;
			label$958:;
			int32 vr$131 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"title", 6ll );
			if( (int64)vr$131 != 0ll) goto label$961;
			{
				fb$result$1 = 64ll;
				goto label$809;
			}
			label$961:;
			label$960:;
		}
		goto label$810;
		label$962:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$964;
			{
				fb$result$1 = 65ll;
				goto label$809;
			}
			label$964:;
			label$963:;
			int32 vr$135 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"vec", 4ll );
			if( (int64)vr$135 != 0ll) goto label$966;
			{
				fb$result$1 = 66ll;
				goto label$809;
			}
			label$966:;
			label$965:;
			int32 vr$137 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"version", 8ll );
			if( (int64)vr$137 != 0ll) goto label$968;
			{
				fb$result$1 = 67ll;
				goto label$809;
			}
			label$968:;
			label$967:;
		}
		goto label$810;
		label$969:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$971;
			{
				fb$result$1 = 68ll;
				goto label$809;
			}
			label$971:;
			label$970:;
		}
		goto label$810;
		label$972:;
		{
			int32 vr$141 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"Wa", 3ll );
			if( (int64)vr$141 != 0ll) goto label$974;
			{
				fb$result$1 = 69ll;
				goto label$809;
			}
			label$974:;
			label$973:;
			int32 vr$143 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"Wl", 3ll );
			if( (int64)vr$143 != 0ll) goto label$976;
			{
				fb$result$1 = 71ll;
				goto label$809;
			}
			label$976:;
			label$975:;
			int32 vr$145 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"Wc", 3ll );
			if( (int64)vr$145 != 0ll) goto label$978;
			{
				fb$result$1 = 70ll;
				goto label$809;
			}
			label$978:;
			label$977:;
		}
		goto label$810;
		label$979:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$981;
			{
				fb$result$1 = 72ll;
				goto label$809;
			}
			label$981:;
			label$980:;
		}
		goto label$810;
		label$982:;
		{
			if( (int64)*(uint8*)((uint8*)OPT$1 + 1ll) != 0ll) goto label$984;
			{
				fb$result$1 = 73ll;
				goto label$809;
			}
			label$984:;
			label$983:;
		}
		goto label$810;
		label$985:;
		{
			int32 vr$151 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"-version", 9ll );
			if( (int64)vr$151 != 0ll) goto label$987;
			{
				fb$result$1 = 67ll;
				goto label$809;
			}
			label$987:;
			label$986:;
			int32 vr$153 = fb_StrCompare( (void*)OPT$1, 0ll, (void*)"-help", 6ll );
			if( (int64)vr$153 != 0ll) goto label$989;
			{
				fb$result$1 = 29ll;
				goto label$809;
			}
			label$989:;
			label$988:;
		}
		goto label$810;
		label$811:;
		static const void* tmp$881[78ll] = {
			&&label$985,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$827,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$916,
			&&label$810,
			&&label$810,
			&&label$939,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$972,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$810,
			&&label$812,
			&&label$819,
			&&label$824,
			&&label$830,
			&&label$837,
			&&label$864,
			&&label$873,
			&&label$878,
			&&label$881,
			&&label$810,
			&&label$810,
			&&label$886,
			&&label$893,
			&&label$902,
			&&label$913,
			&&label$919,
			&&label$810,
			&&label$934,
			&&label$944,
			&&label$955,
			&&label$810,
			&&label$962,
			&&label$969,
			&&label$979,
			&&label$810,
			&&label$982,
		};
		if( (TMP$441$2 - 45ull) > 77ull ) goto label$810;
		goto *tmp$881[TMP$441$2 - 45ull];
		label$810:;
	}
	fb$result$1 = -1ll;
	goto label$809;
	label$809:;
	return fb$result$1;
}

static void HANDLEARG( FBSTRING* ARG$1, int64 IS_SOURCE$1, int64 IS_FILE$1 )
{
	label$990:;
	if( *(int64*)&FBC$ < 0ll) goto label$993;
	{
		int64 vr$0 = fb_StrLen( (void*)ARG$1, -1ll );
		if( vr$0 != 0ll) goto label$995;
		{
			HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
		}
		label$995:;
		label$994:;
		HANDLEOPT( *(int64*)&FBC$, ARG$1, IS_SOURCE$1 );
		*(int64*)&FBC$ = -1ll;
		goto label$991;
	}
	label$993:;
	label$992:;
	int64 vr$1 = fb_StrLen( (void*)ARG$1, -1ll );
	if( vr$1 != 0ll) goto label$997;
	{
		goto label$991;
	}
	label$997:;
	label$996:;
	{
		uint8 TMP$519$2;
		TMP$519$2 = *(uint8*)*(char**)ARG$1;
		if( (uint64)(int64)TMP$519$2 != 45ull) goto label$999;
		label$1000:;
		{
			char* OPT$3;
			OPT$3 = (char*)((uint8*)*(char**)ARG$1 + 1ll);
			if( (int64)*(uint8*)OPT$3 != 0ll) goto label$1002;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$1002:;
			label$1001:;
			int64 OPTID$3;
			int64 vr$9 = PARSEOPTION( OPT$3 );
			OPTID$3 = vr$9;
			if( OPTID$3 >= 0ll) goto label$1004;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$1004:;
			label$1003:;
			if( IS_SOURCE$1 == 0ll) goto label$1006;
			{
				if( (boolean)(*(boolean*)(((int64)(struct $18FBC_CMDLINE_OPTION*)CMDLINEOPTIONTB$ + (OPTID$3 << (4ll & 63ll))) + 1ll) == 0ll) == (boolean)0ll) goto label$1008;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$1008:;
				label$1007:;
			}
			label$1006:;
			label$1005:;
			if( *(boolean*)((int64)(struct $18FBC_CMDLINE_OPTION*)CMDLINEOPTIONTB$ + (OPTID$3 << (4ll & 63ll))) == (boolean)0ll) goto label$1010;
			{
				*(int64*)&FBC$ = OPTID$3;
			}
			goto label$1009;
			label$1010:;
			{
				HANDLEOPT( OPTID$3, ARG$1, IS_SOURCE$1 );
			}
			label$1009:;
			if( IS_SOURCE$1 == 0ll) goto label$1012;
			{
				if( *(boolean*)(((int64)(struct $18FBC_CMDLINE_OPTION*)CMDLINEOPTIONTB$ + (OPTID$3 << (4ll & 63ll))) + 2ll) == (boolean)0ll) goto label$1014;
				{
					FBRESTARTBEGINREQUEST( 2ll );
				}
				label$1014:;
				label$1013:;
				if( *(int64*)(((int64)(struct $18FBC_CMDLINE_OPTION*)CMDLINEOPTIONTB$ + (OPTID$3 << (4ll & 63ll))) + 8ll) == 0ll) goto label$1016;
				{
					FBRESTARTBEGINREQUEST( 8ll );
				}
				label$1016:;
				label$1015:;
			}
			label$1012:;
			label$1011:;
		}
		goto label$998;
		label$999:;
		if( (uint64)(int64)TMP$519$2 != 64ull) goto label$1017;
		label$1018:;
		{
			static int64 RECLEVEL$3 = 0ll;
			if( RECLEVEL$3 <= 128ll) goto label$1020;
			{
				ERRREPORTEX( 27ll, (char*)*(char**)ARG$1, -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1020:;
			label$1019:;
			int64 vr$17 = fb_StrLen( (void*)ARG$1, -1ll );
			FBSTRING* vr$19 = fb_RIGHT( (FBSTRING*)ARG$1, vr$17 + -1ll );
			fb_StrAssign( (void*)ARG$1, -1ll, (void*)vr$19, -1ll, 0 );
			int64 vr$20 = fb_StrLen( (void*)ARG$1, -1ll );
			if( vr$20 != 0ll) goto label$1022;
			{
				HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
			}
			label$1022:;
			label$1021:;
			RECLEVEL$3 = RECLEVEL$3 + 1ll;
			PARSEARGSFROMFILE( ARG$1, IS_SOURCE$1 );
			RECLEVEL$3 = RECLEVEL$3 + -1ll;
		}
		goto label$998;
		label$1017:;
		{
			FBSTRING EXT$3;
			FBSTRING* vr$24 = HGETFILEEXT( (char*)*(char**)ARG$1 );
			fb_StrInit( (void*)&EXT$3, -1ll, (void*)vr$24, -1ll, 0 );
			{
				int32 vr$27 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"bas", 4ll );
				if( (int64)vr$27 != 0ll) goto label$1025;
				label$1026:;
				{
					HADDBAS( ARG$1 );
				}
				goto label$1024;
				label$1025:;
				int32 vr$30 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"o", 2ll );
				if( (int64)vr$30 != 0ll) goto label$1027;
				label$1028:;
				{
					FBCADDOBJ( ARG$1 );
				}
				goto label$1024;
				label$1027:;
				int32 vr$33 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"a", 2ll );
				if( (int64)vr$33 != 0ll) goto label$1029;
				label$1030:;
				{
					STRLISTAPPEND( (struct $5TLIST*)((uint8*)&FBC$ + 464ll), ARG$1 );
				}
				goto label$1024;
				label$1029:;
				int32 vr$37 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"rc", 3ll );
				if( (int64)vr$37 == 0ll) goto label$1032;
				label$1033:;
				int32 vr$40 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"res", 4ll );
				if( (int64)vr$40 != 0ll) goto label$1031;
				label$1032:;
				{
					void* vr$43 = LISTNEWNODE( (struct $5TLIST*)((uint8*)&FBC$ + 208ll) );
					HSETIOFILE( (struct $9FBCIOFILE*)vr$43, ARG$1, -1ll );
				}
				goto label$1024;
				label$1031:;
				int32 vr$45 = fb_StrCompare( (void*)&EXT$3, -1ll, (void*)"xpm", 4ll );
				if( (int64)vr$45 != 0ll) goto label$1034;
				label$1035:;
				{
					int64 vr$48 = fb_StrLen( (void*)((uint8*)&FBC$ + 272ll), -1ll );
					if( vr$48 <= 0ll) goto label$1037;
					{
						HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
					}
					label$1037:;
					label$1036:;
					HSETIOFILE( (struct $9FBCIOFILE*)((uint8*)&FBC$ + 272ll), ARG$1, -1ll );
				}
				goto label$1024;
				label$1034:;
				{
					HFATALINVALIDOPTION( ARG$1, IS_SOURCE$1 );
				}
				label$1038:;
				label$1024:;
			}
			fb_StrDelete( (FBSTRING*)&EXT$3 );
		}
		label$1023:;
		label$998:;
	}
	label$991:;
}

static void PARSEARGSFROMFILE( FBSTRING* FILENAME$1, int64 IS_SOURCE$1 )
{
	label$1059:;
	int64 F$1;
	int32 vr$0 = fb_FileFree(  );
	F$1 = (int64)vr$0;
	int32 vr$3 = fb_FileOpen( (FBSTRING*)FILENAME$1, 2u, 0u, 0u, (int32)F$1, 0 );
	if( (int64)vr$3 == 0ll) goto label$1062;
	{
		ERRREPORTEX( 26ll, (char*)*(char**)FILENAME$1, -1ll, 1ll, (char*)0ull );
		FBCEND( 1ll );
	}
	label$1062:;
	label$1061:;
	FBSTRING ARGS$1;
	__builtin_memset( &ARGS$1, 0, 24ll );
	label$1063:;
	int32 vr$8 = fb_FileEof( (int32)F$1 );
	if( (int64)vr$8 != 0ll) goto label$1064;
	{
		fb_FileLineInput( (int32)F$1, (void*)&ARGS$1, -1ll, 0 );
		FBSTRING* vr$13 = fb_TRIM( (FBSTRING*)&ARGS$1 );
		fb_StrAssign( (void*)&ARGS$1, -1ll, (void*)vr$13, -1ll, 0 );
		FBCPARSEARGSFROMSTRING( (char*)*(char**)&ARGS$1, IS_SOURCE$1, -1ll );
	}
	goto label$1063;
	label$1064:;
	int32 vr$16 = fb_FileClose( (int32)F$1 );
	if( (int64)vr$16 == 0ll) goto label$1065;
	void* vr$18 = fb_ErrorThrowAt( 2972, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$18;
	label$1065:;
	fb_StrDelete( (FBSTRING*)&ARGS$1 );
	label$1060:;
}

static int64 HTARGETNEEDSPIC( void )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1066:;
	fb$result$1 = 0ll;
	int64 vr$1 = FBGETCPUFAMILY(  );
	if( vr$1 == 0ll) goto label$1069;
	{
		{
			uint64 TMP$528$3;
			int64 vr$2 = FBGETOPTION( 3ll );
			TMP$528$3 = (uint64)vr$2;
			goto label$1071;
			label$1072:;
			{
				fb$result$1 = -1ll;
			}
			goto label$1070;
			label$1071:;
			static const void* tmp$882[10ll] = {
				&&label$1072,
				&&label$1072,
				&&label$1070,
				&&label$1070,
				&&label$1072,
				&&label$1072,
				&&label$1072,
				&&label$1072,
				&&label$1070,
				&&label$1072,
			};
			if( (TMP$528$3 - 2ull) > 9ull ) goto label$1070;
			goto *tmp$882[TMP$528$3 - 2ull];
			label$1070:;
		}
	}
	goto label$1068;
	label$1069:;
	{
		int64 vr$3 = FBGETOPTION( 3ll );
		if( vr$3 != 3ll) goto label$1074;
		{
			fb$result$1 = -1ll;
		}
		label$1074:;
		label$1073:;
	}
	label$1068:;
	label$1067:;
	return fb$result$1;
}

static void HPARSEARGS( int64 ARGC$1, char** ARGV$1 )
{
	label$1075:;
	*(int64*)&FBC$ = -1ll;
	FBSTRING ARG$1;
	__builtin_memset( &ARG$1, 0, 24ll );
	{
		int64 I$2;
		I$2 = 1ll;
		int64 TMP$529$2;
		TMP$529$2 = ARGC$1 + -1ll;
		goto label$1077;
		label$1080:;
		{
			fb_StrAssign( (void*)&ARG$1, -1ll, *(void**)((uint8*)ARGV$1 + (I$2 << (3ll & 63ll))), 0ll, 0 );
			HANDLEARG( &ARG$1, 0ll, 0ll );
		}
		label$1078:;
		I$2 = I$2 + 1ll;
		label$1077:;
		if( I$2 <= TMP$529$2) goto label$1080;
		label$1079:;
	}
	if( *(int64*)&FBC$ < 0ll) goto label$1082;
	{
		FBSTRING TMP$530$2;
		__builtin_memset( &TMP$530$2, 0, 24ll );
		fb_StrAssign( (void*)&TMP$530$2, -1ll, *(void**)((uint8*)((uint8*)ARGV$1 + (ARGC$1 << (3ll & 63ll))) + -8ll), 0ll, 0 );
		HFATALINVALIDOPTION( &TMP$530$2, 0ll );
		fb_StrDelete( (FBSTRING*)&TMP$530$2 );
	}
	label$1082:;
	label$1081:;
	fb_StrDelete( (FBSTRING*)&ARG$1 );
	label$1076:;
}

static void HCHECKARGS( void )
{
	label$1083:;
	HCHECKWAITINGOBJFILE(  );
	{
		int64 TMP$531$2;
		int64 vr$0 = FBGETOPTION( 5ll );
		TMP$531$2 = vr$0;
		if( TMP$531$2 != 0ll) goto label$1086;
		label$1087:;
		{
			int64 vr$1 = FBGETOPTION( 7ll );
			if( vr$1 < 1ll) goto label$1089;
			{
				ERRREPORTEX( 284ll, (char*)"", -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1089:;
			label$1088:;
		}
		goto label$1085;
		label$1086:;
		if( TMP$531$2 != 1ll) goto label$1090;
		label$1091:;
		{
			int64 vr$2 = FBGETCPUFAMILY(  );
			int64 vr$4 = FBGETCPUFAMILY(  );
			if( ((int64)-(vr$2 != 0ll) & (int64)-(vr$4 != 1ll)) == 0ll) goto label$1093;
			{
				ERRREPORTEX( 330ll, (char*)"", -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1093:;
			label$1092:;
		}
		goto label$1085;
		label$1090:;
		if( TMP$531$2 != 2ll) goto label$1094;
		label$1095:;
		{
			int64 vr$7 = FBGETCPUFAMILY(  );
			int64 vr$9 = FBGETCPUFAMILY(  );
			if( ((int64)-(vr$7 != 2ll) & (int64)-(vr$9 != 3ll)) == 0ll) goto label$1097;
			{
				ERRREPORTEX( 331ll, (char*)"", -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1097:;
			label$1096:;
		}
		label$1094:;
		label$1085:;
	}
	if( *(int64*)((uint8*)&FBC$ + 48ll) < 0ll) goto label$1099;
	{
		FBSETOPTION( 4ll, *(int64*)((uint8*)&FBC$ + 48ll) );
	}
	label$1099:;
	label$1098:;
	int64 vr$12 = FBGETOPTION( 5ll );
	int64 vr$14 = FBGETOPTION( 4ll );
	if( ((int64)-(vr$12 == 2ll) & (int64)-(vr$14 < 17ll)) == 0ll) goto label$1101;
	{
		FBSETOPTION( 4ll, 17ll );
	}
	label$1101:;
	label$1100:;
	int64 vr$17 = FBGETOPTION( 3ll );
	int64 vr$19 = FBGETCPUFAMILY(  );
	if( ((int64)-(vr$17 == 4ll) & (int64)-(vr$19 != 0ll)) == 0ll) goto label$1103;
	{
		char* vr$22 = FBGETFBCARCH(  );
		ERRREPORTEX( 82ll, (char*)vr$22, -1ll, 1ll, (char*)0ull );
		FBCEND( 1ll );
	}
	label$1103:;
	label$1102:;
	int64 vr$23 = FBGETOPTION( 0ll );
	int64 vr$25 = FBGETOPTION( 3ll );
	if( ((int64)-(vr$23 == 2ll) | (int64)-(vr$25 == 3ll)) == 0ll) goto label$1105;
	{
		int64 vr$28 = HTARGETNEEDSPIC(  );
		if( vr$28 == 0ll) goto label$1107;
		{
			FBSETOPTION( 38ll, -1ll );
		}
		label$1107:;
		label$1106:;
	}
	label$1105:;
	label$1104:;
	int64 vr$29 = FBGETOPTION( 38ll );
	if( vr$29 == 0ll) goto label$1109;
	{
		int64 vr$30 = HTARGETNEEDSPIC(  );
		if( vr$30 != 0ll) goto label$1111;
		{
			ERRREPORTEX( 86ll, (char*)"", -1ll, 1ll, (char*)0ull );
		}
		label$1111:;
		label$1110:;
	}
	label$1109:;
	label$1108:;
	int64 vr$31 = FBGETCPUFAMILY(  );
	int64 vr$33 = FBGETOPTION( 3ll );
	if( ((int64)-(vr$31 == 0ll) & (int64)-(vr$33 != 10ll)) == 0ll) goto label$1113;
	{
		FBSETOPTION( 2ll, 0ll );
	}
	goto label$1112;
	label$1113:;
	{
		FBSETOPTION( 2ll, 1ll );
	}
	label$1112:;
	int64 vr$36 = FBGETOPTION( 2ll );
	int64 vr$38 = FBGETOPTION( 38ll );
	if( ((int64)-(vr$36 == 0ll) & vr$38) == 0ll) goto label$1115;
	{
		FBSETOPTION( 2ll, 1ll );
	}
	label$1115:;
	label$1114:;
	if( *(int64*)((uint8*)&FBC$ + 40ll) < 0ll) goto label$1117;
	{
		FBSETOPTION( 2ll, *(int64*)((uint8*)&FBC$ + 40ll) );
	}
	label$1117:;
	label$1116:;
	int64 vr$40 = FBGETOPTION( 2ll );
	int64 vr$42 = FBGETCPUFAMILY(  );
	int64 vr$45 = FBGETOPTION( 2ll );
	int64 vr$47 = FBGETCPUFAMILY(  );
	if( (((int64)-(vr$40 == 0ll) & (int64)-(vr$42 != 0ll)) | ((int64)-(vr$45 == 4ll) & (int64)-(vr$47 != 1ll))) == 0ll) goto label$1119;
	{
		char* vr$51 = FBGETFBCARCH(  );
		ERRREPORTEX( 83ll, (char*)vr$51, -1ll, 1ll, (char*)0ull );
		FBCEND( 1ll );
	}
	label$1119:;
	label$1118:;
	int64 vr$52 = FBGETOPTION( 2ll );
	int64 vr$54 = FBGETOPTION( 38ll );
	if( ((int64)-(vr$52 == 0ll) & vr$54) == 0ll) goto label$1121;
	{
		ERRREPORTEX( 85ll, (char*)"", -1ll, 1ll, (char*)0ull );
		FBCEND( 1ll );
	}
	label$1121:;
	label$1120:;
	{
		uint64 TMP$532$2;
		int64 vr$56 = FBGETOPTION( 3ll );
		TMP$532$2 = (uint64)vr$56;
		goto label$1123;
		label$1124:;
		{
		}
		goto label$1122;
		label$1125:;
		{
			struct $9FBCIOFILE* RC$3;
			void* vr$58 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 208ll) );
			RC$3 = (struct $9FBCIOFILE*)vr$58;
			if( RC$3 == (struct $9FBCIOFILE*)0ull) goto label$1127;
			{
				ERRREPORTEX( 291ll, (char*)*(char**)RC$3, -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1127:;
			label$1126:;
		}
		goto label$1122;
		label$1123:;
		static const void* tmp$883[6ll] = {
			&&label$1124,
			&&label$1124,
			&&label$1125,
			&&label$1125,
			&&label$1125,
			&&label$1124,
		};
		if( TMP$532$2 > 5ull ) goto label$1125;
		goto *tmp$883[TMP$532$2 - 0ull];
		label$1122:;
	}
	{
		uint64 TMP$533$2;
		int64 vr$60 = FBGETOPTION( 3ll );
		TMP$533$2 = (uint64)vr$60;
		goto label$1129;
		label$1130:;
		{
		}
		goto label$1128;
		label$1131:;
		{
			int64 vr$62 = fb_StrLen( (void*)((uint8*)&FBC$ + 272ll), -1ll );
			if( vr$62 <= 0ll) goto label$1133;
			{
				ERRREPORTEX( 291ll, (char*)*(char**)((uint8*)&FBC$ + 272ll), -1ll, 1ll, (char*)0ull );
				FBCEND( 1ll );
			}
			label$1133:;
			label$1132:;
		}
		goto label$1128;
		label$1129:;
		static const void* tmp$884[10ll] = {
			&&label$1130,
			&&label$1131,
			&&label$1131,
			&&label$1131,
			&&label$1130,
			&&label$1130,
			&&label$1130,
			&&label$1130,
			&&label$1130,
			&&label$1130,
		};
		if( (TMP$533$2 - 2ull) > 9ull ) goto label$1131;
		goto *tmp$884[TMP$533$2 - 2ull];
		label$1128:;
	}
	int64 vr$63 = FBGETOPTION( 3ll );
	int64 vr$65 = FBGETOPTION( 2ll );
	int64 vr$68 = FBGETOPTION( 2ll );
	if( (((int64)-(vr$63 == 10ll) & (int64)-(vr$65 != 0ll)) & (int64)-(vr$68 != 4ll)) == 0ll) goto label$1135;
	{
		FBSETOPTION( 9ll, 1ll );
	}
	label$1135:;
	label$1134:;
	if( *(int64*)((uint8*)&FBC$ + 64ll) < 0ll) goto label$1137;
	{
		{
			int64 TMP$534$3;
			int64 vr$71 = FBGETCPUFAMILY(  );
			TMP$534$3 = vr$71;
			if( TMP$534$3 == 0ll) goto label$1140;
			label$1141:;
			if( TMP$534$3 != 1ll) goto label$1139;
			label$1140:;
			{
			}
			goto label$1138;
			label$1139:;
			{
				FBSTRING TMP$535$4;
				__builtin_memset( &TMP$535$4, 0, 24ll );
				FBSTRING* vr$73 = FBGETTARGETID(  );
				fb_StrAssign( (void*)&TMP$535$4, -1ll, (void*)vr$73, -1ll, 0 );
				ERRREPORTEX( 319ll, (char*)*(char**)&TMP$535$4, -1ll, 1ll, (char*)0ull );
				fb_StrDelete( (FBSTRING*)&TMP$535$4 );
			}
			label$1142:;
			label$1138:;
		}
		{
			int64 TMP$536$3;
			int64 vr$76 = FBGETOPTION( 2ll );
			TMP$536$3 = vr$76;
			if( TMP$536$3 == 0ll) goto label$1145;
			label$1146:;
			if( TMP$536$3 != 4ll) goto label$1144;
			label$1145:;
			{
				if( *(int64*)((uint8*)&FBC$ + 64ll) == 0ll) goto label$1148;
				{
					ERRREPORTEX( 84ll, (char*)"", -1ll, 1ll, (char*)0ull );
				}
				label$1148:;
				label$1147:;
			}
			label$1144:;
			label$1143:;
		}
		FBSETOPTION( 9ll, *(int64*)((uint8*)&FBC$ + 64ll) );
	}
	label$1137:;
	label$1136:;
	FBSETOPTION( 39ll, -1ll );
	label$1084:;
}

static void FBCDETERMINEPREFIX( void )
{
	label$1149:;
	int64 vr$1 = fb_StrLen( (void*)((uint8*)&FBC$ + 2776ll), 261ll );
	if( vr$1 != 0ll) goto label$1152;
	{
		FBSTRING TMP$537$2;
		FBSTRING TMP$538$2;
		FBSTRING TMP$541$2;
		__builtin_memset( &TMP$537$2, 0, 24ll );
		FBSTRING* vr$3 = fb_ExePath(  );
		fb_StrAssign( (void*)&TMP$537$2, -1ll, (void*)vr$3, -1ll, 0 );
		FBSTRING* vr$6 = PATHSTRIPDIV( &TMP$537$2 );
		__builtin_memset( &TMP$538$2, 0, 24ll );
		FBSTRING* vr$9 = fb_StrConcat( &TMP$538$2, (void*)vr$6, -1ll, (void*)"/", 2ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)vr$9, -1ll, 0 );
		fb_StrDelete( (FBSTRING*)&TMP$537$2 );
		__builtin_memset( &TMP$541$2, 0, 24ll );
		FBSTRING* vr$15 = fb_StrConcat( &TMP$541$2, (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)"../", 4ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)vr$15, -1ll, 0 );
	}
	goto label$1151;
	label$1152:;
	{
		FBSTRING TMP$542$2;
		FBSTRING TMP$543$2;
		__builtin_memset( &TMP$542$2, 0, 24ll );
		fb_StrAssign( (void*)&TMP$542$2, -1ll, (void*)((uint8*)&FBC$ + 2776ll), 261ll, 0 );
		FBSTRING* vr$21 = PATHSTRIPDIV( &TMP$542$2 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)&TMP$542$2, -1ll, 0 );
		__builtin_memset( &TMP$543$2, 0, 24ll );
		FBSTRING* vr$26 = fb_StrConcat( &TMP$543$2, (void*)vr$21, -1ll, (void*)"/", 2ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)vr$26, -1ll, 0 );
		fb_StrDelete( (FBSTRING*)&TMP$542$2 );
	}
	label$1151:;
	label$1150:;
}

static void FBCSETUPCOMPILERPATHS( void )
{
	FBSTRING TMP$552$1;
	FBSTRING TMP$553$1;
	FBSTRING TMP$554$1;
	FBSTRING TMP$555$1;
	FBSTRING TMP$556$1;
	FBSTRING TMP$557$1;
	FBSTRING TMP$558$1;
	FBSTRING TMP$559$1;
	label$1153:;
	FBSTRING TARGETID$1;
	FBSTRING* vr$0 = FBGETTARGETID(  );
	fb_StrInit( (void*)&TARGETID$1, -1ll, (void*)vr$0, -1ll, 0 );
	FBSTRING FBNAME$1;
	__builtin_memset( &FBNAME$1, 0, 24ll );
	fb_StrAssign( (void*)&FBNAME$1, -1ll, (void*)"freebasic", 10ll, 0 );
	FBSTRING LIBDIRNAME$1;
	fb_StrInit( (void*)&LIBDIRNAME$1, -1ll, (void*)"lib", 4ll, 0 );
	int64 vr$6 = fb_StrLen( (void*)((uint8*)&FBC$ + 3820ll), 261ll );
	if( vr$6 <= 0ll) goto label$1156;
	{
		FBSTRING TMP$546$2;
		FBSTRING TMP$547$2;
		FBSTRING TMP$548$2;
		__builtin_memset( &TMP$546$2, 0, 24ll );
		FBSTRING* vr$11 = fb_StrConcat( &TMP$546$2, (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)"bin", 4ll );
		__builtin_memset( &TMP$547$2, 0, 24ll );
		FBSTRING* vr$14 = fb_StrConcat( &TMP$547$2, (void*)vr$11, -1ll, (void*)"/", 2ll );
		__builtin_memset( &TMP$548$2, 0, 24ll );
		FBSTRING* vr$17 = fb_StrConcat( &TMP$548$2, (void*)vr$14, -1ll, (void*)((uint8*)&FBC$ + 3820ll), 261ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 3037ll), 261ll, (void*)vr$17, -1ll, 0 );
	}
	goto label$1155;
	label$1156:;
	{
		FBSTRING TMP$549$2;
		FBSTRING TMP$550$2;
		FBSTRING TMP$551$2;
		__builtin_memset( &TMP$549$2, 0, 24ll );
		FBSTRING* vr$23 = fb_StrConcat( &TMP$549$2, (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)"bin", 4ll );
		__builtin_memset( &TMP$550$2, 0, 24ll );
		FBSTRING* vr$26 = fb_StrConcat( &TMP$550$2, (void*)vr$23, -1ll, (void*)"/", 2ll );
		__builtin_memset( &TMP$551$2, 0, 24ll );
		FBSTRING* vr$29 = fb_StrConcat( &TMP$551$2, (void*)vr$26, -1ll, (void*)((uint8*)&FBC$ + 2225ll), 129ll );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 3037ll), 261ll, (void*)vr$29, -1ll, 0 );
	}
	label$1155:;
	__builtin_memset( &TMP$552$1, 0, 24ll );
	FBSTRING* vr$35 = fb_StrConcat( &TMP$552$1, (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)"include", 8ll );
	__builtin_memset( &TMP$553$1, 0, 24ll );
	FBSTRING* vr$38 = fb_StrConcat( &TMP$553$1, (void*)vr$35, -1ll, (void*)"/", 2ll );
	__builtin_memset( &TMP$554$1, 0, 24ll );
	FBSTRING* vr$41 = fb_StrConcat( &TMP$554$1, (void*)vr$38, -1ll, (void*)&FBNAME$1, -1ll );
	fb_StrAssign( (void*)((uint8*)&FBC$ + 3298ll), 261ll, (void*)vr$41, -1ll, 0 );
	__builtin_memset( &TMP$555$1, 0, 24ll );
	FBSTRING* vr$49 = fb_StrConcat( &TMP$555$1, (void*)((uint8*)&FBC$ + 2776ll), 261ll, (void*)&LIBDIRNAME$1, -1ll );
	__builtin_memset( &TMP$556$1, 0, 24ll );
	FBSTRING* vr$52 = fb_StrConcat( &TMP$556$1, (void*)vr$49, -1ll, (void*)"/", 2ll );
	__builtin_memset( &TMP$557$1, 0, 24ll );
	FBSTRING* vr$55 = fb_StrConcat( &TMP$557$1, (void*)vr$52, -1ll, (void*)&FBNAME$1, -1ll );
	__builtin_memset( &TMP$558$1, 0, 24ll );
	FBSTRING* vr$58 = fb_StrConcat( &TMP$558$1, (void*)vr$55, -1ll, (void*)"/", 2ll );
	__builtin_memset( &TMP$559$1, 0, 24ll );
	FBSTRING* vr$61 = fb_StrConcat( &TMP$559$1, (void*)vr$58, -1ll, (void*)&TARGETID$1, -1ll );
	fb_StrAssign( (void*)((uint8*)&FBC$ + 3559ll), 261ll, (void*)vr$61, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&LIBDIRNAME$1 );
	fb_StrDelete( (FBSTRING*)&FBNAME$1 );
	fb_StrDelete( (FBSTRING*)&TARGETID$1 );
	label$1154:;
}

static void FBCPRINTTARGETINFO( void )
{
	FBSTRING TMP$561$1;
	FBSTRING TMP$562$1;
	label$1157:;
	FBSTRING S$1;
	FBSTRING* vr$0 = FBGETTARGETID(  );
	fb_StrInit( (void*)&S$1, -1ll, (void*)vr$0, -1ll, 0 );
	char* vr$2 = FBGETFBCARCH(  );
	__builtin_memset( &TMP$561$1, 0, 24ll );
	FBSTRING* vr$5 = fb_StrConcat( &TMP$561$1, (void*)", ", 3ll, (void*)vr$2, 0ll );
	__builtin_memset( &TMP$562$1, 0, 24ll );
	FBSTRING* vr$9 = fb_StrConcat( &TMP$562$1, (void*)&S$1, -1ll, (void*)vr$5, -1ll );
	fb_StrAssign( (void*)&S$1, -1ll, (void*)vr$9, -1ll, 0 );
	fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)", ", 3ll, 0 );
	int64 vr$12 = FBGETBITS(  );
	FBSTRING* vr$13 = fb_LongintToStr( vr$12 );
	fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)vr$13, -1ll, 0 );
	fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)"bit", 4ll, 0 );
	int64 vr$17 = fb_StrLen( (void*)((uint8*)&FBC$ + 2096ll), 129ll );
	if( vr$17 <= 0ll) goto label$1160;
	{
		fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)" (", 3ll, 0 );
		fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)((uint8*)&FBC$ + 2096ll), 129ll, 0 );
		fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)")", 2ll, 0 );
	}
	label$1160:;
	label$1159:;
	FBSTRING* vr$22 = fb_StrAllocTempDescZEx( (char*)"target:", 7ll );
	fb_PrintString( 0, (FBSTRING*)vr$22, 2 );
	fb_PrintString( 0, (FBSTRING*)&S$1, 1 );
	FBSTRING* vr$24 = fb_StrAllocTempDescZEx( (char*)"backend:", 8ll );
	fb_PrintString( 0, (FBSTRING*)vr$24, 2 );
	int64 vr$25 = FBGETOPTION( 2ll );
	FBSTRING* vr$26 = FBGETBACKENDNAME( vr$25 );
	fb_PrintString( 0, (FBSTRING*)vr$26, 1 );
	fb_StrDelete( (FBSTRING*)&S$1 );
	label$1158:;
}

static void FBCDETERMINEMAINNAME( void )
{
	label$1161:;
	int64 vr$1 = fb_StrLen( (void*)((uint8*)&FBC$ + 1229ll), 261ll );
	if( vr$1 != 0ll) goto label$1164;
	{
		FBSTRING TMP$569$2;
		struct $9FBCIOFILE* M$2;
		void* vr$3 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
		M$2 = (struct $9FBCIOFILE*)vr$3;
		if( M$2 == (struct $9FBCIOFILE*)0ull) goto label$1166;
		{
			fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)M$2, -1ll, 0 );
		}
		goto label$1165;
		label$1166:;
		{
			FBSTRING* OBJF$3;
			void* vr$8 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
			OBJF$3 = (FBSTRING*)vr$8;
			if( OBJF$3 == (FBSTRING*)0ull) goto label$1168;
			{
				fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)OBJF$3, -1ll, 0 );
			}
			goto label$1167;
			label$1168:;
			{
				fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)"unnamed", 8ll, 0 );
			}
			label$1167:;
		}
		label$1165:;
		__builtin_memset( &TMP$569$2, 0, 24ll );
		fb_StrAssign( (void*)&TMP$569$2, -1ll, (void*)((uint8*)&FBC$ + 1229ll), 261ll, 0 );
		FBSTRING* vr$15 = HSTRIPEXT( &TMP$569$2 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)&TMP$569$2, -1ll, 0 );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 1229ll), 261ll, (void*)vr$15, -1ll, 0 );
		fb_StrDelete( (FBSTRING*)&TMP$569$2 );
	}
	label$1164:;
	label$1163:;
	label$1162:;
}

static FBSTRING* HGETASMNAME( struct $9FBCIOFILE* MODULE$1, int64 STAGE$1 )
{
	FBSTRING TMP$574$1;
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$1169:;
	char* EXT$1;
	FBSTRING ASMFILE$1;
	__builtin_memset( &ASMFILE$1, 0, 24ll );
	FBSTRING* vr$3 = HSTRIPEXT( *(FBSTRING**)((uint8*)MODULE$1 + 24ll) );
	fb_StrAssign( (void*)&ASMFILE$1, -1ll, (void*)vr$3, -1ll, 0 );
	int64 vr$5 = FBGETOPTION( 3ll );
	if( vr$5 == 12ll) goto label$1172;
	{
		EXT$1 = (char*)".asm";
	}
	goto label$1171;
	label$1172:;
	{
		EXT$1 = (char*)".o";
	}
	label$1171:;
	if( STAGE$1 != 1ll) goto label$1174;
	{
		{
			int64 TMP$571$3;
			int64 vr$6 = FBGETOPTION( 2ll );
			TMP$571$3 = vr$6;
			if( TMP$571$3 == 1ll) goto label$1177;
			label$1178:;
			if( TMP$571$3 != 2ll) goto label$1176;
			label$1177:;
			{
				EXT$1 = (char*)".c";
			}
			goto label$1175;
			label$1176:;
			if( TMP$571$3 != 3ll) goto label$1179;
			label$1180:;
			{
				EXT$1 = (char*)".ll";
			}
			label$1179:;
			label$1175:;
		}
	}
	label$1174:;
	label$1173:;
	__builtin_memset( &TMP$574$1, 0, 24ll );
	FBSTRING* vr$10 = fb_StrConcat( &TMP$574$1, (void*)&ASMFILE$1, -1ll, (void*)EXT$1, 0ll );
	fb_StrAssign( (void*)&ASMFILE$1, -1ll, (void*)vr$10, -1ll, 0 );
	fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)&ASMFILE$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&ASMFILE$1 );
	label$1170:;
	FBSTRING* vr$16 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$16;
}

static void HCOMPILEBAS( struct $9FBCIOFILE* MODULE$1, int64 IS_MAIN$1, int64 IS_FBCTINF$1, int64 MODULE_COUNT$1 )
{
	label$1181:;
	int64 PREVLANG$1;
	int64 PREVOUTTYPE$1;
	FBSTRING ASMFILE$1;
	__builtin_memset( &ASMFILE$1, 0, 24ll );
	FBSTRING PPONLYFILE$1;
	__builtin_memset( &PPONLYFILE$1, 0, 24ll );
	FBSTRING* vr$2 = HGETASMNAME( MODULE$1, 1ll );
	fb_StrAssign( (void*)&ASMFILE$1, -1ll, (void*)vr$2, -1ll, 0 );
	int64 vr$4 = FBGETOPTION( 1ll );
	if( vr$4 == 0ll) goto label$1184;
	{
		fb_StrAssign( (void*)&PPONLYFILE$1, -1ll, *(void**)((uint8*)MODULE$1 + 24ll), -1ll, 0 );
		if( *(int64*)((uint8*)MODULE$1 + 32ll) != 0ll) goto label$1186;
		{
			FBSTRING TMP$576$3;
			FBSTRING* vr$9 = HSTRIPEXT( &PPONLYFILE$1 );
			__builtin_memset( &TMP$576$3, 0, 24ll );
			FBSTRING* vr$12 = fb_StrConcat( &TMP$576$3, (void*)vr$9, -1ll, (void*)".pp.bas", 8ll );
			fb_StrAssign( (void*)&PPONLYFILE$1, -1ll, (void*)vr$12, -1ll, 0 );
		}
		label$1186:;
		label$1185:;
	}
	label$1184:;
	label$1183:;
	if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1188;
	{
		FBSTRING* vr$14 = fb_StrAllocTempDescZEx( (char*)"compiling: ", 11ll );
		fb_PrintString( 0, (FBSTRING*)vr$14, 2 );
		fb_PrintString( 0, (FBSTRING*)MODULE$1, 0 );
		FBSTRING* vr$17 = fb_StrAllocTempDescZEx( (char*)" -o ", 4ll );
		fb_PrintString( 0, (FBSTRING*)vr$17, 0 );
		fb_PrintString( 0, (FBSTRING*)&ASMFILE$1, 0 );
		int64 vr$19 = FBGETOPTION( 1ll );
		if( vr$19 == 0ll) goto label$1190;
		{
			FBSTRING TMP$580$3;
			__builtin_memset( &TMP$580$3, 0, 24ll );
			FBSTRING* vr$23 = fb_StrConcat( &TMP$580$3, (void*)" -pp ", 6ll, (void*)&PPONLYFILE$1, -1ll );
			fb_PrintString( 0, (FBSTRING*)vr$23, 0 );
		}
		label$1190:;
		label$1189:;
		if( IS_MAIN$1 == 0ll) goto label$1192;
		{
			FBSTRING* vr$24 = fb_StrAllocTempDescZEx( (char*)" (main module)", 14ll );
			fb_PrintString( 0, (FBSTRING*)vr$24, 0 );
		}
		goto label$1191;
		label$1192:;
		if( IS_FBCTINF$1 == 0ll) goto label$1193;
		{
			FBSTRING* vr$25 = fb_StrAllocTempDescZEx( (char*)" (FB compile-time info)", 23ll );
			fb_PrintString( 0, (FBSTRING*)vr$25, 0 );
		}
		label$1193:;
		label$1191:;
		fb_PrintVoid( 0, 1 );
	}
	label$1188:;
	label$1187:;
	int64 vr$26 = FBGETOPTION( 12ll );
	if( vr$26 == -1ll) goto label$1195;
	{
		int64 vr$27 = FBGETOPTION( 12ll );
		FBSETOPTION( 10ll, vr$27 );
	}
	label$1195:;
	label$1194:;
	int64 vr$28 = FBGETOPTION( 10ll );
	PREVLANG$1 = vr$28;
	int64 vr$29 = FBGETOPTION( 0ll );
	PREVOUTTYPE$1 = vr$29;
	if( IS_FBCTINF$1 == 0ll) goto label$1197;
	{
		FBSETOPTION( 0ll, 3ll );
	}
	label$1197:;
	label$1196:;
	label$1198:;
	{
		int64 vr$31 = FBGETOPTION( 2ll );
		int64 vr$33 = FBGETOPTION( 2ll );
		if( (~(*(int64*)((uint8*)&FBC$ + 80ll)) & (((int64)-(vr$31 != 0ll) & (int64)-(vr$33 != 4ll)) | ~(*(int64*)((uint8*)&FBC$ + 96ll)))) == 0ll) goto label$1202;
		{
			FBCADDTEMP( &ASMFILE$1 );
		}
		goto label$1201;
		label$1202:;
		if( MODULE_COUNT$1 != 1ll) goto label$1203;
		{
			int64 vr$40 = FBRESTARTGETCOUNT(  );
			if( vr$40 <= 0ll) goto label$1205;
			{
				FBCREMOVETEMP( &ASMFILE$1 );
			}
			label$1205:;
			label$1204:;
		}
		label$1203:;
		label$1201:;
		FBINIT( IS_MAIN$1, (char*)((uint8*)&FBC$ + 1490ll), MODULE_COUNT$1 );
		if( IS_FBCTINF$1 == 0ll) goto label$1207;
		{
			FBSETLIBS( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll) );
		}
		goto label$1206;
		label$1207:;
		{
			FBSETLIBS( (struct $7TSTRSET*)((uint8*)&FBC$ + 528ll), (struct $7TSTRSET*)((uint8*)&FBC$ + 616ll) );
		}
		label$1206:;
		FBCOMPILE( (char*)*(char**)MODULE$1, (char*)*(char**)&ASMFILE$1, &PPONLYFILE$1, IS_MAIN$1 );
		int64 vr$49 = ERRGETCOUNT(  );
		if( vr$49 <= 0ll) goto label$1209;
		{
			FBCEND( 1ll );
		}
		label$1209:;
		label$1208:;
		int64 vr$50 = FBSHOULDRESTART(  );
		if( vr$50 != 0ll) goto label$1211;
		{
			goto label$1199;
		}
		label$1211:;
		label$1210:;
		FBRESTARTENDREQUEST( 7ll );
		FBEND(  );
		int64 vr$51 = FBSHOULDRESTART(  );
		if( vr$51 == 0ll) goto label$1213;
		{
			int64 vr$52 = FBGETOPTION( 12ll );
			if( vr$52 != -1ll) goto label$1215;
			{
				FBSETOPTION( 10ll, PREVLANG$1 );
			}
			label$1215:;
			label$1214:;
			fb_StrDelete( (FBSTRING*)&PPONLYFILE$1 );
			fb_StrDelete( (FBSTRING*)&ASMFILE$1 );
			goto label$1182;
		}
		label$1213:;
		label$1212:;
	}
	label$1200:;
	goto label$1198;
	label$1199:;
	if( IS_FBCTINF$1 != 0ll) goto label$1217;
	{
		FBGETLIBS( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll) );
	}
	label$1217:;
	label$1216:;
	FBEND(  );
	if( IS_FBCTINF$1 == 0ll) goto label$1219;
	{
		FBSETOPTION( 0ll, PREVOUTTYPE$1 );
	}
	label$1219:;
	label$1218:;
	FBSETOPTION( 10ll, PREVLANG$1 );
	fb_StrDelete( (FBSTRING*)&PPONLYFILE$1 );
	fb_StrDelete( (FBSTRING*)&ASMFILE$1 );
	label$1182:;
}

static void HCOMPILEMODULES( void )
{
	label$1220:;
	int64 ISMAIN$1;
	int64 CHECKMAIN$1;
	FBSTRING MAINFILE$1;
	__builtin_memset( &MAINFILE$1, 0, 24ll );
	struct $9FBCIOFILE* MODULE$1;
	ISMAIN$1 = 0ll;
	{
		int64 TMP$583$2;
		int64 vr$1 = FBGETOPTION( 0ll );
		TMP$583$2 = vr$1;
		if( TMP$583$2 == 0ll) goto label$1224;
		label$1225:;
		if( TMP$583$2 != 2ll) goto label$1223;
		label$1224:;
		{
			CHECKMAIN$1 = -1ll;
		}
		goto label$1222;
		label$1223:;
		{
			CHECKMAIN$1 = *(int64*)((uint8*)&FBC$ + 1624ll);
		}
		label$1226:;
		label$1222:;
	}
	if( CHECKMAIN$1 == 0ll) goto label$1228;
	{
		FBSTRING* vr$3 = HSTRIPPATH( (char*)((uint8*)&FBC$ + 1229ll) );
		fb_StrAssign( (void*)&MAINFILE$1, -1ll, (void*)vr$3, -1ll, 0 );
	}
	label$1228:;
	label$1227:;
	void* vr$6 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
	MODULE$1 = (struct $9FBCIOFILE*)vr$6;
	if( MODULE$1 != (struct $9FBCIOFILE*)0ull) goto label$1230;
	{
		STRSETCOPY( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), (struct $7TSTRSET*)((uint8*)&FBC$ + 528ll) );
		STRSETCOPY( (struct $7TSTRSET*)((uint8*)&FBC$ + 880ll), (struct $7TSTRSET*)((uint8*)&FBC$ + 616ll) );
		fb_StrDelete( (FBSTRING*)&MAINFILE$1 );
		goto label$1221;
	}
	label$1230:;
	label$1229:;
	int64 MODULE_COUNT$1;
	MODULE_COUNT$1 = 0ll;
	label$1231:;
	{
		if( CHECKMAIN$1 == 0ll) goto label$1235;
		{
			FBSTRING TMP$584$3;
			__builtin_memset( &TMP$584$3, 0, 24ll );
			FBSTRING* vr$15 = HSTRIPEXT( (FBSTRING*)MODULE$1 );
			fb_StrAssign( (void*)&TMP$584$3, -1ll, (void*)vr$15, -1ll, 0 );
			FBSTRING* vr$17 = HSTRIPPATH( (char*)*(char**)&TMP$584$3 );
			int32 vr$19 = fb_StrCompare( (void*)&MAINFILE$1, -1ll, (void*)vr$17, -1ll );
			ISMAIN$1 = (int64)-((int64)vr$19 == 0ll);
			fb_StrDelete( (FBSTRING*)&TMP$584$3 );
		}
		label$1235:;
		label$1234:;
		MODULE_COUNT$1 = MODULE_COUNT$1 + 1ll;
		HCOMPILEBAS( MODULE$1, ISMAIN$1, 0ll, MODULE_COUNT$1 );
		int64 vr$24 = FBSHOULDRESTART(  );
		if( vr$24 == 0ll) goto label$1237;
		{
			fb_StrDelete( (FBSTRING*)&MAINFILE$1 );
			goto label$1221;
		}
		label$1237:;
		label$1236:;
		void* vr$26 = LISTGETNEXT( (void*)MODULE$1 );
		MODULE$1 = (struct $9FBCIOFILE*)vr$26;
	}
	label$1233:;
	if( MODULE$1 != (struct $9FBCIOFILE*)0ull) goto label$1231;
	label$1232:;
	fb_StrDelete( (FBSTRING*)&MAINFILE$1 );
	label$1221:;
}

static int64 HPARSEXPM( FBSTRING* XPMFILE$1, FBSTRING* CODE$1 )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1238:;
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"\x0A" "dim shared as zstring ptr ", 28ll, 0 );
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"fb_program_icon_data", 21ll, 0 );
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"(0 to ...) = _\x0A{ _\x0A", 20ll, 0 );
	int64 F$1;
	int32 vr$1 = fb_FileFree(  );
	F$1 = (int64)vr$1;
	int32 vr$4 = fb_FileOpen( (FBSTRING*)XPMFILE$1, 2u, 0u, 0u, (int32)F$1, 0 );
	if( (int64)vr$4 == 0ll) goto label$1241;
	{
		goto label$1239;
	}
	label$1241:;
	label$1240:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	fb_FileLineInput( (int32)F$1, (void*)&LN$1, -1ll, 0 );
	FBSTRING* vr$10 = fb_StrUcase2( (FBSTRING*)&LN$1, 0 );
	int32 vr$11 = fb_StrCompare( (void*)vr$10, -1ll, (void*)"/* XPM */", 10ll );
	if( (int64)vr$11 == 0ll) goto label$1243;
	{
		int32 vr$14 = fb_FileClose( (int32)F$1 );
		if( (int64)vr$14 == 0ll) goto label$1244;
		void* vr$16 = fb_ErrorThrowAt( 3603, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
		goto *vr$16;
		label$1244:;
		fb_StrDelete( (FBSTRING*)&LN$1 );
		goto label$1239;
	}
	label$1243:;
	label$1242:;
	int64 SAW_ROWS$1;
	SAW_ROWS$1 = 0ll;
	label$1245:;
	int32 vr$19 = fb_FileEof( (int32)F$1 );
	if( (int64)vr$19 != 0ll) goto label$1246;
	{
		fb_FileLineInput( (int32)F$1, (void*)&LN$1, -1ll, 0 );
		int64 vr$24 = fb_StrLen( (void*)&LN$1, -1ll );
		FBSTRING* vr$25 = fb_StrAllocTempDescZEx( (char*)"\x22", 1ll );
		int64 vr$27 = fb_StrInstr( 1ll, (FBSTRING*)&LN$1, (FBSTRING*)vr$25 );
		FBSTRING* vr$31 = fb_RIGHT( (FBSTRING*)&LN$1, (vr$24 - vr$27) + 1ll );
		fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$31, -1ll, 0 );
		FBSTRING* vr$33 = fb_StrAllocTempDescZEx( (char*)"\x22", 1ll );
		int64 vr$35 = fb_StrInstr( 2ll, (FBSTRING*)&LN$1, (FBSTRING*)vr$33 );
		FBSTRING* vr$37 = fb_LEFT( (FBSTRING*)&LN$1, vr$35 );
		fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$37, -1ll, 0 );
		int64 vr$40 = fb_StrLen( (void*)&LN$1, -1ll );
		if( vr$40 <= 0ll) goto label$1248;
		{
			FBSTRING TMP$591$3;
			if( SAW_ROWS$1 == 0ll) goto label$1250;
			{
				fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)", _\x0A", 5ll, 0 );
			}
			label$1250:;
			label$1249:;
			__builtin_memset( &TMP$591$3, 0, 24ll );
			FBSTRING* vr$44 = fb_StrConcat( &TMP$591$3, (void*)"\x09@", 3ll, (void*)&LN$1, -1ll );
			fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)vr$44, -1ll, 0 );
			SAW_ROWS$1 = -1ll;
		}
		label$1248:;
		label$1247:;
	}
	goto label$1245;
	label$1246:;
	int32 vr$46 = fb_FileClose( (int32)F$1 );
	if( (int64)vr$46 == 0ll) goto label$1251;
	void* vr$48 = fb_ErrorThrowAt( 3633, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$48;
	label$1251:;
	if( SAW_ROWS$1 != 0ll) goto label$1253;
	{
		fb_StrDelete( (FBSTRING*)&LN$1 );
		goto label$1239;
	}
	label$1253:;
	label$1252:;
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)" _ \x0A", 5ll, 0 );
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"}\x0A\x0A", 4ll, 0 );
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"extern as zstring ptr ptr fb_program_icon alias \x22" "fb_program_icon\x22\x0A", 67ll, 0 );
	fb_StrConcatByref( (void*)CODE$1, -1ll, (void*)"dim shared as zstring ptr ptr fb_program_icon = @fb_program_icon_data(0)\x0A", 74ll, 0 );
	fb$result$1 = -1ll;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$1239:;
	return fb$result$1;
}

static int64 HCOMPILEXPM( void )
{
	int64 TMP$602$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1254:;
	FBSTRING XPMFILE$1;
	__builtin_memset( &XPMFILE$1, 0, 24ll );
	FBSTRING CODE$1;
	__builtin_memset( &CODE$1, 0, 24ll );
	int64 FO$1;
	int64 vr$4 = fb_StrLen( (void*)((uint8*)&FBC$ + 272ll), -1ll );
	if( vr$4 != 0ll) goto label$1257;
	{
		fb$result$1 = -1ll;
		fb_StrDelete( (FBSTRING*)&CODE$1 );
		fb_StrDelete( (FBSTRING*)&XPMFILE$1 );
		goto label$1255;
	}
	label$1257:;
	label$1256:;
	fb_StrAssign( (void*)&XPMFILE$1, -1ll, (void*)((uint8*)&FBC$ + 272ll), -1ll, 0 );
	int64 vr$9 = fb_StrLen( *(void**)((uint8*)&FBC$ + 296ll), -1ll );
	if( vr$9 <= 0ll) goto label$1259;
	{
		FBSTRING* vr$10 = HSTRIPEXT( *(FBSTRING**)((uint8*)&FBC$ + 296ll) );
		fb_StrAssign( (void*)((uint8*)&FBC$ + 272ll), -1ll, (void*)vr$10, -1ll, 0 );
	}
	label$1259:;
	label$1258:;
	fb_StrConcatByref( (void*)((uint8*)&FBC$ + 272ll), -1ll, (void*)".bas", 5ll, 0 );
	if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1261;
	{
		FBSTRING TMP$600$2;
		FBSTRING TMP$601$2;
		FBSTRING* vr$13 = fb_StrAllocTempDescZEx( (char*)"parsing xpm: ", 13ll );
		fb_PrintString( 0, (FBSTRING*)vr$13, 2 );
		__builtin_memset( &TMP$600$2, 0, 24ll );
		FBSTRING* vr$18 = fb_StrConcat( &TMP$600$2, (void*)&XPMFILE$1, -1ll, (void*)" -o ", 5ll );
		__builtin_memset( &TMP$601$2, 0, 24ll );
		FBSTRING* vr$21 = fb_StrConcat( &TMP$601$2, (void*)vr$18, -1ll, (void*)((uint8*)&FBC$ + 272ll), -1ll );
		fb_PrintString( 0, (FBSTRING*)vr$21, 1 );
	}
	label$1261:;
	label$1260:;
	int64 vr$24 = HPARSEXPM( &XPMFILE$1, &CODE$1 );
	if( vr$24 != 0ll) goto label$1263;
	{
		fb_StrDelete( (FBSTRING*)&CODE$1 );
		fb_StrDelete( (FBSTRING*)&XPMFILE$1 );
		goto label$1255;
	}
	label$1263:;
	label$1262:;
	int32 vr$27 = fb_FileFree(  );
	FO$1 = (int64)vr$27;
	int32 vr$31 = fb_FileOpen( (FBSTRING*)((uint8*)&FBC$ + 272ll), 3u, 0u, 0u, (int32)FO$1, 0 );
	if( (int64)vr$31 == 0ll) goto label$1265;
	{
		fb_StrDelete( (FBSTRING*)&CODE$1 );
		fb_StrDelete( (FBSTRING*)&XPMFILE$1 );
		goto label$1255;
	}
	label$1265:;
	label$1264:;
	TMP$602$1 = FO$1;
	fb_PrintString( (int32)TMP$602$1, (FBSTRING*)&CODE$1, 0 );
	int32 vr$38 = fb_FileClose( (int32)FO$1 );
	if( (int64)vr$38 == 0ll) goto label$1266;
	void* vr$40 = fb_ErrorThrowAt( 3689, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$40;
	label$1266:;
	if( *(int64*)((uint8*)&FBC$ + 80ll) != 0ll) goto label$1268;
	{
		FBCADDTEMP( (FBSTRING*)((uint8*)&FBC$ + 272ll) );
	}
	label$1268:;
	label$1267:;
	HCOMPILEBAS( (struct $9FBCIOFILE*)((uint8*)&FBC$ + 272ll), 0ll, 0ll, -1ll );
	fb$result$1 = -1ll;
	fb_StrDelete( (FBSTRING*)&CODE$1 );
	fb_StrDelete( (FBSTRING*)&XPMFILE$1 );
	label$1255:;
	return fb$result$1;
}

static int64 HCOMPILESTAGE2MODULE( struct $9FBCIOFILE* MODULE$1 )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1269:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	FBSTRING ASMFILE$1;
	__builtin_memset( &ASMFILE$1, 0, 24ll );
	FBSTRING* vr$3 = HGETASMNAME( MODULE$1, 2ll );
	fb_StrAssign( (void*)&ASMFILE$1, -1ll, (void*)vr$3, -1ll, 0 );
	int64 vr$6 = FBGETOPTION( 3ll );
	if( (~(*(int64*)((uint8*)&FBC$ + 96ll)) & ((int64)-(vr$6 != 12ll) | ~(*(int64*)((uint8*)&FBC$ + 104ll)))) == 0ll) goto label$1272;
	{
		FBCADDTEMP( &ASMFILE$1 );
	}
	label$1272:;
	label$1271:;
	{
		int64 TMP$603$2;
		int64 vr$12 = FBGETOPTION( 2ll );
		TMP$603$2 = vr$12;
		if( TMP$603$2 == 1ll) goto label$1275;
		label$1276:;
		if( TMP$603$2 != 2ll) goto label$1274;
		label$1275:;
		{
			int64 TMP$636$3;
			boolean ISM64TARGET$3;
			ISM64TARGET$3 = (boolean)0ll;
			{
				int64 TMP$604$4;
				int64 vr$13 = FBGETCPUFAMILY(  );
				TMP$604$4 = vr$13;
				if( TMP$604$4 != 0ll) goto label$1278;
				label$1279:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-m32 ", 6ll, 0 );
				}
				goto label$1277;
				label$1278:;
				if( TMP$604$4 != 1ll) goto label$1280;
				label$1281:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-m64 ", 6ll, 0 );
					ISM64TARGET$3 = (boolean)1ll;
				}
				goto label$1277;
				label$1280:;
				if( TMP$604$4 != 4ll) goto label$1282;
				label$1283:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-m32 ", 6ll, 0 );
				}
				goto label$1277;
				label$1282:;
				if( TMP$604$4 == 5ll) goto label$1285;
				label$1286:;
				if( TMP$604$4 != 6ll) goto label$1284;
				label$1285:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-m64 ", 6ll, 0 );
					ISM64TARGET$3 = (boolean)1ll;
				}
				label$1284:;
				label$1277:;
			}
			int64 vr$18 = FBGETOPTION( 3ll );
			if( vr$18 == 12ll) goto label$1288;
			{
				{
					int64 TMP$607$5;
					int64 vr$19 = FBGETCPUFAMILY(  );
					TMP$607$5 = vr$19;
					if( TMP$607$5 == 4ll) goto label$1291;
					label$1292:;
					if( TMP$607$5 == 5ll) goto label$1291;
					label$1293:;
					if( TMP$607$5 != 6ll) goto label$1290;
					label$1291:;
					{
						if( *(int64*)((uint8*)&FBC$ + 56ll) == 0ll) goto label$1295;
						{
							fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mcpu=native ", 14ll, 0 );
						}
						goto label$1294;
						label$1295:;
						{
							FBSTRING TMP$610$7;
							FBSTRING TMP$611$7;
							FBSTRING TMP$612$7;
							char* vr$21 = FBGETGCCARCH(  );
							__builtin_memset( &TMP$610$7, 0, 24ll );
							FBSTRING* vr$24 = fb_StrConcat( &TMP$610$7, (void*)"-mcpu=", 7ll, (void*)vr$21, 0ll );
							__builtin_memset( &TMP$611$7, 0, 24ll );
							FBSTRING* vr$27 = fb_StrConcat( &TMP$611$7, (void*)vr$24, -1ll, (void*)" ", 2ll );
							__builtin_memset( &TMP$612$7, 0, 24ll );
							FBSTRING* vr$31 = fb_StrConcat( &TMP$612$7, (void*)&LN$1, -1ll, (void*)vr$27, -1ll );
							fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$31, -1ll, 0 );
						}
						label$1294:;
					}
					goto label$1289;
					label$1290:;
					{
						if( *(int64*)((uint8*)&FBC$ + 56ll) == 0ll) goto label$1298;
						{
							fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-march=native ", 15ll, 0 );
						}
						goto label$1297;
						label$1298:;
						{
							FBSTRING TMP$615$7;
							FBSTRING TMP$616$7;
							FBSTRING TMP$617$7;
							char* vr$34 = FBGETGCCARCH(  );
							__builtin_memset( &TMP$615$7, 0, 24ll );
							FBSTRING* vr$37 = fb_StrConcat( &TMP$615$7, (void*)"-march=", 8ll, (void*)vr$34, 0ll );
							__builtin_memset( &TMP$616$7, 0, 24ll );
							FBSTRING* vr$40 = fb_StrConcat( &TMP$616$7, (void*)vr$37, -1ll, (void*)" ", 2ll );
							__builtin_memset( &TMP$617$7, 0, 24ll );
							FBSTRING* vr$44 = fb_StrConcat( &TMP$617$7, (void*)&LN$1, -1ll, (void*)vr$40, -1ll );
							fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$44, -1ll, 0 );
						}
						label$1297:;
					}
					label$1296:;
					label$1289:;
				}
			}
			label$1288:;
			label$1287:;
			int64 vr$46 = FBGETOPTION( 3ll );
			if( vr$46 != 10ll) goto label$1300;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mmacosx-version-min=", 22ll, 0 );
				FBSTRING* vr$48 = HDARWINMINVERSION(  );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$48, -1ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)" ", 2ll, 0 );
			}
			label$1300:;
			label$1299:;
			int64 vr$51 = FBGETOPTION( 3ll );
			int64 vr$53 = FBGETOPTION( 4ll );
			if( ((int64)-(vr$51 == 3ll) & (int64)-(vr$53 == 17ll)) == 0ll) goto label$1302;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mfloat-abi=softfp -mfpu=vfpv3-d16 ", 36ll, 0 );
			}
			label$1302:;
			label$1301:;
			int64 vr$57 = FBGETOPTION( 38ll );
			if( vr$57 == 0ll) goto label$1304;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fPIC ", 7ll, 0 );
			}
			label$1304:;
			label$1303:;
			int64 vr$59 = FBGETOPTION( 3ll );
			if( vr$59 == 12ll) goto label$1306;
			{
				int64 vr$60 = FBGETOPTION( 2ll );
				if( vr$60 != 2ll) goto label$1308;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-integrated-as ", 20ll, 0 );
				}
				label$1308:;
				label$1307:;
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-S ", 4ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-nostdlib -nostdinc ", 21ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Wall ", 7ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Wno-unused ", 13ll, 0 );
			}
			goto label$1305;
			label$1306:;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-c -nostdlib -nostdinc -Wall -Wno-unused-label -Wno-unused-function -Wno-unused-variable ", 90ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Wno-warn-absolute-paths ", 26ll, 0 );
			}
			label$1305:;
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Wno-main ", 11ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Werror-implicit-function-declaration ", 39ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-O", 3ll, 0 );
			int64 vr$71 = FBGETOPTION( 8ll );
			FBSTRING* vr$72 = fb_LongintToStr( vr$71 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$72, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)" ", 2ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-strict-aliasing ", 22ll, 0 );
			{
				uint64 TMP$634$4;
				int64 vr$76 = FBGETOPTION( 3ll );
				TMP$634$4 = (uint64)vr$76;
				goto label$1310;
				label$1311:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-ident ", 12ll, 0 );
				}
				goto label$1309;
				label$1310:;
				static const void* tmp$885[1ll] = {
					&&label$1311,
				};
				if( TMP$634$4 > 0ull ) goto label$1309;
				goto *tmp$885[TMP$634$4 - 0ull];
				label$1309:;
			}
			int64 vr$78 = FBGETOPTION( 3ll );
			if( vr$78 == 12ll) goto label$1312;
			int64 vr$79 = FBGETOPTION( 3ll );
			TMP$636$3 = (int64)-(vr$79 != 3ll);
			goto label$1637;
			label$1312:;
			TMP$636$3 = 0ll;
			label$1637:;
			if( TMP$636$3 == 0ll) goto label$1314;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-frounding-math ", 17ll, 0 );
			}
			label$1314:;
			label$1313:;
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-math-errno ", 17ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fwrapv ", 9ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-exceptions -fno-asynchronous-unwind-tables ", 49ll, 0 );
			int64 vr$87 = FBGETOPTION( 21ll );
			if( ((int64)-((int64)-ISM64TARGET$3 == -1ll) | (int64)-(vr$87 == -1ll)) == 0ll) goto label$1316;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-funwind-tables ", 17ll, 0 );
			}
			goto label$1315;
			label$1316:;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-fno-unwind-tables ", 20ll, 0 );
			}
			label$1315:;
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-Wno-format ", 13ll, 0 );
			int64 vr$93 = FBGETOPTION( 14ll );
			if( vr$93 == 0ll) goto label$1318;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-g ", 4ll, 0 );
			}
			label$1318:;
			label$1317:;
			int64 vr$95 = FBGETOPTION( 24ll );
			if( vr$95 != 1ll) goto label$1320;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-pg ", 5ll, 0 );
			}
			label$1320:;
			label$1319:;
			int64 vr$97 = FBGETOPTION( 5ll );
			if( vr$97 != 1ll) goto label$1322;
			{
				int64 vr$98 = FBGETOPTION( 3ll );
				if( vr$98 != 3ll) goto label$1324;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mfpmath=sse -mssse3 ", 22ll, 0 );
				}
				goto label$1323;
				label$1324:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mfpmath=sse -msse2 ", 21ll, 0 );
				}
				label$1323:;
			}
			goto label$1321;
			label$1322:;
			int64 vr$101 = FBGETOPTION( 5ll );
			if( vr$101 != 2ll) goto label$1325;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mfpu=neon -funsafe-math-optimizations ", 40ll, 0 );
			}
			label$1325:;
			label$1321:;
			{
				int64 TMP$649$4;
				int64 vr$103 = FBGETCPUFAMILY(  );
				TMP$649$4 = vr$103;
				if( TMP$649$4 == 0ll) goto label$1328;
				label$1329:;
				if( TMP$649$4 != 1ll) goto label$1327;
				label$1328:;
				{
					int64 vr$104 = FBGETOPTION( 9ll );
					if( vr$104 != 0ll) goto label$1331;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-masm=intel ", 13ll, 0 );
					}
					label$1331:;
					label$1330:;
				}
				label$1327:;
				label$1326:;
			}
		}
		goto label$1273;
		label$1274:;
		if( TMP$603$2 != 3ll) goto label$1332;
		label$1333:;
		{
			{
				int64 TMP$651$4;
				int64 vr$106 = FBGETCPUFAMILY(  );
				TMP$651$4 = vr$106;
				if( TMP$651$4 != 0ll) goto label$1335;
				label$1336:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-march=x86 ", 12ll, 0 );
				}
				goto label$1334;
				label$1335:;
				if( TMP$651$4 != 1ll) goto label$1337;
				label$1338:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-march=x86-64 ", 15ll, 0 );
				}
				goto label$1334;
				label$1337:;
				if( TMP$651$4 != 2ll) goto label$1339;
				label$1340:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-march=arm ", 12ll, 0 );
				}
				goto label$1334;
				label$1339:;
				if( TMP$651$4 != 3ll) goto label$1341;
				label$1342:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-march=armv8-a ", 16ll, 0 );
				}
				goto label$1334;
				label$1341:;
				if( TMP$651$4 != 4ll) goto label$1343;
				label$1344:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mcpu=powerpc ", 15ll, 0 );
				}
				goto label$1334;
				label$1343:;
				if( TMP$651$4 != 5ll) goto label$1345;
				label$1346:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mcpu=powerpc64 ", 17ll, 0 );
				}
				goto label$1334;
				label$1345:;
				if( TMP$651$4 != 6ll) goto label$1347;
				label$1348:;
				{
					fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mcpu=powerpc64le ", 19ll, 0 );
				}
				label$1347:;
				label$1334:;
			}
			int64 vr$114 = FBGETOPTION( 38ll );
			if( vr$114 == 0ll) goto label$1350;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-relocation-model=pic ", 23ll, 0 );
			}
			label$1350:;
			label$1349:;
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-O", 3ll, 0 );
			int64 vr$117 = FBGETOPTION( 8ll );
			FBSTRING* vr$118 = fb_LongintToStr( vr$117 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$118, -1ll, 0 );
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)" ", 2ll, 0 );
			{
				int64 TMP$660$4;
				int64 vr$121 = FBGETCPUFAMILY(  );
				TMP$660$4 = vr$121;
				if( TMP$660$4 == 0ll) goto label$1353;
				label$1354:;
				if( TMP$660$4 != 1ll) goto label$1352;
				label$1353:;
				{
					int64 vr$122 = FBGETOPTION( 9ll );
					if( vr$122 != 0ll) goto label$1356;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"--x86-asm-syntax=intel ", 24ll, 0 );
					}
					label$1356:;
					label$1355:;
				}
				label$1352:;
				label$1351:;
			}
		}
		label$1332:;
		label$1273:;
	}
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22", 2ll, 0 );
	FBSTRING* vr$125 = HGETASMNAME( MODULE$1, 1ll );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$125, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22 ", 3ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-o \x22", 5ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)&ASMFILE$1, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22", 2ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)((uint8*)&FBC$ + 2072ll), -1ll, 0 );
	$7FBCTOOL CCOMPILER$1;
	CCOMPILER$1 = 0ll;
	{
		int64 TMP$664$2;
		int64 vr$134 = FBGETOPTION( 2ll );
		TMP$664$2 = vr$134;
		if( TMP$664$2 != 1ll) goto label$1358;
		label$1359:;
		{
			CCOMPILER$1 = 4ll;
			int64 vr$135 = FBGETOPTION( 3ll );
			if( vr$135 != 12ll) goto label$1361;
			{
				CCOMPILER$1 = 15ll;
			}
			label$1361:;
			label$1360:;
			int64 vr$137 = FBCRUNBIN( (char*)"compiling C", CCOMPILER$1, &LN$1 );
			fb$result$1 = vr$137;
		}
		goto label$1357;
		label$1358:;
		if( TMP$664$2 != 2ll) goto label$1362;
		label$1363:;
		{
			CCOMPILER$1 = 6ll;
			int64 vr$139 = FBCRUNBIN( (char*)"compiling C", CCOMPILER$1, &LN$1 );
			fb$result$1 = vr$139;
		}
		goto label$1357;
		label$1362:;
		if( TMP$664$2 != 3ll) goto label$1364;
		label$1365:;
		{
			CCOMPILER$1 = 5ll;
			int64 vr$141 = FBCRUNBIN( (char*)"compiling LLVM IR", CCOMPILER$1, &LN$1 );
			fb$result$1 = vr$141;
		}
		label$1364:;
		label$1357:;
	}
	fb_StrDelete( (FBSTRING*)&ASMFILE$1 );
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$1270:;
	return fb$result$1;
}

static void HCOMPILESTAGE2MODULES( void )
{
	label$1366:;
	struct $9FBCIOFILE* MODULE$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
	MODULE$1 = (struct $9FBCIOFILE*)vr$1;
	label$1368:;
	if( MODULE$1 == (struct $9FBCIOFILE*)0ull) goto label$1369;
	{
		int64 vr$2 = HCOMPILESTAGE2MODULE( MODULE$1 );
		if( vr$2 != 0ll) goto label$1371;
		{
			FBCEND( 1ll );
		}
		label$1371:;
		label$1370:;
		void* vr$3 = LISTGETNEXT( (void*)MODULE$1 );
		MODULE$1 = (struct $9FBCIOFILE*)vr$3;
	}
	goto label$1368;
	label$1369:;
	label$1367:;
}

static int64 HASSEMBLEMODULE( struct $9FBCIOFILE* MODULE$1 )
{
	FBSTRING TMP$673$1;
	FBSTRING TMP$674$1;
	FBSTRING TMP$675$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1372:;
	FBSTRING LN$1;
	__builtin_memset( &LN$1, 0, 24ll );
	$7FBCTOOL ASSEMBLER$1;
	ASSEMBLER$1 = 0ll;
	if( ASSEMBLER$1 != 0ll) goto label$1375;
	{
		{
			int64 TMP$667$3;
			int64 vr$2 = FBGETOPTION( 3ll );
			TMP$667$3 = vr$2;
			if( TMP$667$3 != 12ll) goto label$1377;
			label$1378:;
			{
				ASSEMBLER$1 = 0ll;
			}
			goto label$1376;
			label$1377:;
			{
				ASSEMBLER$1 = 1ll;
			}
			label$1379:;
			label$1376:;
		}
	}
	label$1375:;
	label$1374:;
	if( ASSEMBLER$1 != 0ll) goto label$1381;
	{
		fb$result$1 = -1ll;
		fb_StrDelete( (FBSTRING*)&LN$1 );
		goto label$1373;
	}
	label$1381:;
	label$1380:;
	{
		if( ASSEMBLER$1 != 6ll) goto label$1383;
		label$1384:;
		{
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-c ", 4ll, 0 );
		}
		goto label$1382;
		label$1383:;
		{
			{
				int64 TMP$669$4;
				int64 vr$5 = FBGETCPUFAMILY(  );
				TMP$669$4 = vr$5;
				if( TMP$669$4 != 0ll) goto label$1387;
				label$1388:;
				{
					int64 vr$6 = FBGETOPTION( 3ll );
					if( vr$6 != 10ll) goto label$1390;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-arch i386 ", 12ll, 0 );
					}
					goto label$1389;
					label$1390:;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"--32 ", 6ll, 0 );
					}
					label$1389:;
				}
				goto label$1386;
				label$1387:;
				if( TMP$669$4 != 1ll) goto label$1391;
				label$1392:;
				{
					int64 vr$9 = FBGETOPTION( 3ll );
					if( vr$9 != 10ll) goto label$1394;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-arch x86_64 ", 14ll, 0 );
					}
					goto label$1393;
					label$1394:;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"--64 ", 6ll, 0 );
					}
					label$1393:;
				}
				label$1391:;
				label$1386:;
			}
			int64 vr$12 = FBGETOPTION( 3ll );
			if( vr$12 != 10ll) goto label$1396;
			{
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"-mmacosx-version-min=", 22ll, 0 );
				FBSTRING* vr$14 = HDARWINMINVERSION(  );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$14, -1ll, 0 );
				fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)" ", 2ll, 0 );
			}
			label$1396:;
			label$1395:;
			int64 vr$17 = FBGETOPTION( 14ll );
			if( vr$17 != 0ll) goto label$1398;
			{
				int64 vr$18 = FBGETOPTION( 3ll );
				if( vr$18 == 10ll) goto label$1400;
				{
					int64 vr$19 = FBGETOPTION( 3ll );
					if( vr$19 == 12ll) goto label$1402;
					{
						fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"--strip-local-absolute ", 24ll, 0 );
					}
					label$1402:;
					label$1401:;
				}
				label$1400:;
				label$1399:;
			}
			label$1398:;
			label$1397:;
		}
		label$1385:;
		label$1382:;
	}
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22", 2ll, 0 );
	FBSTRING* vr$22 = HGETASMNAME( MODULE$1, 2ll );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)vr$22, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22 ", 3ll, 0 );
	__builtin_memset( &TMP$673$1, 0, 24ll );
	FBSTRING* vr$28 = fb_StrConcat( &TMP$673$1, (void*)"-o \x22", 5ll, *(void**)((uint8*)MODULE$1 + 24ll), -1ll );
	__builtin_memset( &TMP$674$1, 0, 24ll );
	FBSTRING* vr$31 = fb_StrConcat( &TMP$674$1, (void*)vr$28, -1ll, (void*)"\x22", 2ll );
	__builtin_memset( &TMP$675$1, 0, 24ll );
	FBSTRING* vr$35 = fb_StrConcat( &TMP$675$1, (void*)&LN$1, -1ll, (void*)vr$31, -1ll );
	fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$35, -1ll, 0 );
	fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)((uint8*)&FBC$ + 2024ll), -1ll, 0 );
	int64 vr$40 = FBCRUNBIN( (char*)"assembling", ASSEMBLER$1, &LN$1 );
	if( vr$40 != 0ll) goto label$1404;
	{
		fb_StrDelete( (FBSTRING*)&LN$1 );
		goto label$1373;
	}
	label$1404:;
	label$1403:;
	if( *(int64*)((uint8*)&FBC$ + 104ll) != 0ll) goto label$1406;
	{
		FBCADDTEMP( *(FBSTRING**)((uint8*)MODULE$1 + 24ll) );
	}
	label$1406:;
	label$1405:;
	fb$result$1 = -1ll;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$1373:;
	return fb$result$1;
}

static void HASSEMBLEMODULES( void )
{
	label$1407:;
	struct $9FBCIOFILE* MODULE$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 144ll) );
	MODULE$1 = (struct $9FBCIOFILE*)vr$1;
	label$1409:;
	if( MODULE$1 == (struct $9FBCIOFILE*)0ull) goto label$1410;
	{
		int64 vr$2 = HASSEMBLEMODULE( MODULE$1 );
		if( vr$2 != 0ll) goto label$1412;
		{
			FBCEND( 1ll );
		}
		label$1412:;
		label$1411:;
		void* vr$3 = LISTGETNEXT( (void*)MODULE$1 );
		MODULE$1 = (struct $9FBCIOFILE*)vr$3;
	}
	goto label$1409;
	label$1410:;
	label$1408:;
}

static int64 HASSEMBLERC( struct $9FBCIOFILE* RC$1 )
{
	FBSTRING TMP$678$1;
	FBSTRING TMP$679$1;
	FBSTRING TMP$680$1;
	FBSTRING TMP$681$1;
	FBSTRING TMP$682$1;
	FBSTRING TMP$683$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1413:;
	FBSTRING LN$1;
	fb_StrInit( (void*)&LN$1, -1ll, (void*)"--output-format=coff --include-dir=.", 37ll, 0 );
	__builtin_memset( &TMP$678$1, 0, 24ll );
	FBSTRING* vr$6 = fb_StrConcat( &TMP$678$1, (void*)" \x22", 3ll, (void*)RC$1, -1ll );
	__builtin_memset( &TMP$679$1, 0, 24ll );
	FBSTRING* vr$9 = fb_StrConcat( &TMP$679$1, (void*)vr$6, -1ll, (void*)"\x22", 2ll );
	__builtin_memset( &TMP$680$1, 0, 24ll );
	FBSTRING* vr$13 = fb_StrConcat( &TMP$680$1, (void*)&LN$1, -1ll, (void*)vr$9, -1ll );
	fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$13, -1ll, 0 );
	__builtin_memset( &TMP$681$1, 0, 24ll );
	FBSTRING* vr$18 = fb_StrConcat( &TMP$681$1, (void*)" \x22", 3ll, *(void**)((uint8*)RC$1 + 24ll), -1ll );
	__builtin_memset( &TMP$682$1, 0, 24ll );
	FBSTRING* vr$21 = fb_StrConcat( &TMP$682$1, (void*)vr$18, -1ll, (void*)"\x22", 2ll );
	__builtin_memset( &TMP$683$1, 0, 24ll );
	FBSTRING* vr$25 = fb_StrConcat( &TMP$683$1, (void*)&LN$1, -1ll, (void*)vr$21, -1ll );
	fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$25, -1ll, 0 );
	int64 vr$28 = FBCRUNBIN( (char*)"compiling rc", 9ll, &LN$1 );
	fb$result$1 = vr$28;
	if( *(int64*)((uint8*)&FBC$ + 104ll) != 0ll) goto label$1416;
	{
		FBCADDTEMP( *(FBSTRING**)((uint8*)RC$1 + 24ll) );
	}
	label$1416:;
	label$1415:;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$1414:;
	return fb$result$1;
}

static void HASSEMBLERCS( void )
{
	label$1417:;
	struct $9FBCIOFILE* RC$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 208ll) );
	RC$1 = (struct $9FBCIOFILE*)vr$1;
	label$1419:;
	if( RC$1 == (struct $9FBCIOFILE*)0ull) goto label$1420;
	{
		int64 vr$2 = HASSEMBLERC( RC$1 );
		if( vr$2 != 0ll) goto label$1422;
		{
			FBCEND( 1ll );
		}
		label$1422:;
		label$1421:;
		void* vr$3 = LISTGETNEXT( (void*)RC$1 );
		RC$1 = (struct $9FBCIOFILE*)vr$3;
	}
	goto label$1419;
	label$1420:;
	label$1418:;
}

static void HASSEMBLEXPM( void )
{
	label$1423:;
	int64 vr$1 = fb_StrLen( (void*)((uint8*)&FBC$ + 272ll), -1ll );
	if( vr$1 <= 0ll) goto label$1426;
	{
		int64 vr$2 = FBGETOPTION( 2ll );
		if( vr$2 == 0ll) goto label$1428;
		{
			HCOMPILESTAGE2MODULE( (struct $9FBCIOFILE*)((uint8*)&FBC$ + 272ll) );
		}
		label$1428:;
		label$1427:;
		int64 vr$5 = HASSEMBLEMODULE( (struct $9FBCIOFILE*)((uint8*)&FBC$ + 272ll) );
		if( vr$5 != 0ll) goto label$1430;
		{
			FBCEND( 1ll );
		}
		label$1430:;
		label$1429:;
	}
	label$1426:;
	label$1425:;
	label$1424:;
}

static int64 HCOMPILEFBCTINF( void )
{
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1431:;
	struct $9FBCIOFILE FBCTINF$1;
	_ZN9FBCIOFILEC1Ev( &FBCTINF$1 );
	FBSTRING OBJFILE$1;
	__builtin_memset( &OBJFILE$1, 0, 24ll );
	int64 FO$1;
	fb_StrAssign( (void*)&FBCTINF$1, -1ll, (void*)"__fb_ct.inf.bas", 16ll, 0 );
	fb_StrAssign( (void*)&OBJFILE$1, -1ll, (void*)"__fb_ct.inf", 12ll, 0 );
	*(FBSTRING**)((uint8*)&FBCTINF$1 + 24ll) = &OBJFILE$1;
	if( *(int64*)((uint8*)&FBC$ + 112ll) == 0ll) goto label$1434;
	{
		FBSTRING* vr$6 = fb_StrAllocTempDescZEx( (char*)"creating: ", 10ll );
		fb_PrintString( 0, (FBSTRING*)vr$6, 2 );
		fb_PrintString( 0, (FBSTRING*)&FBCTINF$1, 1 );
	}
	label$1434:;
	label$1433:;
	int32 vr$8 = fb_FileFree(  );
	FO$1 = (int64)vr$8;
	int32 vr$12 = fb_FileOpen( (FBSTRING*)&FBCTINF$1, 3u, 0u, 0u, (int32)FO$1, 0 );
	if( (int64)vr$12 == 0ll) goto label$1436;
	{
		fb_StrDelete( (FBSTRING*)&OBJFILE$1 );
		_ZN9FBCIOFILED1Ev( &FBCTINF$1 );
		goto label$1432;
	}
	label$1436:;
	label$1435:;
	int32 vr$17 = fb_FileClose( (int32)FO$1 );
	if( (int64)vr$17 == 0ll) goto label$1437;
	void* vr$19 = fb_ErrorThrowAt( 4175, (char*)"src\x5C" "compiler\x5C" "fbc.bas", (void*)0ull, (void*)0ull );
	goto *vr$19;
	label$1437:;
	if( *(int64*)((uint8*)&FBC$ + 80ll) != 0ll) goto label$1439;
	{
		FBCADDTEMP( (FBSTRING*)&FBCTINF$1 );
	}
	label$1439:;
	label$1438:;
	HCOMPILEBAS( &FBCTINF$1, 0ll, -1ll, -1ll );
	int64 vr$22 = FBGETOPTION( 2ll );
	if( vr$22 == 0ll) goto label$1441;
	{
		HCOMPILESTAGE2MODULE( &FBCTINF$1 );
	}
	label$1441:;
	label$1440:;
	int64 vr$25 = HASSEMBLEMODULE( &FBCTINF$1 );
	fb$result$1 = vr$25;
	fb_StrDelete( (FBSTRING*)&OBJFILE$1 );
	_ZN9FBCIOFILED1Ev( &FBCTINF$1 );
	label$1432:;
	return fb$result$1;
}

static int64 HARCHIVEFILES( void )
{
	FBSTRING TMP$688$1;
	FBSTRING TMP$689$1;
	int64 fb$result$1;
	__builtin_memset( &fb$result$1, 0, 8ll );
	label$1442:;
	HSETOUTNAME(  );
	FBSTRING* vr$2 = fb_StrAllocTempDescZ( (char*)((uint8*)&FBC$ + 968ll) );
	int32 vr$3 = fb_FileKill( (FBSTRING*)vr$2 );
	if( (int64)vr$3 == 0ll) goto label$1445;
	{
	}
	label$1445:;
	label$1444:;
	FBSTRING LN$1;
	__builtin_memset( &TMP$688$1, 0, 24ll );
	FBSTRING* vr$8 = fb_StrConcat( &TMP$688$1, (void*)"-rsc \x22", 7ll, (void*)((uint8*)&FBC$ + 968ll), 261ll );
	__builtin_memset( &TMP$689$1, 0, 24ll );
	FBSTRING* vr$11 = fb_StrConcat( &TMP$689$1, (void*)vr$8, -1ll, (void*)"\x22 ", 3ll );
	fb_StrInit( (void*)&LN$1, -1ll, (void*)vr$11, -1ll, 0 );
	int64 vr$13 = FBGETOPTION( 40ll );
	int64 vr$14 = FBISCROSSCOMP(  );
	if( (vr$13 & ~vr$14) == 0ll) goto label$1447;
	{
		FBSTRING TMP$693$2;
		int64 vr$17 = HCOMPILEFBCTINF(  );
		if( vr$17 == 0ll) goto label$1449;
		{
			fb_StrConcatAssign( (void*)&LN$1, -1ll, (void*)"\x22__fb_ct.inf\x22 ", 15ll, 0 );
		}
		label$1449:;
		label$1448:;
		__builtin_memset( &TMP$693$2, 0, 24ll );
		fb_StrAssign( (void*)&TMP$693$2, -1ll, (void*)"__fb_ct.inf", 12ll, 0 );
		FBCADDTEMP( &TMP$693$2 );
		fb_StrDelete( (FBSTRING*)&TMP$693$2 );
	}
	label$1447:;
	label$1446:;
	FBSTRING* OBJFILE$1;
	void* vr$24 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 400ll) );
	OBJFILE$1 = (FBSTRING*)vr$24;
	label$1450:;
	if( OBJFILE$1 == (FBSTRING*)0ull) goto label$1451;
	{
		FBSTRING TMP$694$2;
		FBSTRING TMP$695$2;
		FBSTRING TMP$696$2;
		__builtin_memset( &TMP$694$2, 0, 24ll );
		FBSTRING* vr$27 = fb_StrConcat( &TMP$694$2, (void*)"\x22", 2ll, (void*)OBJFILE$1, -1ll );
		__builtin_memset( &TMP$695$2, 0, 24ll );
		FBSTRING* vr$30 = fb_StrConcat( &TMP$695$2, (void*)vr$27, -1ll, (void*)"\x22 ", 3ll );
		__builtin_memset( &TMP$696$2, 0, 24ll );
		FBSTRING* vr$34 = fb_StrConcat( &TMP$696$2, (void*)&LN$1, -1ll, (void*)vr$30, -1ll );
		fb_StrAssign( (void*)&LN$1, -1ll, (void*)vr$34, -1ll, 0 );
		void* vr$36 = LISTGETNEXT( (void*)OBJFILE$1 );
		OBJFILE$1 = (FBSTRING*)vr$36;
	}
	goto label$1450;
	label$1451:;
	$7FBCTOOL AR$1;
	AR$1 = 2ll;
	int64 vr$37 = FBGETOPTION( 3ll );
	if( vr$37 != 12ll) goto label$1453;
	{
		AR$1 = 13ll;
	}
	label$1453:;
	label$1452:;
	int64 vr$39 = FBCRUNBIN( (char*)"archiving", AR$1, &LN$1 );
	fb$result$1 = vr$39;
	fb_StrDelete( (FBSTRING*)&LN$1 );
	label$1443:;
	return fb$result$1;
}

static void HSETDEFAULTLIBPATHS( void )
{
	FBSTRING TMP$698$1;
	FBSTRING TMP$699$1;
	label$1454:;
	__builtin_memset( &TMP$698$1, 0, 24ll );
	fb_StrAssign( (void*)&TMP$698$1, -1ll, (void*)((uint8*)&FBC$ + 3559ll), 261ll, 0 );
	FBCADDDEFLIBPATH( &TMP$698$1 );
	fb_StrAssign( (void*)((uint8*)&FBC$ + 3559ll), 261ll, (void*)&TMP$698$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&TMP$698$1 );
	__builtin_memset( &TMP$699$1, 0, 24ll );
	fb_StrAssign( (void*)&TMP$699$1, -1ll, (void*)".", 2ll, 0 );
	FBCADDDEFLIBPATH( &TMP$699$1 );
	fb_StrDelete( (FBSTRING*)&TMP$699$1 );
	{
		int64 TMP$700$2;
		int64 vr$11 = FBGETOPTION( 3ll );
		TMP$700$2 = vr$11;
		if( TMP$700$2 != 3ll) goto label$1457;
		label$1458:;
		{
		}
		goto label$1456;
		label$1457:;
		if( TMP$700$2 != 10ll) goto label$1459;
		label$1460:;
		{
		}
		goto label$1456;
		label$1459:;
		if( TMP$700$2 != 12ll) goto label$1461;
		label$1462:;
		{
		}
		goto label$1456;
		label$1461:;
		{
			FBCADDLIBPATHFOR( (char*)"libgcc.a" );
			{
				int64 TMP$702$4;
				int64 vr$12 = FBGETOPTION( 3ll );
				TMP$702$4 = vr$12;
				if( TMP$702$4 != 6ll) goto label$1465;
				label$1466:;
				{
					FBCADDLIBPATHFOR( (char*)"libc++.so" );
				}
				goto label$1464;
				label$1465:;
				if( TMP$702$4 != 4ll) goto label$1467;
				label$1468:;
				{
					FBCADDLIBPATHFOR( (char*)"libstdcx.a" );
				}
				goto label$1464;
				label$1467:;
				{
					FBCADDLIBPATHFOR( (char*)"libstdc++.so" );
				}
				label$1469:;
				label$1464:;
			}
		}
		label$1463:;
		label$1456:;
	}
	{
		int64 TMP$706$2;
		int64 vr$13 = FBGETOPTION( 3ll );
		TMP$706$2 = vr$13;
		if( TMP$706$2 != 4ll) goto label$1471;
		label$1472:;
		{
			FBCADDLIBPATHFOR( (char*)"libm.a" );
		}
		goto label$1470;
		label$1471:;
		if( TMP$706$2 != 0ll) goto label$1473;
		label$1474:;
		{
			FBCADDLIBPATHFOR( (char*)"libmingw32.a" );
		}
		label$1473:;
		label$1470:;
	}
	label$1455:;
}

static void FBCADDDEFLIB( char* LIBNAME$1 )
{
	FBSTRING TMP$709$1;
	label$1475:;
	__builtin_memset( &TMP$709$1, 0, 24ll );
	fb_StrAssign( (void*)&TMP$709$1, -1ll, (void*)LIBNAME$1, 0ll, 0 );
	STRSETADD( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), &TMP$709$1, -1ll );
	fb_StrDelete( (FBSTRING*)&TMP$709$1 );
	label$1476:;
}

static FBSTRING* HGETFBLIBNAMESUFFIX( void )
{
	FBSTRING fb$result$1;
	__builtin_memset( &fb$result$1, 0, 24ll );
	label$1477:;
	FBSTRING S$1;
	__builtin_memset( &S$1, 0, 24ll );
	int64 vr$2 = FBGETOPTION( 36ll );
	if( vr$2 == 0ll) goto label$1480;
	{
		fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)"mt", 3ll, 0 );
	}
	label$1480:;
	label$1479:;
	int64 vr$4 = FBGETOPTION( 38ll );
	if( vr$4 == 0ll) goto label$1482;
	{
		fb_StrConcatAssign( (void*)&S$1, -1ll, (void*)"pic", 4ll, 0 );
	}
	label$1482:;
	label$1481:;
	fb_StrAssign( (void*)&fb$result$1, -1ll, (void*)&S$1, -1ll, 0 );
	fb_StrDelete( (FBSTRING*)&S$1 );
	label$1478:;
	FBSTRING* vr$10 = fb_StrAllocTempResult( (FBSTRING*)&fb$result$1 );
	return vr$10;
}

static void HADDDEFAULTLIBS( void )
{
	label$1483:;
	int64 vr$0 = FBGETOPTION( 33ll );
	if( vr$0 == 0ll) goto label$1486;
	{
		FBSTRING TMP$710$2;
		FBSTRING TMP$711$2;
		__builtin_memset( &TMP$711$2, 0, 24ll );
		FBSTRING* vr$2 = HGETFBLIBNAMESUFFIX(  );
		__builtin_memset( &TMP$710$2, 0, 24ll );
		FBSTRING* vr$5 = fb_StrConcat( &TMP$710$2, (void*)"fbrt", 5ll, (void*)vr$2, -1ll );
		fb_StrAssign( (void*)&TMP$711$2, -1ll, (void*)vr$5, -1ll, 0 );
		FBCADDDEFLIB( (char*)*(char**)&TMP$711$2 );
		fb_StrDelete( (FBSTRING*)&TMP$711$2 );
	}
	goto label$1485;
	label$1486:;
	{
		FBSTRING TMP$712$2;
		FBSTRING TMP$713$2;
		__builtin_memset( &TMP$713$2, 0, 24ll );
		FBSTRING* vr$9 = HGETFBLIBNAMESUFFIX(  );
		__builtin_memset( &TMP$712$2, 0, 24ll );
		FBSTRING* vr$12 = fb_StrConcat( &TMP$712$2, (void*)"fb", 3ll, (void*)vr$9, -1ll );
		fb_StrAssign( (void*)&TMP$713$2, -1ll, (void*)vr$12, -1ll, 0 );
		FBCADDDEFLIB( (char*)*(char**)&TMP$713$2 );
		fb_StrDelete( (FBSTRING*)&TMP$713$2 );
	}
	label$1485:;
	int64 vr$15 = FBGETOPTION( 37ll );
	if( vr$15 == 0ll) goto label$1488;
	{
		FBSTRING TMP$714$2;
		FBSTRING TMP$715$2;
		__builtin_memset( &TMP$715$2, 0, 24ll );
		FBSTRING* vr$17 = HGETFBLIBNAMESUFFIX(  );
		__builtin_memset( &TMP$714$2, 0, 24ll );
		FBSTRING* vr$20 = fb_StrConcat( &TMP$714$2, (void*)"fbgfx", 6ll, (void*)vr$17, -1ll );
		fb_StrAssign( (void*)&TMP$715$2, -1ll, (void*)vr$20, -1ll, 0 );
		FBCADDDEFLIB( (char*)*(char**)&TMP$715$2 );
		fb_StrDelete( (FBSTRING*)&TMP$715$2 );
		{
			uint64 TMP$716$3;
			int64 vr$23 = FBGETOPTION( 3ll );
			TMP$716$3 = (uint64)vr$23;
			goto label$1490;
			label$1491:;
			{
				FBCADDDEFLIB( (char*)"gdi32" );
				FBCADDDEFLIB( (char*)"winmm" );
			}
			goto label$1489;
			label$1492:;
			{
			}
			goto label$1489;
			label$1493:;
			{
				ERRREPORTEX( 329ll, (char*)"", -1ll, 1ll, (char*)0ull );
			}
			goto label$1489;
			label$1490:;
			static const void* tmp$886[12ll] = {
				&&label$1491,
				&&label$1491,
				&&label$1492,
				&&label$1493,
				&&label$1489,
				&&label$1489,
				&&label$1492,
				&&label$1492,
				&&label$1492,
				&&label$1492,
				&&label$1492,
				&&label$1492,
			};
			if( TMP$716$3 > 11ull ) goto label$1489;
			goto *tmp$886[TMP$716$3 - 0ull];
			label$1489:;
		}
	}
	label$1488:;
	label$1487:;
	{
		uint64 TMP$719$2;
		int64 vr$24 = FBGETOPTION( 3ll );
		TMP$719$2 = (uint64)vr$24;
		goto label$1495;
		label$1496:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"cygwin" );
			FBCADDDEFLIB( (char*)"kernel32" );
			FBCADDDEFLIB( (char*)"user32" );
			int64 vr$25 = FBGETOPTION( 24ll );
			if( vr$25 != 1ll) goto label$1498;
			{
				FBCADDDEFLIB( (char*)"gmon" );
			}
			label$1498:;
			label$1497:;
		}
		goto label$1494;
		label$1499:;
		{
			FBCADDDEFLIB( (char*)"System" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"ncurses" );
		}
		goto label$1494;
		label$1500:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"m" );
			int64 vr$26 = FBGETOPTION( 36ll );
			if( vr$26 == 0ll) goto label$1502;
			{
				FBCADDDEFLIB( (char*)"pthread" );
				FBCADDDEFLIB( (char*)"socket" );
			}
			label$1502:;
			label$1501:;
		}
		goto label$1494;
		label$1503:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"ncurses" );
		}
		goto label$1494;
		label$1504:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"ncurses" );
		}
		goto label$1494;
		label$1505:;
		{
			FBSTRING* vr$27 = FBCFINDLIBFILE( (char*)"libtinfo.a" );
			int64 vr$28 = fb_StrLen( (void*)vr$27, -1ll );
			FBSTRING* vr$30 = FBCFINDLIBFILE( (char*)"libtinfo.so" );
			int64 vr$31 = fb_StrLen( (void*)vr$30, -1ll );
			if( ((int64)-(vr$28 > 0ll) | (int64)-(vr$31 > 0ll)) == 0ll) goto label$1507;
			{
				FBCADDDEFLIB( (char*)"tinfo" );
			}
			goto label$1506;
			label$1507:;
			{
				FBCADDDEFLIB( (char*)"ncurses" );
			}
			label$1506:;
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"dl" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"gcc" );
			FBSTRING* vr$34 = FBCFINDLIBFILE( (char*)"libgcc_eh.a" );
			int64 vr$35 = fb_StrLen( (void*)vr$34, -1ll );
			FBSTRING* vr$37 = FBCFINDLIBFILE( (char*)"libgcc_eh.so" );
			int64 vr$38 = fb_StrLen( (void*)vr$37, -1ll );
			if( ((int64)-(vr$35 > 0ll) | (int64)-(vr$38 > 0ll)) == 0ll) goto label$1509;
			{
				FBCADDDEFLIB( (char*)"gcc_eh" );
			}
			label$1509:;
			label$1508:;
			FBCADDDEFLIB( (char*)"c" );
		}
		goto label$1494;
		label$1510:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"ncurses" );
		}
		goto label$1494;
		label$1511:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"pthread" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"ncurses" );
		}
		goto label$1494;
		label$1512:;
		{
			FBCADDDEFLIB( (char*)"m" );
			FBCADDDEFLIB( (char*)"dl" );
			FBCADDDEFLIB( (char*)"c" );
		}
		goto label$1494;
		label$1513:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"msvcrt" );
			FBCADDDEFLIB( (char*)"kernel32" );
			FBCADDDEFLIB( (char*)"user32" );
			FBCADDDEFLIB( (char*)"mingw32" );
			FBCADDDEFLIB( (char*)"mingwex" );
			FBCADDDEFLIB( (char*)"moldname" );
			FBSTRING* vr$41 = FBCFINDLIBFILE( (char*)"libgcc_eh.a" );
			int64 vr$42 = fb_StrLen( (void*)vr$41, -1ll );
			FBSTRING* vr$44 = FBCFINDLIBFILE( (char*)"libgcc_eh.dll.a" );
			int64 vr$45 = fb_StrLen( (void*)vr$44, -1ll );
			if( ((int64)-(vr$42 > 0ll) | (int64)-(vr$45 > 0ll)) == 0ll) goto label$1515;
			{
				FBCADDDEFLIB( (char*)"gcc_eh" );
			}
			label$1515:;
			label$1514:;
			int64 vr$48 = FBGETOPTION( 24ll );
			if( vr$48 != 1ll) goto label$1517;
			{
				FBCADDDEFLIB( (char*)"gmon" );
			}
			label$1517:;
			label$1516:;
		}
		goto label$1494;
		label$1518:;
		{
			FBCADDDEFLIB( (char*)"gcc" );
			FBCADDDEFLIB( (char*)"fbgfx" );
			FBCADDDEFLIB( (char*)"openxdk" );
			FBCADDDEFLIB( (char*)"hal" );
			FBCADDDEFLIB( (char*)"c" );
			FBCADDDEFLIB( (char*)"usb" );
			FBCADDDEFLIB( (char*)"xboxkrnl" );
			FBCADDDEFLIB( (char*)"m" );
			int64 vr$49 = FBGETOPTION( 24ll );
			if( vr$49 != 1ll) goto label$1520;
			{
				FBCADDDEFLIB( (char*)"gmon" );
			}
			label$1520:;
			label$1519:;
		}
		goto label$1494;
		label$1495:;
		static const void* tmp$887[12ll] = {
			&&label$1513,
			&&label$1496,
			&&label$1505,
			&&label$1512,
			&&label$1500,
			&&label$1518,
			&&label$1503,
			&&label$1504,
			&&label$1504,
			&&label$1511,
			&&label$1499,
			&&label$1510,
		};
		if( TMP$719$2 > 11ull ) goto label$1494;
		goto *tmp$887[TMP$719$2 - 0ull];
		label$1494:;
	}
	label$1484:;
}

static void HEXCLUDELIBSFROMLINK( void )
{
	label$1521:;
	struct $11TSTRSETITEM* I$1;
	void* vr$1 = LISTGETHEAD( (struct $5TLIST*)((uint8*)&FBC$ + 704ll) );
	I$1 = (struct $11TSTRSETITEM*)vr$1;
	label$1523:;
	if( I$1 == (struct $11TSTRSETITEM*)0ull) goto label$1524;
	{
		{
			FBSTRING TMP$742$3;
			fb_StrInit( (void*)&TMP$742$3, -1ll, (void*)I$1, -1ll, 0 );
			int32 vr$6 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt0.o", 8ll );
			if( (int64)vr$6 == 0ll) goto label$1527;
			label$1528:;
			int32 vr$9 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt0pic.o", 11ll );
			if( (int64)vr$9 == 0ll) goto label$1527;
			label$1529:;
			int32 vr$12 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt1.o", 8ll );
			if( (int64)vr$12 == 0ll) goto label$1527;
			label$1530:;
			int32 vr$15 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt1pic.o", 11ll );
			if( (int64)vr$15 == 0ll) goto label$1527;
			label$1531:;
			int32 vr$18 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt2.o", 8ll );
			if( (int64)vr$18 == 0ll) goto label$1527;
			label$1532:;
			int32 vr$21 = fb_StrCompare( (void*)&TMP$742$3, -1ll, (void*)"fbrt2pic.o", 11ll );
			if( (int64)vr$21 != 0ll) goto label$1526;
			label$1527:;
			{
				*(int64*)((uint8*)&FBC$ + 2752ll) = -1ll;
			}
			goto label$1525;
			label$1526:;
			{
				STRSETDEL( (struct $7TSTRSET*)((uint8*)&FBC$ + 792ll), (FBSTRING*)I$1 );
			}
			label$1533:;
			label$1525:;
			fb_StrDelete( (FBSTRING*)&TMP$742$3 );
		}
		void* vr$27 = LISTGETNEXT( (void*)I$1 );
		I$1 = (struct $11TSTRSETITEM*)vr$27;
	}
	goto label$1523;
	label$1524:;
	label$1522:;
}

static void HPRINTOPTIONS( int64 VERBOSE$1 )
{
	label$1534:;
	FBSTRING* vr$0 = fb_StrAllocTempDescZEx( (char*)"usage: fbc [options] <input files>", 34ll );
	fb_PrintString( 0, (FBSTRING*)vr$0, 1 );
	FBSTRING* vr$1 = fb_StrAllocTempDescZEx( (char*)"input files:", 12ll );
	fb_PrintString( 0, (FBSTRING*)vr$1, 1 );
	FBSTRING* vr$2 = fb_StrAllocTempDescZEx( (char*)"  *.a = static library, *.o = object file, *.bas = source", 57ll );
	fb_PrintString( 0, (FBSTRING*)vr$2, 1 );
	FBSTRING* vr$3 = fb_StrAllocTempDescZEx( (char*)"  *.rc = resource script, *.res = compiled resource (win32)", 59ll );
	fb_PrintString( 0, (FBSTRING*)vr$3, 1 );
	FBSTRING* vr$4 = fb_StrAllocTempDescZEx( (char*)"  *.xpm = icon resource (*nix/*bsd)", 35ll );
	fb_PrintString( 0, (FBSTRING*)vr$4, 1 );
	FBSTRING* vr$5 = fb_StrAllocTempDescZEx( (char*)"options:", 8ll );
	fb_PrintString( 0, (FBSTRING*)vr$5, 1 );
	FBSTRING* vr$6 = fb_StrAllocTempDescZEx( (char*)"  @<file>          Read more command line arguments from a file", 63ll );
	fb_PrintString( 0, (FBSTRING*)vr$6, 1 );
	FBSTRING* vr$7 = fb_StrAllocTempDescZEx( (char*)"  -a <file>        Treat file as .o/.a input file", 49ll );
	fb_PrintString( 0, (FBSTRING*)vr$7, 1 );
	FBSTRING* vr$8 = fb_StrAllocTempDescZEx( (char*)"  -arch <type>     Set target architecture (default: 686)", 57ll );
	fb_PrintString( 0, (FBSTRING*)vr$8, 1 );
	FBSTRING* vr$9 = fb_StrAllocTempDescZEx( (char*)"  -asm att|intel   Set asm format (-gen gcc|llvm, x86 or x86_64 only)", 69ll );
	fb_PrintString( 0, (FBSTRING*)vr$9, 1 );
	FBSTRING* vr$10 = fb_StrAllocTempDescZEx( (char*)"  -b <file>        Treat file as .bas input file", 48ll );
	fb_PrintString( 0, (FBSTRING*)vr$10, 1 );
	if( VERBOSE$1 == 0ll) goto label$1537;
	{
		FBSTRING* vr$11 = fb_StrAllocTempDescZEx( (char*)"  -buildprefix <name>  specify prefix on tool names (as, ar, ld)", 64ll );
		fb_PrintString( 0, (FBSTRING*)vr$11, 1 );
	}
	label$1537:;
	label$1536:;
	FBSTRING* vr$12 = fb_StrAllocTempDescZEx( (char*)"  -c               Compile only, do not link", 44ll );
	fb_PrintString( 0, (FBSTRING*)vr$12, 1 );
	FBSTRING* vr$13 = fb_StrAllocTempDescZEx( (char*)"  -C               Preserve temporary .o files", 46ll );
	fb_PrintString( 0, (FBSTRING*)vr$13, 1 );
	FBSTRING* vr$14 = fb_StrAllocTempDescZEx( (char*)"  -d <name>[=<val>]  Add a global #define", 41ll );
	fb_PrintString( 0, (FBSTRING*)vr$14, 1 );
	FBSTRING* vr$15 = fb_StrAllocTempDescZEx( (char*)"  -dll             Same as -dylib", 33ll );
	fb_PrintString( 0, (FBSTRING*)vr$15, 1 );
	FBSTRING* vr$16 = fb_StrAllocTempDescZEx( (char*)"  -dylib           Create a DLL (win32) or shared library (*nix/*BSD)", 69ll );
	fb_PrintString( 0, (FBSTRING*)vr$16, 1 );
	FBSTRING* vr$17 = fb_StrAllocTempDescZEx( (char*)"  -e               Enable runtime error checking", 48ll );
	fb_PrintString( 0, (FBSTRING*)vr$17, 1 );
	if( VERBOSE$1 == 0ll) goto label$1539;
	{
		FBSTRING* vr$18 = fb_StrAllocTempDescZEx( (char*)"  -earray          Enable array bounds checking", 47ll );
		fb_PrintString( 0, (FBSTRING*)vr$18, 1 );
		FBSTRING* vr$19 = fb_StrAllocTempDescZEx( (char*)"  -earraydims      Enable array dimensions checking", 51ll );
		fb_PrintString( 0, (FBSTRING*)vr$19, 1 );
		FBSTRING* vr$20 = fb_StrAllocTempDescZEx( (char*)"  -eassert         Enable assert() and assertwarn() checking", 60ll );
		fb_PrintString( 0, (FBSTRING*)vr$20, 1 );
		FBSTRING* vr$21 = fb_StrAllocTempDescZEx( (char*)"  -edebug          Enable __FB_DEBUG__", 38ll );
		fb_PrintString( 0, (FBSTRING*)vr$21, 1 );
		FBSTRING* vr$22 = fb_StrAllocTempDescZEx( (char*)"  -edebuginfo      Add debug info", 33ll );
		fb_PrintString( 0, (FBSTRING*)vr$22, 1 );
		FBSTRING* vr$23 = fb_StrAllocTempDescZEx( (char*)"  -elocation       Enable error location reporting", 50ll );
		fb_PrintString( 0, (FBSTRING*)vr$23, 1 );
		FBSTRING* vr$24 = fb_StrAllocTempDescZEx( (char*)"  -enullptr        Enable null-pointer checking", 47ll );
		fb_PrintString( 0, (FBSTRING*)vr$24, 1 );
		FBSTRING* vr$25 = fb_StrAllocTempDescZEx( (char*)"  -eunwind         Enable call stack unwind information", 55ll );
		fb_PrintString( 0, (FBSTRING*)vr$25, 1 );
		FBSTRING* vr$26 = fb_StrAllocTempDescZEx( (char*)"  -entry <name>    Change the entry point of the program from main()", 68ll );
		fb_PrintString( 0, (FBSTRING*)vr$26, 1 );
	}
	label$1539:;
	label$1538:;
	FBSTRING* vr$27 = fb_StrAllocTempDescZEx( (char*)"  -ex              -e plus RESUME support", 41ll );
	fb_PrintString( 0, (FBSTRING*)vr$27, 1 );
	FBSTRING* vr$28 = fb_StrAllocTempDescZEx( (char*)"  -exx             -ex plus array bounds/null-pointer checking", 62ll );
	fb_PrintString( 0, (FBSTRING*)vr$28, 1 );
	FBSTRING* vr$29 = fb_StrAllocTempDescZEx( (char*)"  -export          Export symbols for dynamic linkage", 53ll );
	fb_PrintString( 0, (FBSTRING*)vr$29, 1 );
	if( VERBOSE$1 == 0ll) goto label$1541;
	{
		FBSTRING* vr$30 = fb_StrAllocTempDescZEx( (char*)"  -fbgfx           Link to the appropriate libfbgfx variant (normally automatic)", 80ll );
		fb_PrintString( 0, (FBSTRING*)vr$30, 1 );
	}
	label$1541:;
	label$1540:;
	FBSTRING* vr$31 = fb_StrAllocTempDescZEx( (char*)"  -forcelang <name>  Override #lang statements in source code", 61ll );
	fb_PrintString( 0, (FBSTRING*)vr$31, 1 );
	if( VERBOSE$1 == 0ll) goto label$1543;
	{
		FBSTRING* vr$32 = fb_StrAllocTempDescZEx( (char*)"  -fpmode fast|precise  Select floating-point math accuracy/speed", 65ll );
		fb_PrintString( 0, (FBSTRING*)vr$32, 1 );
		FBSTRING* vr$33 = fb_StrAllocTempDescZEx( (char*)"  -fpu x87|sse|neon  Set target FPU", 35ll );
		fb_PrintString( 0, (FBSTRING*)vr$33, 1 );
	}
	label$1543:;
	label$1542:;
	FBSTRING* vr$34 = fb_StrAllocTempDescZEx( (char*)"  -g               Add debug info, enable __FB_DEBUG__, and enable assert()", 75ll );
	fb_PrintString( 0, (FBSTRING*)vr$34, 1 );
	if( VERBOSE$1 == 0ll) goto label$1545;
	{
		FBSTRING* vr$35 = fb_StrAllocTempDescZEx( (char*)"  -gen gas         Select GNU gas 32-bit assembler backend", 58ll );
		fb_PrintString( 0, (FBSTRING*)vr$35, 1 );
		FBSTRING* vr$36 = fb_StrAllocTempDescZEx( (char*)"  -gen gas64       Select GNU gas 64-bit assembler backend", 58ll );
		fb_PrintString( 0, (FBSTRING*)vr$36, 1 );
		FBSTRING* vr$37 = fb_StrAllocTempDescZEx( (char*)"  -gen gcc         Select GNU gcc C backend", 43ll );
		fb_PrintString( 0, (FBSTRING*)vr$37, 1 );
		FBSTRING* vr$38 = fb_StrAllocTempDescZEx( (char*)"  -gen llvm        Select LLVM backend", 38ll );
		fb_PrintString( 0, (FBSTRING*)vr$38, 1 );
		FBSTRING* vr$39 = fb_StrAllocTempDescZEx( (char*)"  -gen clang       Select clang C backend", 41ll );
		fb_PrintString( 0, (FBSTRING*)vr$39, 1 );
	}
	goto label$1544;
	label$1545:;
	{
		FBSTRING* vr$40 = fb_StrAllocTempDescZEx( (char*)"  -gen <backend>   Select code generation backend (gas|gas64|gcc|llvm|clang)", 76ll );
		fb_PrintString( 0, (FBSTRING*)vr$40, 1 );
	}
	label$1544:;
	FBSTRING* vr$41 = fb_StrAllocTempDescZEx( (char*)"  [-]-help         Show this help output; use '-help -v' to show verbose help", 77ll );
	fb_PrintString( 0, (FBSTRING*)vr$41, 1 );
	FBSTRING* vr$42 = fb_StrAllocTempDescZEx( (char*)"  -i <path>        Add an include file search path", 50ll );
	fb_PrintString( 0, (FBSTRING*)vr$42, 1 );
	FBSTRING* vr$43 = fb_StrAllocTempDescZEx( (char*)"  -include <file>  Pre-#include a file for each input .bas", 58ll );
	fb_PrintString( 0, (FBSTRING*)vr$43, 1 );
	FBSTRING* vr$44 = fb_StrAllocTempDescZEx( (char*)"  -l <name>        Link in a library", 36ll );
	fb_PrintString( 0, (FBSTRING*)vr$44, 1 );
	FBSTRING* vr$45 = fb_StrAllocTempDescZEx( (char*)"  -lang <name>     Select FB dialect: fb, deprecated, fblite, qb", 64ll );
	fb_PrintString( 0, (FBSTRING*)vr$45, 1 );
	FBSTRING* vr$46 = fb_StrAllocTempDescZEx( (char*)"  -lib             Create a static library", 42ll );
	fb_PrintString( 0, (FBSTRING*)vr$46, 1 );
	FBSTRING* vr$47 = fb_StrAllocTempDescZEx( (char*)"  -m <name>        Specify main module (default if not -c: first input .bas)", 76ll );
	fb_PrintString( 0, (FBSTRING*)vr$47, 1 );
	FBSTRING* vr$48 = fb_StrAllocTempDescZEx( (char*)"  -map <file>      Save linking map to file", 43ll );
	fb_PrintString( 0, (FBSTRING*)vr$48, 1 );
	FBSTRING* vr$49 = fb_StrAllocTempDescZEx( (char*)"  -maxerr <n>      Only show <n> errors", 39ll );
	fb_PrintString( 0, (FBSTRING*)vr$49, 1 );
	FBSTRING* vr$50 = fb_StrAllocTempDescZEx( (char*)"  -mt              Use thread-safe FB runtime", 45ll );
	fb_PrintString( 0, (FBSTRING*)vr$50, 1 );
	FBSTRING* vr$51 = fb_StrAllocTempDescZEx( (char*)"  -nodeflibs       Do not include the default libraries when linking", 68ll );
	fb_PrintString( 0, (FBSTRING*)vr$51, 1 );
	FBSTRING* vr$52 = fb_StrAllocTempDescZEx( (char*)"  -noerrline       Do not show source context in error messages", 63ll );
	fb_PrintString( 0, (FBSTRING*)vr$52, 1 );
	FBSTRING* vr$53 = fb_StrAllocTempDescZEx( (char*)"  -nolib <a,b,c>   Do not include the specified libraries when linking", 70ll );
	fb_PrintString( 0, (FBSTRING*)vr$53, 1 );
	FBSTRING* vr$54 = fb_StrAllocTempDescZEx( (char*)"  -noobjinfo       Do not read/write compile-time info from/to .o and .a files", 78ll );
	fb_PrintString( 0, (FBSTRING*)vr$54, 1 );
	FBSTRING* vr$55 = fb_StrAllocTempDescZEx( (char*)"  -nostrip         Do not strip symbol information from the output file", 71ll );
	fb_PrintString( 0, (FBSTRING*)vr$55, 1 );
	FBSTRING* vr$56 = fb_StrAllocTempDescZEx( (char*)"  -o <file>        Set .o (or -pp .bas) file name for prev/next input file", 74ll );
	fb_PrintString( 0, (FBSTRING*)vr$56, 1 );
	FBSTRING* vr$57 = fb_StrAllocTempDescZEx( (char*)"  -O <value>       Optimization level (default: 0)", 50ll );
	fb_PrintString( 0, (FBSTRING*)vr$57, 1 );
	FBSTRING* vr$58 = fb_StrAllocTempDescZEx( (char*)"  -p <path>        Add a library search path", 44ll );
	fb_PrintString( 0, (FBSTRING*)vr$58, 1 );
	FBSTRING* vr$59 = fb_StrAllocTempDescZEx( (char*)"  -pic             Generate position-independent code (non-x86 Unix shared libs)", 80ll );
	fb_PrintString( 0, (FBSTRING*)vr$59, 1 );
	FBSTRING* vr$60 = fb_StrAllocTempDescZEx( (char*)"  -pp              Write out preprocessed input file (.pp.bas) only", 67ll );
	fb_PrintString( 0, (FBSTRING*)vr$60, 1 );
	FBSTRING* vr$61 = fb_StrAllocTempDescZEx( (char*)"  -prefix <path>   Set the compiler prefix path", 47ll );
	fb_PrintString( 0, (FBSTRING*)vr$61, 1 );
	FBSTRING* vr$62 = fb_StrAllocTempDescZEx( (char*)"  -print host|target  Display host/target system name", 53ll );
	fb_PrintString( 0, (FBSTRING*)vr$62, 1 );
	FBSTRING* vr$63 = fb_StrAllocTempDescZEx( (char*)"  -print fblibdir  Display the compiler's lib/ path", 51ll );
	fb_PrintString( 0, (FBSTRING*)vr$63, 1 );
	FBSTRING* vr$64 = fb_StrAllocTempDescZEx( (char*)"  -print x         Display output binary/library file name (if known)", 69ll );
	fb_PrintString( 0, (FBSTRING*)vr$64, 1 );
	if( VERBOSE$1 == 0ll) goto label$1547;
	{
		FBSTRING* vr$65 = fb_StrAllocTempDescZEx( (char*)"  -print fork-id   Display compiler's fork identifier (if set)", 62ll );
		fb_PrintString( 0, (FBSTRING*)vr$65, 1 );
		FBSTRING* vr$66 = fb_StrAllocTempDescZEx( (char*)"  -print sha-1     Display compiler's source code commit sha-1 (if known)", 73ll );
		fb_PrintString( 0, (FBSTRING*)vr$66, 1 );
	}
	label$1547:;
	label$1546:;
	FBSTRING* vr$67 = fb_StrAllocTempDescZEx( (char*)"  -profile         Enable function profiling", 44ll );
	fb_PrintString( 0, (FBSTRING*)vr$67, 1 );
	FBSTRING* vr$68 = fb_StrAllocTempDescZEx( (char*)"  -profgen         Set the profiling code generation type (gmon|fb|cycles)", 74ll );
	fb_PrintString( 0, (FBSTRING*)vr$68, 1 );
	FBSTRING* vr$69 = fb_StrAllocTempDescZEx( (char*)"  -r               Write out .asm/.c/.ll (-gen gas/gcc/llvm) only", 65ll );
	fb_PrintString( 0, (FBSTRING*)vr$69, 1 );
	FBSTRING* vr$70 = fb_StrAllocTempDescZEx( (char*)"  -rr              Write out the final .asm only", 48ll );
	fb_PrintString( 0, (FBSTRING*)vr$70, 1 );
	FBSTRING* vr$71 = fb_StrAllocTempDescZEx( (char*)"  -R               Preserve temporary .asm/.c/.ll/.def files", 60ll );
	fb_PrintString( 0, (FBSTRING*)vr$71, 1 );
	FBSTRING* vr$72 = fb_StrAllocTempDescZEx( (char*)"  -RR              Preserve the final .asm file", 47ll );
	fb_PrintString( 0, (FBSTRING*)vr$72, 1 );
	FBSTRING* vr$73 = fb_StrAllocTempDescZEx( (char*)"  -s console|gui   Select win32 subsystem", 41ll );
	fb_PrintString( 0, (FBSTRING*)vr$73, 1 );
	FBSTRING* vr$74 = fb_StrAllocTempDescZEx( (char*)"  -showincludes    Display a tree of file names of #included files", 66ll );
	fb_PrintString( 0, (FBSTRING*)vr$74, 1 );
	FBSTRING* vr$75 = fb_StrAllocTempDescZEx( (char*)"  -static          Prefer static libraries over dynamic ones when linking", 73ll );
	fb_PrintString( 0, (FBSTRING*)vr$75, 1 );
	FBSTRING* vr$76 = fb_StrAllocTempDescZEx( (char*)"  -strip           Omit all symbol information from the output file", 67ll );
	fb_PrintString( 0, (FBSTRING*)vr$76, 1 );
	FBSTRING* vr$77 = fb_StrAllocTempDescZEx( (char*)"  -sysroot <path>  Linker sysroot, needed by some cross-compiling toolchains", 76ll );
	fb_PrintString( 0, (FBSTRING*)vr$77, 1 );
	FBSTRING* vr$78 = fb_StrAllocTempDescZEx( (char*)"  -t <value>       Set .exe stack size in kbytes, default: 1024 (win32/dos)", 75ll );
	fb_PrintString( 0, (FBSTRING*)vr$78, 1 );
	if( VERBOSE$1 == 0ll) goto label$1549;
	{
		FBSTRING* vr$79 = fb_StrAllocTempDescZEx( (char*)"  -target <name>   Set cross-compilation target", 47ll );
		fb_PrintString( 0, (FBSTRING*)vr$79, 1 );
	}
	goto label$1548;
	label$1549:;
	{
		FBSTRING* vr$80 = fb_StrAllocTempDescZEx( (char*)"  -target <name>   Set cross-compilation target", 47ll );
		fb_PrintString( 0, (FBSTRING*)vr$80, 1 );
	}
	label$1548:;
	FBSTRING* vr$81 = fb_StrAllocTempDescZEx( (char*)"  -title <name>    Set XBE display title (xbox)", 47ll );
	fb_PrintString( 0, (FBSTRING*)vr$81, 1 );
	FBSTRING* vr$82 = fb_StrAllocTempDescZEx( (char*)"  -v               Be verbose", 29ll );
	fb_PrintString( 0, (FBSTRING*)vr$82, 1 );
	FBSTRING* vr$83 = fb_StrAllocTempDescZEx( (char*)"  -vec <n>         Automatic vectorization level (default: 0)", 61ll );
	fb_PrintString( 0, (FBSTRING*)vr$83, 1 );
	FBSTRING* vr$84 = fb_StrAllocTempDescZEx( (char*)"  [-]-version      Show compiler version", 40ll );
	fb_PrintString( 0, (FBSTRING*)vr$84, 1 );
	FBSTRING* vr$85 = fb_StrAllocTempDescZEx( (char*)"  -w all|pedantic|<n>  Set min warning level: all, pedantic or a value", 70ll );
	fb_PrintString( 0, (FBSTRING*)vr$85, 1 );
	if( VERBOSE$1 == 0ll) goto label$1551;
	{
		FBSTRING* vr$86 = fb_StrAllocTempDescZEx( (char*)"  -w all           Enable all warnings", 38ll );
		fb_PrintString( 0, (FBSTRING*)vr$86, 1 );
		FBSTRING* vr$87 = fb_StrAllocTempDescZEx( (char*)"  -w none          Disable all warnings", 39ll );
		fb_PrintString( 0, (FBSTRING*)vr$87, 1 );
		FBSTRING* vr$88 = fb_StrAllocTempDescZEx( (char*)"  -w param         Enable parameter warnings", 44ll );
		fb_PrintString( 0, (FBSTRING*)vr$88, 1 );
		FBSTRING* vr$89 = fb_StrAllocTempDescZEx( (char*)"  -w escape        Enable string escape sequence warnings", 57ll );
		fb_PrintString( 0, (FBSTRING*)vr$89, 1 );
		FBSTRING* vr$90 = fb_StrAllocTempDescZEx( (char*)"  -w next          Enable next statement warnings", 49ll );
		fb_PrintString( 0, (FBSTRING*)vr$90, 1 );
		FBSTRING* vr$91 = fb_StrAllocTempDescZEx( (char*)"  -w signedness    Enable type signedness warnings", 50ll );
		fb_PrintString( 0, (FBSTRING*)vr$91, 1 );
		FBSTRING* vr$92 = fb_StrAllocTempDescZEx( (char*)"  -w constness     Enable const type warnings", 45ll );
		fb_PrintString( 0, (FBSTRING*)vr$92, 1 );
		FBSTRING* vr$93 = fb_StrAllocTempDescZEx( (char*)"  -w suffix        Enable invalid suffix warnings", 49ll );
		fb_PrintString( 0, (FBSTRING*)vr$93, 1 );
		FBSTRING* vr$94 = fb_StrAllocTempDescZEx( (char*)"  -w error         Report warnings as errors", 44ll );
		fb_PrintString( 0, (FBSTRING*)vr$94, 1 );
		FBSTRING* vr$95 = fb_StrAllocTempDescZEx( (char*)"  -w upcast        Enable warning when up-casting discards initializers", 71ll );
		fb_PrintString( 0, (FBSTRING*)vr$95, 1 );
	}
	label$1551:;
	label$1550:;
	FBSTRING* vr$96 = fb_StrAllocTempDescZEx( (char*)"  -Wa <a,b,c>      Pass options to 'as'", 39ll );
	fb_PrintString( 0, (FBSTRING*)vr$96, 1 );
	FBSTRING* vr$97 = fb_StrAllocTempDescZEx( (char*)"  -Wc <a,b,c>      Pass options to 'gcc' (-gen gcc) or 'llc' (-gen llvm)", 72ll );
	fb_PrintString( 0, (FBSTRING*)vr$97, 1 );
	FBSTRING* vr$98 = fb_StrAllocTempDescZEx( (char*)"  -Wl <a,b,c>      Pass options to 'ld'", 39ll );
	fb_PrintString( 0, (FBSTRING*)vr$98, 1 );
	FBSTRING* vr$99 = fb_StrAllocTempDescZEx( (char*)"  -x <file>        Set output executable/library file name", 58ll );
	fb_PrintString( 0, (FBSTRING*)vr$99, 1 );
	if( VERBOSE$1 == 0ll) goto label$1553;
	{
		FBSTRING* vr$100 = fb_StrAllocTempDescZEx( (char*)"  -z fbrt          Link with 'fbrt' instead of 'fb' runtime library", 67ll );
		fb_PrintString( 0, (FBSTRING*)vr$100, 1 );
		FBSTRING* vr$101 = fb_StrAllocTempDescZEx( (char*)"  -z gosub-setjmp  Use setjmp/longjmp to implement GOSUB", 56ll );
		fb_PrintString( 0, (FBSTRING*)vr$101, 1 );
		FBSTRING* vr$102 = fb_StrAllocTempDescZEx( (char*)"  -z no-thiscall   Don't use '__thiscall' calling convention", 60ll );
		fb_PrintString( 0, (FBSTRING*)vr$102, 1 );
		FBSTRING* vr$103 = fb_StrAllocTempDescZEx( (char*)"  -z no-fastcall   Don't use '__fastcall' calling convention", 60ll );
		fb_PrintString( 0, (FBSTRING*)vr$103, 1 );
		FBSTRING* vr$104 = fb_StrAllocTempDescZEx( (char*)"  -z nobuiltins    Disable all non-required builtin procedure definitions", 73ll );
		fb_PrintString( 0, (FBSTRING*)vr$104, 1 );
		FBSTRING* vr$105 = fb_StrAllocTempDescZEx( (char*)"  -z nocmdline     Disable #cmdline source directives", 53ll );
		fb_PrintString( 0, (FBSTRING*)vr$105, 1 );
		FBSTRING* vr$106 = fb_StrAllocTempDescZEx( (char*)"  -z optabstract   Only supports optimizing purely abstract types", 65ll );
		fb_PrintString( 0, (FBSTRING*)vr$106, 1 );
		FBSTRING* vr$107 = fb_StrAllocTempDescZEx( (char*)"  -z retinflts     Enable returning some types in floating point registers", 74ll );
		fb_PrintString( 0, (FBSTRING*)vr$107, 1 );
		FBSTRING* vr$108 = fb_StrAllocTempDescZEx( (char*)"  -z valist-as-ptr Use pointer expressions to implement CVA_*() macros", 70ll );
		fb_PrintString( 0, (FBSTRING*)vr$108, 1 );
	}
	goto label$1552;
	label$1553:;
	{
		FBSTRING* vr$109 = fb_StrAllocTempDescZEx( (char*)"  -z <option>      Extended options (see fbc -help -v)", 54ll );
		fb_PrintString( 0, (FBSTRING*)vr$109, 1 );
	}
	label$1552:;
	label$1535:;
}

static void HPRINTVERSION( int64 VERBOSE$1 )
{
	FBSTRING TMP$860$1;
	FBSTRING TMP$861$1;
	FBSTRING TMP$862$1;
	FBSTRING TMP$863$1;
	label$1558:;
	FBSTRING CONFIG$1;
	__builtin_memset( &CONFIG$1, 0, 24ll );
	int64 vr$1 = FBGETHOSTBITS(  );
	FBSTRING* vr$2 = fb_LongintToStr( vr$1 );
	FBSTRING* vr$3 = FBGETHOSTID(  );
	__builtin_memset( &TMP$860$1, 0, 24ll );
	FBSTRING* vr$6 = fb_StrConcat( &TMP$860$1, (void*)"FreeBASIC Compiler - Version 1.20.0 (2026-11-30), built for ", 61ll, (void*)vr$3, -1ll );
	__builtin_memset( &TMP$861$1, 0, 24ll );
	FBSTRING* vr$9 = fb_StrConcat( &TMP$861$1, (void*)vr$6, -1ll, (void*)" (", 3ll );
	__builtin_memset( &TMP$862$1, 0, 24ll );
	FBSTRING* vr$12 = fb_StrConcat( &TMP$862$1, (void*)vr$9, -1ll, (void*)vr$2, -1ll );
	__builtin_memset( &TMP$863$1, 0, 24ll );
	FBSTRING* vr$15 = fb_StrConcat( &TMP$863$1, (void*)vr$12, -1ll, (void*)"bit)", 5ll );
	fb_PrintString( 0, (FBSTRING*)vr$15, 1 );
	FBSTRING* vr$16 = fb_StrAllocTempDescZEx( (char*)"Copyright (C) 2004-2025 The FreeBASIC development team.", 55ll );
	fb_PrintString( 0, (FBSTRING*)vr$16, 1 );
	int64 vr$18 = fb_StrLen( (void*)&CONFIG$1, -1ll );
	if( vr$18 <= 0ll) goto label$1561;
	{
		fb_PrintString( 0, (FBSTRING*)&CONFIG$1, 1 );
	}
	label$1561:;
	label$1560:;
	if( VERBOSE$1 == 0ll) goto label$1563;
	{
		FBCPRINTTARGETINFO(  );
		goto label$1565;
		{
			FBSTRING* vr$20 = fb_StrAllocTempDescZEx( (char*)"source sha-1: ", 14ll );
			fb_PrintString( 0, (FBSTRING*)vr$20, 1 );
		}
		label$1565:;
		label$1564:;
		goto label$1567;
		{
			FBSTRING* vr$21 = fb_StrAllocTempDescZEx( (char*)"fbc fork id:  ", 14ll );
			fb_PrintString( 0, (FBSTRING*)vr$21, 1 );
		}
		label$1567:;
		label$1566:;
	}
	label$1563:;
	label$1562:;
	fb_StrDelete( (FBSTRING*)&CONFIG$1 );
	label$1559:;
}

__attribute__(( constructor )) static void _GLOBAL__I( void )
{
	label$1625:;
	_ZN6FBCCTXC1Ev( &FBC$ );
	label$1626:;
}

__attribute__(( destructor )) static void _GLOBAL__D( void )
{
	label$1628:;
	_ZN6FBCCTXD1Ev( &FBC$ );
	label$1629:;
}
