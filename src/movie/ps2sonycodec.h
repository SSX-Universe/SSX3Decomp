#ifndef MOVIE_PS2SONYCODEC_H
#define MOVIE_PS2SONYCODEC_H

#pragma interface

#include "movie/movieplayer.h"

extern const char D_004953E8[]; // the codec's allocation name (empty)

// EA's intrusive doubly linked list (PSP DWARF names). The PS2 code poisons the links: 3 when a node is made, 0xB
// when it is taken out of a list and 7 when it is destroyed.
namespace RCON {
struct DLNode {
    DLNode()
    {
        Next = reinterpret_cast<DLNode*>(3);
        Prev = reinterpret_cast<DLNode*>(3);
    }
    ~DLNode()
    {
        Next = reinterpret_cast<DLNode*>(7);
        Prev = reinterpret_cast<DLNode*>(7);
    }
    // Takes the node out of its list.
    DLNode* Remove()
    {
        DLNode* next = Next;
        DLNode* prev = Prev;
        prev->Next = next;
        next->Prev = prev;
        Next = reinterpret_cast<DLNode*>(0xB);
        Prev = reinterpret_cast<DLNode*>(0xB);
        return this;
    }

    /* 0x0 */ DLNode* Next;
    /* 0x4 */ DLNode* Prev;
};

// A circular list around a head node.
struct DLList {
    // Clear comes first: GCC 2.95 only inlines it into the constructor when its body has been seen.
    void Clear()
    {
        mHead.Next = &mHead;
        mHead.Prev = &mHead;
    }
    DLList() { Clear(); }
    int IsEmpty() { return mHead.Next == &mHead; }
    void AddHead(DLNode* node)
    {
        DLNode* head = mHead.Next;
        mHead.Next = node;
        head->Prev = node;
        node->Prev = &mHead;
        node->Next = head;
    }
    void AddTail(DLNode* node)
    {
        DLNode* tail = mHead.Prev;
        tail->Next = node;
        mHead.Prev = node;
        node->Prev = tail;
        node->Next = &mHead;
    }

    /* 0x0 */ DLNode mHead;
};

// The PSP's TDLList is a template over the element type; the PS2 copies only show its constructor, which clears
// the list again after DLList's.
struct TDLList : public DLList {
    TDLList() { Clear(); }
};
}

namespace RCMP {
// A decoded frame as the PS2 codec keeps it (the PSP build calls it PspSonyFrame; the PS2 name isn't known). The
// PSP's derives from FRAME and TDLNode<PspSonyFrame> and also holds the codec and the size. Size 0x14. Its
// destructor is DestroyFrame.
class Ps2SonyFrame {
public:
    Ps2SonyFrame(unsigned int width, unsigned int height); // the PSP's also takes the codec
    // Allocates through the movie library's memory hooks (inline in the PSP build too).
    static void* operator new(unsigned int size)
    {
        return rcmp_sys.Alloc(D_004953E8, size, 0, 0, rcmp_sys.m_DefaultMemDir);
    }
    static Ps2SonyFrame* FromNode(RCON::DLNode* node)
    {
        return node ? reinterpret_cast<Ps2SonyFrame*>(reinterpret_cast<char*>(node) - 8) : 0;
    }

    /* 0x00 */ int m_FrameType; // as FRAME
    /* 0x04 */ SHAPE* m_Shp;
    /* 0x08 */ RCON::DLNode mNode;
    /* 0x10 */ int mReferenceCount;
};
}

// The frame's destructor (Ps2SonyFrame's; unnamed): destroys the image, poisons the node and frees the frame when
// bit 0 of the flags is set.
void DestroyFrame(void* frame, int flags);

// The PS2 movie codec (RCMP::CODEC's PS2 implementation, the PSP build's PspSonyCodec; retail vtable 0x456850).
// Size 0x80.
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    // Allocation through the movie library's memory hooks (the out-of-line copies follow CreateFrame in retail).
    static void* operator new[](unsigned int size, void* place) { return place; }
    static void* operator new(unsigned int size, void* place) { return place; }
    static void operator delete[](void* ptr) { RCMP::rcmp_sys.Free(ptr); }
    static void operator delete(void* ptr) { RCMP::rcmp_sys.Free(ptr); }
    static void* operator new[](unsigned int size, const char* name, int align, int offset, int flags)
    {
        return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
    }
    static void* operator new(unsigned int size, const char* name, int align, int offset, int flags)
    {
        return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
    }
    static void* operator new[](unsigned int size)
    {
        return RCMP::rcmp_sys.Alloc(D_004953E8, size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
    }
    static void* operator new(unsigned int size)
    {
        return RCMP::rcmp_sys.Alloc(D_004953E8, size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
    }

    PS2_SONY_CODEC_INTERNAL();
    virtual ~PS2_SONY_CODEC_INTERNAL();
    virtual int Init(RCMP::DECODER* decoder, RCMP::CHUNK* chunk);
    virtual RCMP::FRAME* GetFrame(unsigned int goalFrame);
    virtual unsigned int GetCurrentFrameNumber();
    virtual float GetFrameRate();
    virtual void ReleaseFrame(RCMP::FRAME* frame);
    RCMP::FRAME* DecodeFrame(); // decodes the next picture (PSP DecodeFrame)

    // Allocates a frame and puts it on the front of the free list (PSP PspSonyCodec::CreateFrame).
    void CreateFrame(unsigned int width, unsigned int height)
    {
        RCMP::Ps2SonyFrame* frame = new RCMP::Ps2SonyFrame(width, height);
        mFreeFrames.AddHead(frame ? &frame->mNode : 0);
    }

    /* 0x04 */ int Unknown04;            // set to 1 by Init
    /* 0x08 */ int mWidth;
    /* 0x0C */ int mHeight;
    /* 0x10 */ unsigned int mCurrentFrameNumber;
    /* 0x14 */ int mChunksFed;
    /* 0x18 */ RCON::TDLList mUsedFrames;
    /* 0x20 */ RCON::TDLList mFreeFrames;
    /* 0x28 */ RCMP::DECODER* mDecoder;
    /* 0x2C */ void* mMpegBuffer;          // the MPEG decoder's work area ("RCMP::mpegbuff")
    /* 0x30 */ char mMpeg[0x48];           // the sceMpeg decoder
    /* 0x78 */ char* mChunkBuffer;         // "RCMP::chunkbuff"
    /* 0x7C */ char* mChunkBufferUncached; // the same buffer through the uncached accelerated segment
};

// Takes the first frame off the free list onto the used list with one reference (unnamed), or 0 if none is free.
RCMP::Ps2SonyFrame* AllocFrame(PS2_SONY_CODEC_INTERNAL* self);

#endif
