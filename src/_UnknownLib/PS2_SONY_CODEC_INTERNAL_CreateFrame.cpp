#include "common.h"
#include "movie/movieplayer.h"

extern char D_004953E8[]; // the allocation name

// The PSP's RCON::DLNode (next, prev), and the frame the PS2 codec allocates (0x14 bytes, the list node at 0x8).
struct tUnknownDLNode {
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;
};

namespace RCMP {
class PspSonyCodec;

class PspSonyFrame {
public:
    PspSonyFrame(unsigned int width, unsigned int height, PspSonyCodec* codec);
    // Allocates through the movie library's memory hooks (inline in the PSP build too).
    static void* operator new(unsigned int size)
    {
        return rcmp_sys.Alloc(D_004953E8, size, 0, 0, rcmp_sys.Unknown8);
    }

    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tUnknownDLNode node;
    /* 0x10 */ char Unknown10[0x4];
};
}

// The PS2 Sony movie codec; only the free frame list's head at 0x20 is known here.
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    void CreateFrame(unsigned int width, unsigned int height);

    /* 0x04 */ char Unknown04[0x1C];
    /* 0x20 */ tUnknownDLNode mFreeFrames;
};

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL_CreateFrame", CreateFrame__23PS2_SONY_CODEC_INTERNALUiUi);
#ifdef SKIP_ASM
// 93.4%, see docs/problematic_functions.md. Allocates a frame and puts it on the front of the free list (TDLList::AddHead, inlined). PSP: PspSonyCodec::CreateFrame.
void PS2_SONY_CODEC_INTERNAL::CreateFrame(unsigned int width, unsigned int height)
{
    RCMP::PspSonyFrame* frame = new RCMP::PspSonyFrame(width, height, reinterpret_cast<RCMP::PspSonyCodec*>(this));
    tUnknownDLNode* added = frame ? &frame->node : 0;
    tUnknownDLNode* head = mFreeFrames.next;
    mFreeFrames.next = added;
    head->prev = added;
    added->prev = &mFreeFrames;
    added->next = head;
}
#endif
