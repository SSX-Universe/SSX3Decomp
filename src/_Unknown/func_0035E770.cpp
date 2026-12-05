#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035E770", getBodyPose__C15cRollerModifier);
#ifdef SKIP_ASM
// The body's pose moved back by the rotated centre-of-mass offset.
tPose cRollerModifier::getBodyPose() const
{
    tPose pose = Pose;
    pose.translate(-static_cast<const tquat&>(Pose.Q).xform(COMOffset));
    return pose;
}
#endif
