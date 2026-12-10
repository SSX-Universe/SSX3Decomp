#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CDE68", func_003CDE68);
#ifdef SKIP_ASM
// The MicroTalk block decoder; only what this function uses is declared.
typedef struct {
    unsigned char* Unknown000;     // the bit reader: the next byte
    unsigned int Unknown004;       // its bit buffer
    int Unknown008;                // its bit count
    char Unknown00C[0x678];
    float Unknown684[0x1B0];       // the decoded frame of 432 samples
    int Unknown_D44;               // the samples of the frame not yet handed out
    unsigned char* Unknown_D48;    // the source cursor
    char* Unknown_D4C;             // the write cursor
    short Unknown_D50;             // the count of the raw PCM samples
    short Unknown_D52;             // their offset in the frame
    int Unknown_D54;               // the samples left in the whole fed block
    char Unknown_D58[8];
    int Unknown_D60;               // whether raw PCM samples follow
    int Unknown_D64;               // the codec version
} tUnknownMtDecoder;

void* memcpy(void* dst, const void* src, int n);
void func_003CD878(tUnknownMtDecoder* decoder); // decodes the next frame

// Decodes up to max samples of a fed MicroTalk stream into a float buffer (CMTBLKDecf_Decode in the DevvyDont
// decomp; name kept func_): copies out of the decoded frame and decodes the next one whenever it runs out. With codec
// version 1 each frame may be followed by a patch of raw big-endian 16-bit samples that overwrites it from an offset.
// Returns the samples written, 0 at the end of the fed data.
int func_003CDE68(tUnknownMtDecoder* decoder, char** dstBuf, int max)
{
    int chunk = decoder->Unknown_D44;
    int n, rem;
    if (decoder->Unknown_D54 == 0) {
        return 0;
    }
    n = decoder->Unknown_D54;
    if (max < n)
        n = max;
    decoder->Unknown_D4C = *dstBuf;
    rem = n;
    while (rem > 0) {
        int bytes;
        if (rem < chunk)
            chunk = rem;
        bytes = chunk * 4;
        rem -= chunk;
        memcpy(decoder->Unknown_D4C, (char*)((0x1B0 - decoder->Unknown_D44) * 4 + (int)decoder) + 0x684, bytes);
        decoder->Unknown_D4C += bytes;
        decoder->Unknown_D44 -= chunk;
        if (rem > 0) {
            func_003CD878(decoder);
            decoder->Unknown_D44 = 432;
            chunk = 432;
            if (decoder->Unknown_D64 == 1) {
                unsigned char* src = decoder->Unknown000;
                unsigned char* pcmSrc;
                pcmSrc = decoder->Unknown_D48 = src - 1;
                if (decoder->Unknown_D60 != 0) {
                    unsigned char* pi = (unsigned char*)&decoder->Unknown_D52;
                    unsigned char* pn = (unsigned char*)&decoder->Unknown_D50;
                    float* pcmDst;
                    short j;
                    char swapped[2];
                    pi[0] = pcmSrc[1];
                    pi[1] = pcmSrc[0];
                    pn[0] = src[2];
                    pn[1] = src[1];
                    pcmSrc += 4;
                    decoder->Unknown_D48 = decoder->Unknown_D48 + decoder->Unknown_D50 * 2 + 4;
                    pcmDst = &decoder->Unknown684[decoder->Unknown_D52];
                    decoder->Unknown000 = decoder->Unknown_D48 + 1;
                    for (j = 0; j < decoder->Unknown_D50; j++) {
                        swapped[0] = pcmSrc[1];
                        swapped[1] = pcmSrc[0];
                        pcmSrc += 2;
                        *pcmDst++ = (float)*(short*)swapped;
                    }
                    decoder->Unknown_D60 = 0;
                }
                if (*decoder->Unknown_D48 == 238)
                    decoder->Unknown_D60 = 1;
                decoder->Unknown008 = 8;
                decoder->Unknown004 = *decoder->Unknown000;
                decoder->Unknown000++;
            }
        }
    }
    decoder->Unknown_D54 -= n;
    return n;
}
#endif
