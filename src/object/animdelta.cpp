#include "common.h"
#include "object/animdelta.h"
#include "wscript/wscriptargs.h"
#include "bx/replayframe.h"
#include "eamath.h"

INCLUDE_ASM("object/animdelta", __14cAnimDeltaNodeiP15tInstanceRecordPC18tMakeAnimDeltaData);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(const int bucket, tInstanceRecord* pInstance, const tMakeAnimDeltaData* adata)
    : cAnimObjectNode(bucket, ATYPE_ANIMDELTA, pInstance, reinterpret_cast<const tMakeAnimObjectData*>(adata))
{
    Delta = 0.0f;
    AnimActive = false;
}
#endif

INCLUDE_ASM("object/animdelta", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("object/animdelta", updateNode__14cAnimDeltaNode);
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

INCLUDE_ASM("object/animdelta", signal__14cAnimDeltaNodeif);
#ifdef SKIP_ASM
// Signal 0x8C advances the delta by a number of frames (30 a second).
void cAnimDeltaNode::signal(int signal, float arg)
{
    if (signal == 0x8C) {
        Delta += arg * (1.0f / 30.0f);
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animdelta", writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Delta), sizeof(Delta));
}
#endif
