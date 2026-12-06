#ifndef RENDER_BXPS2DS_H
#define RENDER_BXPS2DS_H

// A list of GS register writes being built (render/bxps2ds.cpp): each entry is a 64-bit value followed by its
// register number. The class and member names aren't known.
struct tUnknownGSPacket {
    void func_003623D8(int x, int w, int y, int h); // unnamed; SCISSOR_1 and SCISSOR_2
    void func_00362448();                           // unnamed; TEXFLUSH
    void func_003625C0(int mode, int context);      // unnamed; CLAMP_1/2 from a wrap mode
    // Unnamed: ZBUF_1/2 (the buffer page, its pixel format, and 1 to mask depth writes).
    void func_00362660(int zbp, int psm, int zmsk, int context);
    // Unnamed: TEST_1/2 with alpha testing on (the alpha test from alphaTest, the reference value) and depth
    // testing on (the depth test from depthTest).
    void func_003626D8(int depthTest, int alphaTest, int aref, int context);

    /* 0x0 */ int Unknown0;            // the number of entries
    /* 0x4 */ unsigned long* Unknown4; // where the next entry goes
};

// Links blocks of DMA data into a chain (class and member names not known).
struct tUnknownDMAChainer {
    // Unnamed: adds a block (its address and the address of its closing tag). The previous block's closing
    // tag, written through the uncached mirror, becomes a "next" tag pointing at this block.
    void func_00362978(unsigned int address, unsigned int tail);

    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned int Unknown0C; // the first block
    /* 0x10 */ unsigned int Unknown10; // the last block's closing tag
};

#endif /* RENDER_BXPS2DS_H */
