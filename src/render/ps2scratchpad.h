#ifndef RENDER_PS2SCRATCHPAD_H
#define RENDER_PS2SCRATCHPAD_H

// A ring of scratchpad output buffers, each copied back to main memory by fromSPR DMA. No source name is known.
struct tUnknownScratchpadRing {
    tUnknownScratchpadRing() : Unknown00(0) { func_0038F300(3); } // the render statics build one (D_00504F80)
    /* 0x00 */ int Unknown00; // a mode func_0038F300 switches (cPS2DeferManager::func_00363490 sets 5, then restores it)
    /* 0x04 */ int BufferCount;
    /* 0x08 */ int Unknown08; // next slot handed out by func_0038F460
    /* 0x0C */ int CurBuffer; // the oldest slot still to be copied out
    /* 0x10 */ int DefaultSize; // quadwords
    /* 0x14 */ char* ScratchpadBuffers[3];
    /* 0x20 */ char* DestAddrs[3]; // main memory
    /* 0x2C */ int Sizes[3];       // quadwords

    // Hands out the next buffer of the ring for output that will go to dest; size in bytes (negative for the
    // default size), flags bit 2 waits for the previous copy first (unnamed; its stub is in _Unknown).
    char* func_0038F460(char* dest, int size, int flags);
    // func_0038F460 for source, then a toSPR copy of source into the buffer.
    char* func_0038F4F8(char* source, int size, int flags);
    // Copies out the current buffer using the size recorded for it.
    char* func_0038F560(int flags);
    // Copies size bytes of the current buffer out and moves on; returns the end of the destination.
    char* func_0038F598(int size, int flags);
    // Copies out the current buffer up to end (a pointer into it), rounded up to a quadword.
    char* func_0038F668(char* end, int flags);
    void func_0038F6A8();
    // The main-memory address that end (a pointer into the current buffer) copies out to, rounded up to a
    // quadword (unnamed; see docs/unnamed_symbols.md).
    char* func_0038F6D0(char* end);
    void func_0038F300(int mode); // unnamed: switches Unknown00 to mode
};

// The ring texture uploads are built in (unnamed gp data at 0x004A4474).
extern tUnknownScratchpadRing* D_004A4474;

// Waits for the toSPR DMA channel (unnamed).
void func_0038F7B0();

// Starts a fromSPR DMA of qwc quadwords; flags bit 2 waits before, bit 1 waits after.
void func_00371DD8(void* sadr, void* madr, int qwc, int flags);
// The toSPR counterpart (unnamed).
void func_00371D10(void* madr, void* sadr, int qwc, int flags);
// The scratchpad address func_0038F708 and func_0038F738 copy through (unnamed gp data).
extern void* D_004A5B84;
// Waits for the fromSPR DMA channel.
void func_0038F768();

#endif
