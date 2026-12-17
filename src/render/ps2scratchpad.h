#ifndef RENDER_PS2SCRATCHPAD_H
#define RENDER_PS2SCRATCHPAD_H

// A ring of scratchpad output buffers, each copied back to main memory by fromSPR DMA. No source name is known.
struct tScratchpadRing {
    tScratchpadRing() : Unknown00(0) { SetMode(3); } // the render statics build one (gScratchpadRing)
    /* 0x00 */ int Unknown00; // a mode SetMode switches (cPS2DeferManager::BuildChain sets 5, then restores it)
    /* 0x04 */ int BufferCount;
    /* 0x08 */ int Unknown08; // next slot handed out by GetBuffer
    // mDMABlock, mBlockSize and mBlockAddr are the July 17 asserts' names ("Size <= mBlockSize",
    // "mBlockAddr[mDMABlock] != NULL" in ps2scratchpad.cpp), at the same offsets there.
    /* 0x0C */ int mDMABlock; // the oldest slot still to be copied out
    /* 0x10 */ int mBlockSize; // quadwords
    /* 0x14 */ char* mBlockAddr[3];
    /* 0x20 */ char* DestAddrs[3]; // main memory
    /* 0x2C */ int Sizes[3];       // quadwords

    // Hands out the next buffer of the ring for output that will go to dest; size in bytes (negative for the
    // default size), flags bit 2 waits for the previous copy first (unnamed; its stub is in _Unknown).
    char* GetBuffer(char* dest, int size, int flags); // descriptive name
    // GetBuffer for source, then a toSPR copy of source into the buffer.
    char* Load(char* source, int size, int flags); // descriptive name
    // Copies out the current buffer using the size recorded for it.
    char* FlushAll(int flags); // descriptive name
    // Copies size bytes of the current buffer out and moves on; returns the end of the destination.
    char* Flush(int size, int flags); // descriptive name
    // Copies out the current buffer up to end (a pointer into it), rounded up to a quadword.
    char* FlushTo(char* end, int flags); // descriptive name
    void Next(); // descriptive name
    // The main-memory address that end (a pointer into the current buffer) copies out to, rounded up to a
    // quadword (unnamed; see docs/unnamed_symbols.md).
    char* GetDestEnd(char* end); // descriptive name
    void SetMode(int mode); // unnamed: switches Unknown00 to mode
};

// The ring texture uploads are built in (unnamed gp data at 0x004A4474).
extern tScratchpadRing* SPRMan;
extern tScratchpadRing gScratchpadRing; // render/vifpacket

// Waits for the toSPR DMA channel (unnamed).
void waitToScratchpad();

// Starts a fromSPR DMA of qwc quadwords; flags bit 2 waits before, bit 1 waits after.
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags);
// The toSPR counterpart (unnamed).
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags);
// The scratchpad address loadScratchpad and storeScratchpad copy through (unnamed gp data).
extern void* gpScratchpadWork;
// Waits for the fromSPR DMA channel.
void waitFromScratchpad();

#endif
