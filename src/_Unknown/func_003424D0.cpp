#include "common.h"
#include "object/animteeter.h"

INCLUDE_ASM("_Unknown/func_003424D0", getAnimSpeed__15cAnimTeeterNode);
#ifdef SKIP_ASM
// 0 when the animation is stopped at the end it is running towards.
float cAnimTeeterNode::getAnimSpeed()
{
    if (CurrTime <= FromTime && AnimSpeed < 0.0f) {
        return 0.0f;
    }
    if (CurrTime >= ToTime && AnimSpeed > 0.0f) {
        return 0.0f;
    }
    return AnimSpeed;
}
#endif
