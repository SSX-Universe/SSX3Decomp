#include "common.h"
#include "movie/movieplayer.h"

struct tUnknownSonyFrame;

// The PSP's RCON::DLNode (next, prev), with the list operations retail inlines.
struct tUnknownDLNode {
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;

    void Remove()
    {
        tUnknownDLNode* after = next;
        tUnknownDLNode* before = prev;
        before->next = after;
        after->prev = before;
        next = reinterpret_cast<tUnknownDLNode*>(0xB);
        prev = reinterpret_cast<tUnknownDLNode*>(0xB);
    }
};

// A decoded frame as the PS2 codec keeps it: the list node at 0x8, then the reference count.
struct tUnknownSonyFrame {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tUnknownDLNode node;
    /* 0x10 */ int mReferenceCount;

    static tUnknownSonyFrame* FromNode(tUnknownDLNode* n)
    {
        return n ? reinterpret_cast<tUnknownSonyFrame*>(reinterpret_cast<char*>(n) - 8) : 0;
    }
};

struct tUnknownDLList {
    tUnknownDLNode head;

    void AddTail(tUnknownSonyFrame* item)
    {
        tUnknownDLNode* added = item ? &item->node : 0;
        tUnknownDLNode* tail = head.prev;
        tail->next = added;
        head.prev = added;
        added->next = &head;
        added->prev = tail;
    }
};

class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:

    /* 0x04 */ char Unknown04[0x14];
    /* 0x18 */ tUnknownDLList mUsedFrames;
    /* 0x20 */ tUnknownDLList mFreeFrames;
};

INCLUDE_ASM("_UnknownLib/func_003B10D0", func_003B10D0__FP23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 94.04%: same code; the registers and the order of the two clearing stores differ (docs/problematic_functions.md).
// Moves the first frame of the free list to the used list and returns it with one reference, or 0 if none is free.
tUnknownSonyFrame* func_003B10D0(PS2_SONY_CODEC_INTERNAL* self)
{
    tUnknownDLNode* n = self->mFreeFrames.head.next;
    if (n != &self->mFreeFrames.head) {
        tUnknownDLList* used = &self->mUsedFrames;
        n->Remove();
        tUnknownSonyFrame* item = tUnknownSonyFrame::FromNode(n);
        used->AddTail(item);
        item->mReferenceCount = 1;
        return item;
    }
    return 0;
}
#endif
