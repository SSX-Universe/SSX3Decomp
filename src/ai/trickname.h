#ifndef AI_TRICKNAME_H
#define AI_TRICKNAME_H

// The bit-packed name of a trick. 8 bytes on the PS2 (0xC in the PSP build); the bit fields aren't placed yet.
struct tTrickNameDef { // size 0x8
    /* 0x0 */ unsigned int Unknown0;
    /* 0x4 */ unsigned int Unknown4;
};

#endif /* AI_TRICKNAME_H */
