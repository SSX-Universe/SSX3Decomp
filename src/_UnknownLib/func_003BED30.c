#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BED30", DTSENC_init);
#ifdef SKIP_ASM
// The encoder's per-channel block.
typedef struct {
    int Unknown00;               // the filter history
    unsigned char Unknown04[24];
} tUnknownChannel;

// The encoder state (0x98 bytes).
typedef struct {
    unsigned char Unknown00;     // the mode
    unsigned char Unknown01;     // the number of channels
    char Unknown02[2];
    unsigned short Unknown04;    // the filter length
    unsigned short Unknown06;
    unsigned char* Unknown08;    // the output frame
    float Unknown0C[24];         // band weights
    int Unknown6C[6];
    tUnknownChannel* Unknown84[5];
} tUnknown0050AC68;

extern tUnknown0050AC68* snddtsbitpos;
extern float snddtsbandlevels[];
extern float snddtsbandcos[];

// Sets up the encoder state in a buffer for a mode and quality; returns -1 for a bad mode and -2 for a bad quality
// (DTSENC_init in the DevvyDont decomp; name kept func_).
int DTSENC_init(int mode, int rate, char* buf)
{
    int i;
    int j;

    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    snddtsbitpos = (tUnknown0050AC68*)buf;
    buf += 0x98;
    if (rate < 0) {
        return -2;
    }
    if (rate < 34) {
        snddtsbitpos->Unknown04 = 0xE0;
    } else if (rate < 67) {
        snddtsbitpos->Unknown04 = 352;
    } else if (rate < 101) {
        snddtsbitpos->Unknown04 = 0x1E0;
    } else {
        return -2;
    }
    if (mode == 1) {
        snddtsbitpos->Unknown01 = 4;
    } else if (mode == 2) {
        snddtsbitpos->Unknown01 = 5;
    } else {
        return -1;
    }
    snddtsbitpos->Unknown08 = 0;
    snddtsbitpos->Unknown00 = mode;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        tUnknownChannel* blk;
        buf = (char *)((((int)buf - 1) | 0xF) + 1);
        blk = (tUnknownChannel*)buf;
        snddtsbitpos->Unknown84[i] = blk;
        buf = (char *)((((int)buf + 0x1C - 1) | 0xF) + 1);
        blk->Unknown00 = (int)buf;
        buf += snddtsbitpos->Unknown04 * 4;
        for (j = 0; j < snddtsbitpos->Unknown04; j++) {
            ((int *)snddtsbitpos->Unknown84[i]->Unknown00)[j] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        snddtsbitpos->Unknown6C[i] = 0;
    }
    i = 0;
    switch (mode) {
    case 1:
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        break;
    case 2:
    default:
        for (; i < 5; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.0666666701f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.190000057f;
        }
        break;
    }
    return 0;
}
#endif
