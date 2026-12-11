#include "common.h"

INCLUDE_ASM("_Unknown/func_003A65D8", InitUIStateFlags);
#ifdef SKIP_ASM
// Sets the halfword to 0x218 and returns the pointer.
extern "C" short* InitUIStateFlags(short* p)
{
    *p = 0x218;
    return p;
}
#endif
