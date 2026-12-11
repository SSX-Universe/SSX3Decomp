#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BDE08", DTSENC_quantize51);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names; layouts from the code).
typedef struct {
    int* Unknown0;
    unsigned char Unknown4[24]; // a scale factor index per band
} tUnknownChannelBlock;

typedef struct {
    unsigned char Unknown00;
    unsigned char Unknown01;
    char Unknown02[6];
    unsigned char* Unknown08; // the output frame
    float Unknown0C[24];      // a weight per band
    int Unknown6C[6];
    tUnknownChannelBlock* Unknown84[5]; // per channel
} tUnknown0050AC68;

typedef struct {
    char Unknown000[0xA00];    // 24 bands of 16 samples
    unsigned short UnknownA00[16]; // the quantized samples of one band
    float* UnknownA20;         // the peak of each band
} tUnknown0050AC6C;

extern tUnknown0050AC68* snddtsbitpos[];
extern tUnknown0050AC6C* snddtsstate[];
extern int snddtsscalefactors[];         // the scale factor table
extern signed char snddtslfescale[]; // the scale factor index for peaks under 4

void DTSENC_bandpeaks(tUnknown0050AC6C* work, float* peaks);
void DTSENC_quantize10bit(void* samples, unsigned short* out, float scale); // 10-bit codes
void DTSENC_quantize8bit(void* samples, unsigned short* out, float scale); // 8-bit codes
void DTSENC_quantize5bit(void* samples, unsigned short* out, float scale); // 5-bit codes

// Quantizes one channel's 24 bands and packs them into the output frame at ch * 172 + 284: a scale factor per band
// from its peak and weight, then 10-bit codes for bands 0-4, 8-bit codes for bands 5-13 and 5-bit codes for bands
// 14-23 (two bands per pass). The second 8 samples of each band go 0x35C bytes further on.
void DTSENC_quantize51(int ch)
{
    tUnknownChannelBlock* block;
    unsigned char* scale;
    unsigned char* out;
    unsigned short* quantized;
    unsigned char* bytes;
    float x;
    int i;
    int n;
    int index;

    block = snddtsbitpos[0]->Unknown84[ch];
    DTSENC_bandpeaks(snddtsstate[0], snddtsstate[0]->UnknownA20);
    scale = block->Unknown4;
    for (i = 0; i < 24; i++) {
        x = snddtsstate[0]->UnknownA20[i] * snddtsbitpos[0]->Unknown0C[i];
        if (x < 4.0f) {
            index = snddtslfescale[(int)x];
        } else {
            // log2 from the float's bits, then a check against the table entry
            n = (int)((float)*(int*)&x * 6.5246462099821656e-07f) - 696;
            index = n + 1;
            if (x < (float)snddtsscalefactors[n]) {
                index = n;
            }
        }
        block->Unknown4[i] = index;
    }
    out = snddtsbitpos[0]->Unknown08 + (ch * 172 + 284);
    quantized = snddtsstate[0]->UnknownA00;
    bytes = (unsigned char*)quantized;
    for (i = 0; i < 5; i++) {
        DTSENC_quantize10bit((char*)snddtsstate[0] + i * 0x40, quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (quantized[0] >> 7);
        out[0] = (quantized[0] << 1) | (quantized[1] >> 9);
        out[3] = quantized[1] >> 1;
        out[2] = (quantized[1] << 7) | (quantized[2] >> 3);
        out[5] = (quantized[2] << 5) | (quantized[3] >> 5);
        out[4] = (quantized[3] << 3) | (quantized[4] >> 7);
        out[7] = (quantized[4] << 1) | (quantized[5] >> 9);
        out[6] = quantized[5] >> 1;
        out[9] = (quantized[5] << 7) | (quantized[6] >> 3);
        out[8] = (quantized[6] << 5) | (quantized[7] >> 5);
        out[0xB] = (out[0xB] & 7) | (quantized[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (quantized[8] >> 7);
        out[0x35C] = (quantized[8] << 1) | (quantized[9] >> 9);
        out[0x35F] = quantized[9] >> 1;
        out[0x35E] = (quantized[9] << 7) | (quantized[10] >> 3);
        out[0x361] = (quantized[10] << 5) | (quantized[11] >> 5);
        out[0x360] = (quantized[11] << 3) | (quantized[12] >> 7);
        out[0x363] = (quantized[12] << 1) | (quantized[13] >> 9);
        out[0x362] = quantized[13] >> 1;
        out[0x365] = (quantized[13] << 7) | (quantized[14] >> 3);
        out[0x364] = (quantized[14] << 5) | (quantized[15] >> 5);
        out[0x367] = (out[0x367] & 7) | (quantized[15] << 3);
        out += 10;
    }
    for (; i < 14; i++) {
        DTSENC_quantize8bit((char*)snddtsstate[0] + i * 0x40, quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 5);
        out[0] = (bytes[0] << 3) | (bytes[1] >> 5);
        out[3] = (bytes[1] << 3) | (bytes[2] >> 5);
        out[2] = (bytes[2] << 3) | (bytes[3] >> 5);
        out[5] = (bytes[3] << 3) | (bytes[4] >> 5);
        out[4] = (bytes[4] << 3) | (bytes[5] >> 5);
        out[7] = (bytes[5] << 3) | (bytes[6] >> 5);
        out[6] = (bytes[6] << 3) | (bytes[7] >> 5);
        out[9] = (out[9] & 7) | (bytes[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 5);
        out[0x35C] = (bytes[8] << 3) | (bytes[9] >> 5);
        out[0x35F] = (bytes[9] << 3) | (bytes[10] >> 5);
        out[0x35E] = (bytes[10] << 3) | (bytes[11] >> 5);
        out[0x361] = (bytes[11] << 3) | (bytes[12] >> 5);
        out[0x360] = (bytes[12] << 3) | (bytes[13] >> 5);
        out[0x363] = (bytes[13] << 3) | (bytes[14] >> 5);
        out[0x362] = (bytes[14] << 3) | (bytes[15] >> 5);
        out[0x365] = (out[0x365] & 7) | (bytes[15] << 3);
        out += 8;
    }
    for (; i < 24; i += 2) {
        DTSENC_quantize5bit((char*)snddtsstate[0] + i * 0x40, quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 2);
        out[0] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[3] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[2] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[5] = bytes[6] | (bytes[5] << 5);
        out[4] = (out[4] & 7) | (bytes[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 2);
        out[0x35C] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x35F] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x35E] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x361] = bytes[14] | (bytes[13] << 5);
        out[0x360] = (out[0x360] & 7) | (bytes[15] << 3);
        DTSENC_quantize5bit((char*)snddtsstate[0] + (i + 1) * 0x40, quantized, 1.0f / (float)snddtsscalefactors[scale[i + 1]]);
        out[4] = (out[4] & 0xF8) | (bytes[0] >> 2);
        out[7] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[6] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[9] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[8] = bytes[6] | (bytes[5] << 5);
        out[0xB] = (out[0xB] & 7) | (bytes[7] << 3);
        out[0x360] = (out[0x360] & 0xF8) | (bytes[8] >> 2);
        out[0x363] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x362] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x365] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x364] = bytes[14] | (bytes[13] << 5);
        out[0x367] = (out[0x367] & 7) | (bytes[15] << 3);
        out += 10;
    }
}
#endif
