#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD5B8", func_003BD5B8);
#ifdef SKIP_ASM
// The encoder's per-channel block.
typedef struct {
    int* Unknown00;              // the input
    unsigned char Unknown04[24]; // a scale factor index per band
} tUnknownChannel;

// The encoder state.
typedef struct {
    unsigned char Unknown00;
    unsigned char Unknown01;     // the number of channels
    char Unknown02[6];
    unsigned char* Unknown08;    // the output frame
    float Unknown0C[24];         // band weights
    int Unknown6C[6];
    tUnknownChannel* Unknown84[5];
} tUnknown0050AC68;

// The work area.
typedef struct {
    char Unknown000[0xA00];
    unsigned short UnknownA00[16]; // the codes of one band
    float* UnknownA20;             // the band peaks
} tUnknown0050AC6C;

extern tUnknown0050AC68* D_0050AC68[];
extern tUnknown0050AC6C* D_0050AC6C[];
extern int D_0044C760[];
extern signed char D_0044DD38[];

void func_003C03E0(tUnknown0050AC6C* work, float* peaks);   // finds each band's peak
void func_003C0564(void* band, void* codes, float scale);   // 10-bit codes
void func_003C05E0(void* band, void* codes, float scale);   // 8-bit codes

// Quantizes and packs one channel's subband samples into the frame: bands 0-13 as 10-bit codes, the rest as 8-bit
// (DTSENC_quantizeChannel40 in the DevvyDont decomp; name kept func_).
void func_003BD5B8(int ch)
{
    tUnknownChannel* blk;
    unsigned char *sf;
    unsigned char *out;
    unsigned short *quantized;
    unsigned char *codeBytes;
    float x;
    int i;
    int n;
    int idx;

    blk = D_0050AC68[0]->Unknown84[ch];
    func_003C03E0(D_0050AC6C[0], D_0050AC6C[0]->UnknownA20);
    sf = blk->Unknown04;
    for (i = 0; i < 24; i++) {
        x = D_0050AC6C[0]->UnknownA20[i] * D_0050AC68[0]->Unknown0C[i];
        if (x < 4.0f) {
            idx = D_0044DD38[(int)x];
        } else {
            n = (int)((float)*(int *)&x * 6.5246462099821656e-07f) - 696;
            idx = n + 1;
            if (x < (float)D_0044C760[n]) {
                idx = n;
            }
        }
        blk->Unknown04[i] = idx;
    }
    out = D_0050AC68[0]->Unknown08 + (ch * 220 + 234);
    quantized = D_0050AC6C[0]->UnknownA00;
    for (i = 0; i < 14; i++) {
        func_003C0564((char*)D_0050AC6C[0] + i * 0x40, quantized, 1.0f / (float)D_0044C760[sf[i]]);
        out[1] = quantized[0] >> 2;
        out[0] = (quantized[0] << 6) | (quantized[1] >> 4);
        out[3] = (quantized[1] << 4) | (quantized[2] >> 6);
        out[2] = (quantized[2] << 2) | (quantized[3] >> 8);
        out[5] = quantized[3];
        out[4] = quantized[4] >> 2;
        out[7] = (quantized[4] << 6) | (quantized[5] >> 4);
        out[6] = (quantized[5] << 4) | (quantized[6] >> 6);
        out[9] = (quantized[6] << 2) | (quantized[7] >> 8);
        out[8] = quantized[7];
        out[0x371] = quantized[8] >> 2;
        out[0x370] = (quantized[8] << 6) | (quantized[9] >> 4);
        out[0x373] = (quantized[9] << 4) | (quantized[10] >> 6);
        out[0x372] = (quantized[10] << 2) | (quantized[11] >> 8);
        out[0x375] = quantized[11];
        out[0x374] = quantized[12] >> 2;
        out[0x377] = (quantized[12] << 6) | (quantized[13] >> 4);
        out[0x376] = (quantized[13] << 4) | (quantized[14] >> 6);
        out[0x379] = (quantized[14] << 2) | (quantized[15] >> 8);
        out[0x378] = quantized[15];
        out += 10;
    }
    for (; i < 24; i++) {
        func_003C05E0((char*)D_0050AC6C[0] + i * 0x40, quantized, 1.0f / (float)D_0044C760[sf[i]]);
        codeBytes = (unsigned char *)quantized;
        out[1] = codeBytes[0];
        out[0] = codeBytes[1];
        out[3] = codeBytes[2];
        out[2] = codeBytes[3];
        out[5] = codeBytes[4];
        out[4] = codeBytes[5];
        out[7] = codeBytes[6];
        out[6] = codeBytes[7];
        out[0x371] = codeBytes[8];
        out[0x370] = codeBytes[9];
        out[0x373] = codeBytes[10];
        out[0x372] = codeBytes[11];
        out[0x375] = codeBytes[12];
        out[0x374] = codeBytes[13];
        out[0x377] = codeBytes[14];
        out[0x376] = codeBytes[15];
        out += 8;
    }
}
#endif
