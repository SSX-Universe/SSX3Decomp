#include "common.h"
#include "movie/movieplayer.h"

// The PSP's RCON::DLNode and TDLList: a circular list around a head node. Retail keeps every store here,
// including the poison values and the second self-link; ours drops the dead ones.
struct tUnknownDLNode {
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;

    tUnknownDLNode()
    {
        next = reinterpret_cast<tUnknownDLNode*>(3);
        prev = reinterpret_cast<tUnknownDLNode*>(3);
    }
};

struct tUnknownDLList {
    tUnknownDLNode head;

    void Clear()
    {
        head.next = &head;
        head.prev = &head;
    }
    tUnknownDLList()
    {
        Clear();
        Clear();
    }
};

class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    PS2_SONY_CODEC_INTERNAL();
    virtual ~PS2_SONY_CODEC_INTERNAL();

    /* 0x04 */ char Unknown04[0x14];
    /* 0x18 */ tUnknownDLList mFrames;
    /* 0x20 */ tUnknownDLList mFreeFrames;
    /* 0x28 */ char Unknown28[0x4];
    /* 0x2C */ void* Unknown2C;
    /* 0x30 */ char Unknown30[0x48];
    /* 0x78 */ void* Unknown78;
};

INCLUDE_ASM("_UnknownLib/func_003B0948", __23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 56.50%: same behaviour, see docs/problematic_functions.md.
// Starts with both frame lists empty and neither buffer allocated.
PS2_SONY_CODEC_INTERNAL::PS2_SONY_CODEC_INTERNAL()
{
    Unknown2C = 0;
    Unknown78 = 0;
}
#endif
