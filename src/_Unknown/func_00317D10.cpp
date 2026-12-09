#include "common.h"

INCLUDE_ASM("_Unknown/func_00317D10", bxSetOutputChannels__FUi);
#ifdef SKIP_ASM
#include "bx/bxutil.h"

void bxSetOutputChannels(unsigned int mask)
{
    OutputChannelMask = mask;
}
#endif
