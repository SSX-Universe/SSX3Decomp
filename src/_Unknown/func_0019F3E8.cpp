#include "common.h"
#include "ai/rideranim.h"

INCLUDE_ASM("_Unknown/func_0019F3E8", setPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setPose(const tPose& pose)
{
    mPose = pose;
    func_0019F2D0();
}
#endif
