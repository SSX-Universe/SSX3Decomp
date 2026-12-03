#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// The skeleton pose rotation of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F6F0", func_0019F6F0__8cFERideri);
#ifdef SKIP_ASM
t4Vector* cFERider::func_0019F6F0(int bone)
{
    return &mpAnimModel->SkelPoses[mBoneMap[bone]].Q;
}
#endif
