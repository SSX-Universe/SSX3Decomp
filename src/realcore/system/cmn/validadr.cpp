#include "common.h"
#include "realmem.h"

// File name from FIFA 2005's librealsystemz.a (validadr.cpp.obj): the PS2 address range check.

INCLUDE_ASM("realcore/system/cmn/validadr", MEMSYS_validaddress);
#ifdef SKIP_ASM
// Whether the address is in main memory (cached or either uncached mirror), the 0x10000000 registers or the
// scratchpad. The size and flags are ignored.
int MEMSYS_validaddress(const void* address, int size, int flags)
{
    unsigned int a = (unsigned int)address;
    int valid = 0;

    if ((a >= 0x00100000 && a <= 0x07FFFFFF) || (a >= 0x10000000 && a <= 0x14000000) ||
        (a >= 0x20100000 && a <= 0x27FFFFFF) || (a >= 0x30100000 && a <= 0x37FFFFFF) ||
        (a >= 0x70000000 && a <= 0x70003FFF)) {
        valid = 1;
    }
    return valid;
}
#endif
INCLUDE_ASM("realcore/system/cmn/validadr", func_003E62B0__Fv);
#ifdef SKIP_ASM
extern int D_00450DA4;

// Unnamed: traps (break) when the flag D_00450DA4 is set.
void func_003E62B0()
{
    if (D_00450DA4 != 0) {
        __asm__ volatile("break 0, 6");
    }
}
#endif
