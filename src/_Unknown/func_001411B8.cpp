#include "common.h"

INCLUDE_ASM("_Unknown/func_001411B8", func_001411B8);
#ifdef SKIP_ASM
// Returns the address of the member at +0x30.
extern "C" char* func_001411B8(char* self)
{
    return self + 0x30;
}
#endif
