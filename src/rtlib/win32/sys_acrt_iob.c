/* __acrt_iob_func() for stdin/stdout/stderr in inc/crt/win32/stdio.bi (win64):
   MinGW-w64 has it since v6 for msvcrt and UCRT; older toolchains only
   have __iob_func(), so provide it here for them */

#include "../fb.h"
#include <stdio.h>

#if defined(HOST_MINGW) && defined(HOST_X86_64) && \
	defined(__MINGW64_VERSION_MAJOR) && (__MINGW64_VERSION_MAJOR < 6)

FILE *__cdecl __acrt_iob_func( unsigned index )
{
	return &(__iob_func()[index]);
}

#endif
