#include "common.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

// The skeleton pose position of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("_Unknown/func_0019F6A8", func_0019F6A8__8cFERideri);
#ifdef SKIP_ASM
t4Vector* cFERider::func_0019F6A8(int bone)
{
    return &mpAnimModel->SkelPoses[mBoneMap[bone]].P;
}
#endif
