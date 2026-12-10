#include "common.h"
#include "movie/movieplayer.h"

// The PS2 Sony movie codec (RCMP::CODEC's PS2 implementation; the PSP build's PspSonyCodec). Only what its destructor
// touches is known (see also func_003B1140, which declares the part ReleaseFrame uses).
struct tUnknownDLNode { // the PSP's RCON::DLNode (next, prev)
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;
};

// A frame's destructor (the PS2 PspSonyFrame's; unnamed), run with the delete flags 3 for each frame left in a list.
void func_003B08E0(void* frame, int flags);

// The PSP's RCON::TDLList: a circular list around a head node.
struct tUnknownDLList {
    tUnknownDLNode head;

    ~tUnknownDLList()
    {
        head.next = reinterpret_cast<tUnknownDLNode*>(7);
        head.prev = reinterpret_cast<tUnknownDLNode*>(7);
    }
    bool IsEmpty() { return head.next == &head; }
};

class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    virtual ~PS2_SONY_CODEC_INTERNAL();

    /* 0x04 */ char Unknown04[0x14];
    /* 0x18 */ tUnknownDLList mFrames;     // frames in use (the nodes sit at 0x8 in a frame)
    /* 0x20 */ tUnknownDLList mFreeFrames; // frames nobody holds
    /* 0x28 */ char Unknown28[0x4];
    /* 0x2C */ void* Unknown2C; // freed through rcmp_sys
    /* 0x30 */ char Unknown30[0x48];
    /* 0x78 */ void* Unknown78; // likewise
};

static inline tUnknownDLNode* Remove(tUnknownDLNode* node)
{
    tUnknownDLNode* next = node->next;
    tUnknownDLNode* prev = node->prev;
    prev->next = next;
    next->prev = prev;
    node->next = reinterpret_cast<tUnknownDLNode*>(0xB);
    node->prev = reinterpret_cast<tUnknownDLNode*>(0xB);
    return node;
}

INCLUDE_ASM("_UnknownLib/func_003B09A0", _$_23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 94.17%: same behaviour (see docs/problematic_functions.md).
// Frees its buffers and destroys every frame in its two lists.
PS2_SONY_CODEC_INTERNAL::~PS2_SONY_CODEC_INTERNAL()
{
    if (Unknown2C) {
        RCMP::rcmp_sys.Free(Unknown2C);
        Unknown2C = 0;
    }
    if (Unknown78) {
        RCMP::rcmp_sys.Free(Unknown78);
        Unknown78 = 0;
    }
    while (!mFrames.IsEmpty()) {
        tUnknownDLNode* node = Remove(mFrames.head.next);
        char* frame = node ? reinterpret_cast<char*>(node) - 8 : 0;
        if (frame) {
            func_003B08E0(frame, 3);
        }
    }
    while (!mFreeFrames.IsEmpty()) {
        tUnknownDLNode* node = Remove(mFreeFrames.head.next);
        char* frame = node ? reinterpret_cast<char*>(node) - 8 : 0;
        if (frame) {
            func_003B08E0(frame, 3);
        }
    }
}
#endif
