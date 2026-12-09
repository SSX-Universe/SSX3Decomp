#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1608", func_003D1608);
#ifdef SKIP_ASM
extern unsigned int D_0044F430[];
void func_00411310(int unknown) __attribute__((noreturn));

// Unnamed: takes a variable argument list it never reads. Sets the flag D_0044F430 and calls func_00411310(0), which never returns.
void func_003D1608(int first, ...)
{
    D_0044F430[0] = 0xFFFFFFFF;
    func_00411310(0);
}
#endif
