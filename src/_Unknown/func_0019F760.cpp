#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// How far through its animation the body sequencer is (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F760", func_0019F760__8cFERider);
#ifdef SKIP_ASM
float cFERider::func_0019F760()
{
    return mpRiderAnim->getCurrentAnimFramePercent(kSEQR_Body);
}
#endif
