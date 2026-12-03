#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// Turns the rider pose about axis by angle (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F488", func_0019F488__8cFERiderRC8t4Vectorf);
#ifdef SKIP_ASM
void cFERider::func_0019F488(const t4Vector& axis, float angle)
{
    mPose.rotate(axis, angle);
    func_0019F2D0();
}
#endif
