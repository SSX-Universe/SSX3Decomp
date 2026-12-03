#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// Sets the skeleton pose rotation of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F718", func_0019F718__8cFERideriRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F718(int bone, const t4Vector& rotation)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].Q = rotation;
}
#endif
