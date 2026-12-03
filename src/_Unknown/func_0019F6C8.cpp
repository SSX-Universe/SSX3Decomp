#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// Sets the skeleton pose position of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F6C8", func_0019F6C8__8cFERideriRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F6C8(int bone, const t4Vector& position)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].P = position;
}
#endif
