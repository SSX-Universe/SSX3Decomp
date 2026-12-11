#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD9C0", DTSENC_packscales40);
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
    tUnknownChannel* Unknown84[6];
} tUnknown0050AC68;

extern tUnknown0050AC68* snddtsbitpos[];

// Packs every channel's scale factor indices into the frame, two channels (42 bytes of swapped 16-bit words) at a time
// (DTSENC_packScaleFactors40 in the DevvyDont decomp; name kept func_).
void DTSENC_packscales40(void)
{
    unsigned char* out;
    unsigned char* s;
    int i;

    out = snddtsbitpos[0]->Unknown08 + 141;
    for (i = 0; i < snddtsbitpos[0]->Unknown01; i += 2) {
        s = snddtsbitpos[0]->Unknown84[i]->Unknown04;
        out[-1] = (s[0] * 2) | (s[1] >> 6);
        out[2] = (s[1] * 4) | (s[2] >> 5);
        out[1] = (s[2] * 8) | (s[3] >> 4);
        out[4] = (s[3] * 16) | (s[4] >> 3);
        out[3] = (s[4] << 5) | (s[5] >> 2);
        out[6] = (s[5] << 6) | (s[6] >> 1);
        out[5] = s[7] | (s[6] << 7);
        out[8] = (s[8] * 2) | (s[9] >> 6);
        out[7] = (s[9] * 4) | (s[10] >> 5);
        out[10] = (s[10] * 8) | (s[11] >> 4);
        out[9] = (s[11] * 16) | (s[12] >> 3);
        out[12] = (s[12] << 5) | (s[13] >> 2);
        out[11] = (s[13] << 6) | (s[14] >> 1);
        out[14] = s[15] | (s[14] << 7);
        out[13] = (s[16] * 2) | (s[17] >> 6);
        out[16] = (s[17] * 4) | (s[18] >> 5);
        out[15] = (s[18] * 8) | (s[19] >> 4);
        out[18] = (s[19] * 16) | (s[20] >> 3);
        out[17] = (s[20] << 5) | (s[21] >> 2);
        out[20] = (s[21] << 6) | (s[22] >> 1);
        out[19] = s[23] | (s[22] << 7);
        s = snddtsbitpos[0]->Unknown84[i + 1]->Unknown04;
        out[22] = (s[0] * 2) | (s[1] >> 6);
        out[21] = (s[1] * 4) | (s[2] >> 5);
        out[24] = (s[2] * 8) | (s[3] >> 4);
        out[23] = (s[3] * 16) | (s[4] >> 3);
        out[26] = (s[4] << 5) | (s[5] >> 2);
        out[25] = (s[5] << 6) | (s[6] >> 1);
        out[28] = s[7] | (s[6] << 7);
        out[27] = (s[8] * 2) | (s[9] >> 6);
        out[30] = (s[9] * 4) | (s[10] >> 5);
        out[29] = (s[10] * 8) | (s[11] >> 4);
        out[32] = (s[11] * 16) | (s[12] >> 3);
        out[31] = (s[12] << 5) | (s[13] >> 2);
        out[34] = (s[13] << 6) | (s[14] >> 1);
        out[33] = s[15] | (s[14] << 7);
        out[36] = (s[16] * 2) | (s[17] >> 6);
        out[35] = (s[17] * 4) | (s[18] >> 5);
        out[38] = (s[18] * 8) | (s[19] >> 4);
        out[37] = (s[19] * 16) | (s[20] >> 3);
        out[40] = (s[20] << 5) | (s[21] >> 2);
        out[39] = (s[21] << 6) | (s[22] >> 1);
        out[42] = s[23] | (s[22] << 7);
        out += 42;
    }
}
#endif
