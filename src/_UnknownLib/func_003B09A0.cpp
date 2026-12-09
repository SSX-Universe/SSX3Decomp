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

class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    virtual ~PS2_SONY_CODEC_INTERNAL();

    /* 0x04 */ char Unknown04[0x14];
    /* 0x18 */ tUnknownDLNode mFrames;     // frames in use (the nodes sit at 0x8 in a frame)
    /* 0x20 */ tUnknownDLNode mFreeFrames; // frames nobody holds
    /* 0x28 */ char Unknown28[0x4];
    /* 0x2C */ void* Unknown2C; // freed through rcmp_sys
    /* 0x30 */ char Unknown30[0x48];
    /* 0x78 */ void* Unknown78; // likewise
};

INCLUDE_ASM("_UnknownLib/func_003B09A0", _$_23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 88.27%: same behaviour (see docs/problematic_functions.md).
// Frees its buffers, destroys every frame in its two lists (TDLList::~TDLList and TDLNode::Remove, inlined) and
// resets the lists' ends to 7.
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
    while (mFrames.next != &mFrames) {
        tUnknownDLNode* node = mFrames.next;
        tUnknownDLNode* next = node->next;
        tUnknownDLNode* prev = node->prev;
        prev->next = next;
        next->prev = prev;
        node->next = reinterpret_cast<tUnknownDLNode*>(0xB);
        node->prev = reinterpret_cast<tUnknownDLNode*>(0xB);
        char* frame = node ? reinterpret_cast<char*>(node) - 8 : 0;
        if (frame) {
            func_003B08E0(frame, 3);
        }
    }
    while (mFreeFrames.next != &mFreeFrames) {
        tUnknownDLNode* node = mFreeFrames.next;
        tUnknownDLNode* next = node->next;
        tUnknownDLNode* prev = node->prev;
        prev->next = next;
        next->prev = prev;
        node->next = reinterpret_cast<tUnknownDLNode*>(0xB);
        node->prev = reinterpret_cast<tUnknownDLNode*>(0xB);
        char* frame = node ? reinterpret_cast<char*>(node) - 8 : 0;
        if (frame) {
            func_003B08E0(frame, 3);
        }
    }
    mFreeFrames.next = reinterpret_cast<tUnknownDLNode*>(7);
    mFreeFrames.prev = reinterpret_cast<tUnknownDLNode*>(7);
    mFrames.next = reinterpret_cast<tUnknownDLNode*>(7);
    mFrames.prev = reinterpret_cast<tUnknownDLNode*>(7);
}
#endif
