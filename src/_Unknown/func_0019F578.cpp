#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// Moves the board pose by offset, turned by its rotation (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F578", func_0019F578__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F578(const t4Vector& offset)
{
    mBoardPose.translate(offset);
    func_0019F2D0();
}
#endif
