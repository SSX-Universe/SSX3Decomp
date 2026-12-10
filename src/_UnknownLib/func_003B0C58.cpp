#include "common.h"
#include "movie/movieplayer.h"
#include "libmpeg.h"

struct tUnknownDLNode { // the PSP's RCON::DLNode (next, prev)
    /* 0x0 */ tUnknownDLNode* next;
    /* 0x4 */ tUnknownDLNode* prev;
};

extern char D_004953E8[]; // the empty allocation name
extern char D_004953F0[]; // "RCMP::mpegbuff"
extern char D_00495400[]; // "RCMP::chunkbuff"

namespace RCMP {
// A decoded frame as the PS2 codec keeps it (see PS2_SONY_CODEC_INTERNAL_CreateFrame).
class PspSonyFrame {
public:
    PspSonyFrame(unsigned int width, unsigned int height);
    static void* operator new(unsigned int size)
    {
        return rcmp_sys.Alloc(D_004953E8, size, 0, 0, rcmp_sys.Unknown8);
    }

    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tUnknownDLNode node;
    /* 0x10 */ char Unknown10[0x4];
};
}

// The PS2 Sony movie codec (0x80 bytes).
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    virtual int Init(RCMP::DECODER* decoder, RCMP::CHUNK* chunk);

    // Allocates a frame and puts it on the front of the free list (CreateFrame, inlined).
    void AddFrame(unsigned int width, unsigned int height)
    {
        RCMP::PspSonyFrame* frame = new RCMP::PspSonyFrame(width, height);
        tUnknownDLNode* added = frame ? &frame->node : 0;
        tUnknownDLNode* head = mFreeFrames.next;
        mFreeFrames.next = added;
        head->prev = added;
        added->prev = &mFreeFrames;
        added->next = head;
    }

    /* 0x04 */ int Unknown04;
    /* 0x08 */ int mWidth;
    /* 0x0C */ int mHeight;
    /* 0x10 */ int mCurrentFrameNumber;
    /* 0x14 */ int Unknown14;              // chunks fed
    /* 0x18 */ tUnknownDLNode mFrames;
    /* 0x20 */ tUnknownDLNode mFreeFrames;
    /* 0x28 */ RCMP::DECODER* Unknown28;
    /* 0x2C */ void* Unknown2C;            // the MPEG work area
    /* 0x30 */ char mMpeg[0x48];
    /* 0x78 */ void* Unknown78;            // the chunk buffer
    /* 0x7C */ void* Unknown7C;            // its uncached accelerated address
};

// The MPEG reference decoder's current layer.
struct tUnknownLayer {
    char Unknown000[0x420];
    int Unknown420; // set for MPEG-2
};

extern tUnknownLayer D_00509648;
extern tUnknownLayer* D_0050A088 __attribute__((section(".data")));
extern int D_005094D4 __attribute__((section(".data"))); // the coded width and height, and half of each
extern int D_005094D8 __attribute__((section(".data")));
extern int D_005094DC __attribute__((section(".data")));
extern int D_005094E0 __attribute__((section(".data")));
extern int D_005094F4 __attribute__((section(".data"))); // the picture's width and height
extern int D_005094F8 __attribute__((section(".data")));
extern int D_005094FC __attribute__((section(".data"))); // the width and height in macroblocks
extern int D_00509500 __attribute__((section(".data")));
extern int D_00509524 __attribute__((section(".data"))); // progressive sequence
extern int D_00509548 __attribute__((section(".data")));
extern int D_00509584 __attribute__((section(".data"))); // picture structure
extern int D_0050958C __attribute__((section(".data")));
extern int D_005095A0 __attribute__((section(".data")));

int func_003B0B10(void* mpeg, void* unused, void* player); // the decoder's no-data callback

INCLUDE_ASM("_UnknownLib/func_003B0C58", Init__23PS2_SONY_CODEC_INTERNALPQ24RCMP7DECODERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// 99.90%: two registers swapped (see docs/problematic_functions.md).
// Reads the stream headers from the first chunk, sizes and allocates the frames and buffers and sets the MPEG
// decoder up. Returns 2 (usable).
int PS2_SONY_CODEC_INTERNAL::Init(RCMP::DECODER* decoder, RCMP::CHUNK* chunk)
{
    Unknown28 = decoder;
    mCurrentFrameNumber = 0;
    Unknown14 = 0;
    if (Unknown2C) {
        RCMP::rcmp_sys.Free(Unknown2C);
        Unknown2C = 0;
    }
    if (Unknown78) {
        RCMP::rcmp_sys.Free(Unknown78);
        Unknown78 = 0;
    }
    Unknown04 = 1;
    int data = chunk->Unknown4;
    D_0050A088 = &D_00509648;
    func_003B1228(data);
    func_003B13D8();
    int mpeg2 = D_00509648.Unknown420;
    if (mpeg2 == 0) {
        D_00509524 = 1;
        D_005095A0 = 1;
        D_00509584 = 3;
        D_0050958C = 1;
        D_00509548 = 5;
    }
    D_005094FC = (D_005094F4 + 15) / 16;
    D_00509500 = (mpeg2 != 0 && D_00509524 == 0) ? (D_005094F8 + 31) / 32 * 2 : (D_005094F8 + 15) / 16;
    int w = D_005094FC * 16;
    D_005094D4 = w;
    mWidth = w;
    int h = D_00509500 * 16;
    D_005094D8 = h;
    mHeight = h;
    D_005094DC = w >> 1;
    D_005094E0 = h >> 1;
    int n = Unknown28->m_IData.m_MaxFramesOutstanding;
    for (int i = 0; i < n; i++) {
        AddFrame(mWidth, mHeight);
    }
    Unknown2C = RCMP::rcmp_sys.Alloc(D_004953F0, mWidth * mHeight * 9 / 2 + 5996, 0, 0, RCMP::rcmp_sys.Unknown8 | 0x400);
    Unknown78 = RCMP::rcmp_sys.Alloc(D_00495400, 0x32000, 0, 0, RCMP::rcmp_sys.Unknown8 | 0x400);
    Unknown7C = (void*)(((unsigned int)Unknown78 & 0x0FFFFFFF) | 0x30000000);
    sceMpegInit();
    sceMpegCreate(mMpeg, Unknown2C, mWidth * mHeight * 9 / 2 + 5996);
    func_00402C08(mMpeg, 1, func_003B0B10, this);
    return 2;
}
#endif
