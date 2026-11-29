#include "common.h"
#include "ai/rideranim.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_checkForBoardPress", checkForBoardPress__6cRiderf);
#ifdef SKIP_ASM
// Starts a nose (positive) or tail board press. Not while riding a rail frontside or backside, or in the air
// when moving against the slip direction.
bool cRider::checkForBoardPress(float amount)
{
    if (amount == 0.0f) {
        return false;
    }
    if (RailslideMode == kRSM_FS || RailslideMode == kRSM_BS) {
        return false;
    }
    if (getMotionState() == 0 && Velocity * SlipDir < 0.0f) {
        return false;
    }
    if (amount > 0.0f) {
        RiderAnim->play(static_cast<tAIAnimID>(0x18), false, -1.0f); // nose press
        PressMode = kPM_Nose;
    } else {
        RiderAnim->play(static_cast<tAIAnimID>(0x20), false, -1.0f); // tail press
        PressMode = kPM_Tail;
    }
    setControlState(CS_BoardPress);
    return true;
}
#endif
