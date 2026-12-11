#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD078", DTSENC_encodelfe);
#ifdef SKIP_ASM
extern char* snddtsbitpos;        // the encoder state
extern signed char snddtslfefilter[]; // the LFE decimation filter coefficients
extern int snddtsscalefactors[];         // the scale-factor table
extern signed char snddtslfescale[]; // the scale index for peaks below 4

void DTSENC_decimatelfe(int input, float* out, char* filterState, signed char* coefficients); // filters and decimates to 8 samples

// Encodes a frame of the LFE channel (DTSENC_encodeLfe in the DevvyDont decomp; name kept func_): 8 decimated samples
// as 8-bit codes plus their scale-factor index. The peak magnitude picks the scale index, through the small table below
// 4, otherwise from a log2 estimate taken from the float bits corrected against the scale-factor table.
void DTSENC_encodelfe(int lfeInput, signed char* out, signed char* out8)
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
    DTSENC_decimatelfe(lfeInput, buf, snddtsbitpos + 0x6C, snddtslfefilter);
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
        idx = snddtslfescale[(int)max];
    } else {
        n = (int)((float)*(int*)&max * 6.524646209982166e-07f) - 696;
        idx = n + 1;
        if (max < (float)snddtsscalefactors[n]) {
            idx = n;
        }
    }
    *out = idx;
    scale = 1.0f / (float)snddtsscalefactors[idx] * 28.571428298950195f;
    for (i = 0; i < 8; i++) {
        out8[i] = (int)(buf[i] * scale);
    }
}
#endif
