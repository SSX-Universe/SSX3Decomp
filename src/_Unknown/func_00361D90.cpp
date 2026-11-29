#include "common.h"
#include "object/animcombo.h"

INCLUDE_ASM("_Unknown/func_00361D90", getAnimDir__C14cAnimComboNode);
#ifdef SKIP_ASM
// The direction of whichever animation is playing.
int cAnimComboNode::getAnimDir() const
{
    if (AnimActive2) {
        return AnimSpeed2 >= 0.0f ? 1 : -1;
    }
    return AnimSpeed >= 0.0f ? 1 : -1;
}
#endif
