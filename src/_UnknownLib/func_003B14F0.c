#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B14F0", func_003B14F0);
#ifdef SKIP_ASM
// The bit reader layer state, as far as the sequence header touches it (the layer_data of the MPEG-2 reference decoder).
struct tUnknownLayerData {
    /* 0x000 */ int Unknown000[4];
    /* 0x010 */ int IntraMatrix[64];
    /* 0x110 */ int NonIntraMatrix[64];
    /* 0x210 */ int ChromaIntraMatrix[64];
    /* 0x310 */ int ChromaNonIntraMatrix[64];
    /* 0x410 */ int LoadIntraMatrix;
    /* 0x414 */ int LoadNonIntraMatrix;
};

extern struct tUnknownLayerData* D_0050A088;
extern int D_005094F4; // horizontal size
extern int D_005094F8; // vertical size
extern int D_0050950C; // aspect ratio code
extern int D_00509510; // frame rate code
extern int D_00509514; // bit rate value
extern int D_00509518; // vbv buffer size
extern int D_0050951C; // constrained parameters flag
extern unsigned char D_0044C218[]; // the zigzag scan order
extern unsigned char D_0044C298[]; // the default intra matrix
extern char D_00495450[];          // "sequence_header"

int func_003B1300(int bits);     // reads that many bits
void func_003B2360(char* where); // checks a marker bit
void func_003B1988(void);        // extension and user data

// Parses an MPEG sequence header (sequence_header in the reference decoder): the picture size, aspect ratio, frame
// rate, bit rate, buffer size and the quantiser matrices (read in zigzag order, or the defaults), then the extension
// and user data that follow.
void func_003B14F0(void)
{
    int i;
    int pos = D_0050A088->Unknown000[0]; /* the reference decoder reads the bit position for a trace; unused */
    D_005094F4 = func_003B1300(12);
    D_005094F8 = func_003B1300(12);
    D_0050950C = func_003B1300(4);
    D_00509510 = func_003B1300(4);
    D_00509514 = func_003B1300(18);
    func_003B2360(D_00495450);
    D_00509518 = func_003B1300(10);
    D_0050951C = func_003B1300(1);
    if ((D_0050A088->LoadIntraMatrix = func_003B1300(1)) != 0) {
        for (i = 0; i < 64; i++) {
            D_0050A088->IntraMatrix[D_0044C218[i]] = func_003B1300(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            D_0050A088->IntraMatrix[i] = D_0044C298[i];
        }
    }
    if ((D_0050A088->LoadNonIntraMatrix = func_003B1300(1)) != 0) {
        for (i = 0; i < 64; i++) {
            D_0050A088->NonIntraMatrix[D_0044C218[i]] = func_003B1300(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            D_0050A088->NonIntraMatrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        D_0050A088->ChromaIntraMatrix[i] = D_0050A088->IntraMatrix[i];
        D_0050A088->ChromaNonIntraMatrix[i] = D_0050A088->NonIntraMatrix[i];
    }
    func_003B1988();
}
#endif
