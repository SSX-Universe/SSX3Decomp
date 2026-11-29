#include "common.h"
#include "object/animdelta.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_003592D0", updateNode__14cAnimDeltaNode);
#ifdef SKIP_ASM
// While there's delta left to apply, plays the animation and uses it up. After that, waits out the delay
// and ends the node.
bool cAnimDeltaNode::updateNode()
{
    clearFrameEvent();
    if (!AnimComplete) {
        if (Delta > 0.0f) {
            if (Delay >= 0) {
                if (Delay == 0 && Delta > 0.0f) {
                    Delta -= EA::Math::fAbs(AnimSpeed);
                    if (Delta < 0.0f) {
                        Delta = 0.0f;
                    }
                }
                cAnimObjectNode::updateNode();
                if (Delta > 0.0f) {
                    AnimActive = true;
                } else {
                    AnimActive = false;
                }
            } else {
                Flags |= 1;
            }
        } else {
            if (Delay > 0) {
                Delay--;
            }
            if (AnimComplete) {
                expire(true);
                return false;
            }
            Flags |= 1;
        }
    }
    return true;
}
#endif
