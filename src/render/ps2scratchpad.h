#ifndef RENDER_PS2SCRATCHPAD_H
#define RENDER_PS2SCRATCHPAD_H

// A ring of scratchpad output buffers, each copied back to main memory by fromSPR DMA. No source name is known.
struct tUnknownScratchpadRing {
    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ int BufferCount;
    /* 0x08 */ int Unknown08; // next slot handed out by func_0038F460 (its stub is still in _Unknown)
    /* 0x0C */ int CurBuffer; // the oldest slot still to be copied out
    /* 0x10 */ int DefaultSize; // quadwords
    /* 0x14 */ char* ScratchpadBuffers[3];
    /* 0x20 */ char* DestAddrs[3]; // main memory
    /* 0x2C */ int Sizes[3];       // quadwords

    // Copies out the current buffer using the size recorded for it.
    char* func_0038F560(int flags);
    // Copies size bytes of the current buffer out and moves on; returns the end of the destination.
    char* func_0038F598(int size, int flags);
    // Copies out the current buffer up to end (a pointer into it), rounded up to a quadword.
    char* func_0038F668(char* end, int flags);
    void func_0038F6A8();
};

// Starts a fromSPR DMA of qwc quadwords; flags bit 2 waits before, bit 1 waits after.
void func_00371DD8(void* sadr, void* madr, int qwc, int flags);
// Waits for the fromSPR DMA channel.
void func_0038F768();

#endif
