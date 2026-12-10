#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD2B0", func_003CD2B0);
#ifdef SKIP_ASM
// A variable-length code: the next table, the bits it used and its value.
typedef struct {
    int Unknown0;
    int Unknown4;
    float Unknown8;
} tUnknownCode;

// The bit reader (func_003CD1F8, func_003CD260).
typedef struct {
    unsigned char* Unknown0;
    unsigned int Unknown4;
    int Unknown8;
} tUnknownBitReader;

extern unsigned char D_0044E9E8[][256];  // the code for the next 8 bits, by table
extern tUnknownCode _3Snd$decode_table[]; // Snd::decode_table (PSP name)

unsigned int func_003CD1F8(tUnknownBitReader* reader, int count); // reads count bits
void func_003CD260(tUnknownBitReader* reader, int count);         // drops count bits

// Decodes the excitation of one MicroTalk subframe, 108 samples (readsamples in the DevvyDont decomp; name kept
// func_). Voiced frames use the variable-length code: symbols 4 and up are values, 2-3 a run of 7 to 70 zeros, 0-1 an
// escape (7 plus a unary count, then a sign bit). Unvoiced frames use 2-bit codes: -2, +2, or 0 in a single bit.
void func_003CD2B0(tUnknownBitReader* reader, int voiced, float* out, int stride)
{
    int state, pos, sym, n, i;

    if (voiced != 0) {
        state = 0;
        pos = 0;
        do {
            sym = D_0044E9E8[state][reader->Unknown4 & 0xFF];
            state = (_3Snd$decode_table + sym)->Unknown0;
            func_003CD260(reader, _3Snd$decode_table[sym].Unknown4);
            if (sym >= 4) {
                out[pos] = _3Snd$decode_table[sym].Unknown8;
                pos += stride;
            } else if (sym >= 2) {
                n = func_003CD1F8(reader, 6) + 7;
                if (stride * n + pos > 108) {
                    n = (108 - pos) / stride;
                }
                for (i = 0; i < n; i++) {
                    out[pos] = 0.0f;
                    pos += stride;
                }
            } else {
                i = 7;
                while (func_003CD1F8(reader, 1) == 1) {
                    i++;
                }
                if (func_003CD1F8(reader, 1) == 1) {
                    out[pos] = (float)i;
                } else {
                    out[pos] = (float)-i;
                }
                pos += stride;
            }
        } while (pos < 108);
    } else {
        for (i = 0; i < 108; i += stride) {
            pos = reader->Unknown4 & 3;
            if (pos == 1) {
                out[i] = -2.0f;
                func_003CD260(reader, 2);
            } else if (pos == 3) {
                out[i] = 2.0f;
                func_003CD260(reader, 2);
            } else {
                out[i] = 0.0f;
                func_003CD260(reader, 1);
            }
        }
    }
}
#endif
