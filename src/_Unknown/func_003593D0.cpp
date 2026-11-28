#include "common.h"
#include "object/animdelta.h"

INCLUDE_ASM("_Unknown/func_003593D0", signal__14cAnimDeltaNodeif);

#ifdef SKIP_ASM
// Signal 0x8C advances the delta by a number of frames (30 a second).
void cAnimDeltaNode::signal(int signal, float value)
{
    if (signal == 0x8C) {
        Delta += value * (1.0f / 30.0f);
    } else {
        cAnimObjectNode::signal(signal, value);
    }
}
#endif
