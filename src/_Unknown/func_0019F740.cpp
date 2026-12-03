#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// The body sequencer's current animation (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F740", func_0019F740__8cFERider);
#ifdef SKIP_ASM
int cFERider::func_0019F740()
{
    return mpRiderAnim->getCurrentAnimID(kSEQR_Body);
}
#endif
