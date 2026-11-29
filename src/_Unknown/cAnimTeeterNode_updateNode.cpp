#include "common.h"
#include "eamath.h"
#include "object/animteeter.h"
#include "util/objectinterface.h"

INCLUDE_ASM("_Unknown/cAnimTeeterNode_updateNode", updateNode__15cAnimTeeterNode);
#ifdef SKIP_ASM
// Integrates the spring and damper, bouncing off the ends of the animation range.
bool cAnimTeeterNode::updateNode()
{
    FrameStart = CurrTime;
    float dt = cObjectInterface::getUpdateTime();
    float torque = TorqueScale * TorqueSum;
    if (TorqueScale < 0.0f) {
        torque = -torque;
    }
    float accel = -Spring * (CurrTime - PivotTime) + torque;
    accel += -Damp * W;
    AnimSpeed = W * dt;
    if (MaxAnimSpeed < EA::Math::fAbs(AnimSpeed)) {
        if (AnimSpeed < 0.0f) {
            AnimSpeed = -MaxAnimSpeed;
        } else {
            AnimSpeed = MaxAnimSpeed;
        }
    }
    CurrTime += AnimSpeed;
    FrameEnd = CurrTime;
    W += accel * dt;
    if (CurrTime < FromTime) {
        CurrTime = FromTime;
        if (0.1f < EA::Math::fAbs(W)) {
            W *= BounceFactor;
        } else {
            AnimSpeed = 0.0f;
            W = 0.0f;
        }
    } else if (ToTime < CurrTime) {
        CurrTime = ToTime;
        if (0.1f < EA::Math::fAbs(W)) {
            W *= BounceFactor;
        } else {
            AnimSpeed = 0.0f;
            W = 0.0f;
        }
    }
    TorqueSum = 0.0f;
    CacheTime = CurrTime;
    if (!frameUpdate()) {
        return false;
    }
    setRootTransformDirty();
    return true;
}
#endif
