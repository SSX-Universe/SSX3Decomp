#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B1140", ReleaseFrame__23PS2_SONY_CODEC_INTERNALPQ24RCMP5FRAME);
#ifdef SKIP_ASM
// 71.83%: same behaviour (see docs/problematic_functions.md).
// Drops a reference to a frame; when none are left the frame leaves its list (DLNode::Remove, inlined) and goes on the
// tail of the free list (DLList::AddTail, inlined). PSP: PspSonyCodec::ReleaseFrame.
void PS2_SONY_CODEC_INTERNAL::ReleaseFrame(RCMP::FRAME* frame)
{
    RCMP::Ps2SonyFrame* f = reinterpret_cast<RCMP::Ps2SonyFrame*>(frame);
    f->mReferenceCount--;
    if (f->mReferenceCount <= 0) {
        RCON::DLNode* node = &f->mNode;
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
        node->Next = reinterpret_cast<RCON::DLNode*>(0xB);
        node->Prev = reinterpret_cast<RCON::DLNode*>(0xB);

        RCON::DLNode* tail = mFreeFrames.mHead.Prev;
        RCON::DLNode* added = f ? &f->mNode : 0;
        tail->Next = added;
        mFreeFrames.mHead.Prev = added;
        added->Next = &mFreeFrames.mHead;
        added->Prev = tail;
    }
}
#endif
