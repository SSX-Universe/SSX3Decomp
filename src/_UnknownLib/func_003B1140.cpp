#include "common.h"
#include "movie/movieplayer.h"

// The PS2 Sony movie codec (RCMP::CODEC's PS2 implementation; the PSP build's PspSonyCodec). Only what ReleaseFrame
// touches is known: its free frame list's head node sits at 0x20.
struct tUnknownDLNode { // the PSP's RCON::DLNode (next, prev)
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;
};

// A decoded frame as the PS2 codec keeps it: the list node at 0x8 (PSP TDLNode<PspSonyFrame>), then the reference count.
struct tUnknownSonyFrame {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tUnknownDLNode node;
    /* 0x10 */ int mReferenceCount;
};

class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    void ReleaseFrame(RCMP::FRAME* frame);

    /* 0x04 */ char Unknown04[0x1C];
    /* 0x20 */ tUnknownDLNode mFreeFrames; // the head of the list of frames nobody holds
};

INCLUDE_ASM("_UnknownLib/func_003B1140", ReleaseFrame__23PS2_SONY_CODEC_INTERNALPQ24RCMP5FRAME);
#ifdef SKIP_ASM
// 71.83%: same behaviour (see docs/problematic_functions.md).
// Drops a reference to a frame; when none are left the frame leaves its list (TDLNode::Remove, inlined) and goes on the
// tail of the free list (TDLList::AddTail, inlined). PSP: PspSonyCodec::ReleaseFrame.
void PS2_SONY_CODEC_INTERNAL::ReleaseFrame(RCMP::FRAME* frame)
{
    tUnknownSonyFrame* f = reinterpret_cast<tUnknownSonyFrame*>(frame);
    f->mReferenceCount--;
    if (f->mReferenceCount <= 0) {
        tUnknownDLNode* node = &f->node;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->next = reinterpret_cast<tUnknownDLNode*>(0xB);
        node->prev = reinterpret_cast<tUnknownDLNode*>(0xB);

        tUnknownDLNode* tail = mFreeFrames.prev;
        tUnknownDLNode* added = f ? &f->node : 0;
        tail->next = added;
        mFreeFrames.prev = added;
        added->next = &mFreeFrames;
        added->prev = tail;
    }
}
#endif
