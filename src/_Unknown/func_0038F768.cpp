#include "common.h"
#include "render/ps2scratchpad.h"

INCLUDE_ASM("_Unknown/func_0038F768", func_0038F768__Fv);
#ifdef SKIP_ASM
void func_0038F768()
{
    // D8_CHCR: wait for the channel's STR bit to clear.
    while (*reinterpret_cast<volatile int*>(0x1000D000) & 0x100) {
    }
}
#endif
