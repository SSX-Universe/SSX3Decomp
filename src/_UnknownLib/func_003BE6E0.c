#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BE6E0", DTSENC_packscales51);
#ifdef SKIP_ASM
// The encoder's per-channel block.
typedef struct {
    int* Unknown00;              // the input
    unsigned char Unknown04[24]; // a 7-bit scale factor index per band
} tUnknownChannel;

// The encoder state.
typedef struct {
    unsigned char Unknown00;
    unsigned char Unknown01;     // the number of channels
    char Unknown02[6];
    unsigned char* Unknown08;    // the output frame
    char Unknown0C[0x84 - 0x0C];
    tUnknownChannel* Unknown84[5];
} tUnknown0050AC68;

extern tUnknown0050AC68* snddtsbitpos;

void DTSENC_encodelfe(int input, signed char* index, signed char* values); // encodes the low-frequency channel

// Packs every channel's scale factor indices and then the low-frequency channel into the frame
// (DTSENC_packScaleFactors51 in the DevvyDont decomp; name kept func_).
void DTSENC_packscales51(int* inputs)
{
    signed char values[8];
    signed char index;
    unsigned char *outCursor;
    unsigned char *sf;
    tUnknownChannel* blk;
    int i;

    outCursor = snddtsbitpos->Unknown08 + 0xAA;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        blk = snddtsbitpos->Unknown84[i];
        sf = blk->Unknown04;
        if (i & 1) {
            outCursor[-1] = (outCursor[-1] & 0xF8) | (sf[0] >> 4);
            outCursor[2] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[1] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[4] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[3] = (sf[3] << 7) | sf[4];
            outCursor[6] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[5] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[8] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[7] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[10] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[9] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[12] = (sf[11] << 7) | sf[12];
            outCursor[11] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[14] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[13] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[16] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[15] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[18] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[17] = (sf[19] << 7) | sf[20];
            outCursor[20] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[19] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[21] = (outCursor[21] & 7) | (sf[23] << 3);
        } else {
            outCursor[1] = (outCursor[1] & 0xF8) | (sf[0] >> 4);
            outCursor[0] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[3] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[2] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[5] = (sf[3] << 7) | sf[4];
            outCursor[4] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[7] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[6] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[9] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[8] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[11] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[10] = (sf[11] << 7) | sf[12];
            outCursor[13] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[12] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[15] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[14] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[17] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[16] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[19] = (sf[19] << 7) | sf[20];
            outCursor[18] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[21] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[20] = (outCursor[20] & 7) | (sf[23] << 3);
        }
        outCursor += 21;
    }
    outCursor = snddtsbitpos->Unknown08 + 0x113;
    DTSENC_encodelfe(inputs[5], &index, values);
    outCursor[-1] = (outCursor[-1] & 0xF8) | (values[0] >> 5);
    outCursor[2] = (values[0] << 5) | (values[1] >> 5);
    outCursor[1] = (values[1] << 5) | (values[2] >> 5);
    outCursor[4] = (values[2] << 5) | (values[3] >> 5);
    outCursor[3] = (values[3] << 5) | (values[4] >> 5);
    outCursor[6] = (values[4] << 5) | (values[5] >> 5);
    outCursor[5] = (values[5] << 5) | (values[6] >> 5);
    outCursor[8] = (values[6] << 5) | (values[7] >> 5);
    outCursor[7] = (values[7] << 5) | ((unsigned char)index >> 5);
    outCursor[10] = (outCursor[10] & 7) | (index << 5);
}
#endif
