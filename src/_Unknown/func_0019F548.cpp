#include "common.h"
#include "ai/rideranim.h"

INCLUDE_ASM("_Unknown/func_0019F548", setBoardPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setBoardPose(const tPose& pose)
{
    mBoardPose = pose;
    func_0019F2D0();
}
#endif
