#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD078", func_003BD078);
#ifdef SKIP_ASM
extern char* D_0050AC68;        // the encoder state
extern signed char D_0044DD00[]; // the LFE decimation filter coefficients
extern int D_0044C760[];         // the scale-factor table
extern signed char D_0044DD38[]; // the scale index for peaks below 4

void func_003C06B0(int input, float* out, char* filterState, signed char* coefficients); // filters and decimates to 8 samples

// Encodes a frame of the LFE channel (DTSENC_encodeLfe in the DevvyDont decomp; name kept func_): 8 decimated samples
// as 8-bit codes plus their scale-factor index. The peak magnitude picks the scale index, through the small table below
// 4, otherwise from a log2 estimate taken from the float bits corrected against the scale-factor table.
void func_003BD078(int lfeInput, signed char* out, signed char* out8)
{
    float buf[8];
    float max;
    float min;
    float scale;
    int i;
    int n;
    int idx;

    max = 0.0f;
    min = 0.0f;
    func_003C06B0(lfeInput, buf, D_0050AC68 + 0x6C, D_0044DD00);
    for (i = 0; i < 8; i++) {
        if (max < buf[i]) {
            max = buf[i];
        } else if (buf[i] < min) {
            min = buf[i];
        }
    }
    min = -min;
    if (max < min) {
        max = min;
    }
    if (max < 4.0f) {
        idx = D_0044DD38[(int)max];
    } else {
        n = (int)((float)*(int*)&max * 6.524646209982166e-07f) - 696;
        idx = n + 1;
        if (max < (float)D_0044C760[n]) {
            idx = n;
        }
    }
    *out = idx;
    scale = 1.0f / (float)D_0044C760[idx] * 28.571428298950195f;
    for (i = 0; i < 8; i++) {
        out8[i] = (int)(buf[i] * scale);
    }
}
#endif
