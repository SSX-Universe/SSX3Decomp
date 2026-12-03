#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// Moves the rider pose by offset, turned by its rotation (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F418", func_0019F418__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F418(const t4Vector& offset)
{
    mPose.translate(offset);
    func_0019F2D0();
}
#endif
