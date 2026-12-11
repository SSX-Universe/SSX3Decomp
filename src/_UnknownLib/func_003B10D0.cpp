#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B10D0", AllocFrame__FP23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Moves the first frame of the free list to the used list and returns it with one reference, or 0 if none is free.
RCMP::Ps2SonyFrame* AllocFrame(PS2_SONY_CODEC_INTERNAL* self)
{
    RCON::DLNode* n = self->mFreeFrames.mHead.Next;
    if (n != &self->mFreeFrames.mHead) {
        RCON::TDLList* used = &self->mUsedFrames;
        n->Remove();
        RCMP::Ps2SonyFrame* item = RCMP::Ps2SonyFrame::FromNode(n);
        used->AddTail(item ? &item->mNode : 0);
        item->mReferenceCount = 1;
        return item;
    }
    return 0;
}
#endif
