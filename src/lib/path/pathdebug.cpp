// EA PathFinder: pathdebug. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
#include "common.h"
#include "lib/path/pathi.h"

INCLUDE_ASM("lib/path/pathdebug", PATHI_error__FPCce);
#ifdef SKIP_ASM
// Unnamed: takes a variable argument list it never reads. Sets the flag pflock and calls func_00411310(0), which never
// returns.
void PATHI_error(const char* format, ...)
{
    pflock = 0xFFFFFFFF;
    func_00411310(0);
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_printf__FPce);
#ifdef SKIP_ASM
// An empty varargs hook.
void PATHI_printf(char* format, ...)
{
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_debugprintf__FPce);
#ifdef SKIP_ASM
// An empty varargs hook.
void PATHI_debugprintf(char* format, ...)
{
}
#endif

INCLUDE_ASM("lib/path/pathdebug", func_003D16C8__Fv);
#ifdef SKIP_ASM
void func_003D16C8(void)
{
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_getdebugchannels__Fv);
#ifdef SKIP_ASM
int PATHI_getdebugchannels(void)
{
    return debugchannels;
}
#endif

INCLUDE_ASM("lib/path/pathdebug", func_003D16E0__Fi);
#ifdef SKIP_ASM
int func_003D16E0(int value)
{
    return value;
}
#endif

INCLUDE_ASM("lib/path/pathdebug", func_003D16E8__Fv);
#ifdef SKIP_ASM
void func_003D16E8(void)
{
}
#endif
