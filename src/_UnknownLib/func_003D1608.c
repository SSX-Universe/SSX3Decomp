#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1608", PATHI_error);
#ifdef SKIP_ASM
extern unsigned int pflock[];
void func_00411310(int unknown) __attribute__((noreturn));

// Unnamed: takes a variable argument list it never reads. Sets the flag pflock and calls func_00411310(0), which never returns.
void PATHI_error(int first, ...)
{
    pflock[0] = 0xFFFFFFFF;
    func_00411310(0);
}
#endif
