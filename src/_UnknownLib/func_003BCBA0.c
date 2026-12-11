#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BCBA0", DTSENC_writeheader);
#ifdef SKIP_ASM
// The encoder state.
typedef struct {
    unsigned char Unknown00;   // the mode
    unsigned char Unknown01;   // the number of channels
    char Unknown02[4];
    unsigned short Unknown06;  // the output bit position
    unsigned char* Unknown08;  // the output frame
} tUnknown0050AC68;

extern tUnknown0050AC68* snddtsbitpos;

void DTSENC_putbits(int value, int bits); // writes bits to the frame

// Writes the fixed header and side information of a frame (DTSENC_writeFrameHeader in the DevvyDont decomp; name kept
// func_).
void DTSENC_writeheader(void)
{
    int i;
    int j;

    snddtsbitpos->Unknown06 = 0;
    DTSENC_putbits(0xF8724E1F, 0x20);
    DTSENC_putbits(0xB3EE8, 0x20);
    DTSENC_putbits(0x7FFE8001, 0x20);
    DTSENC_putbits(0x0FC3C7DC, 0x1C);
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_putbits(8, 6);
    } else {
        DTSENC_putbits(9, 6);
    }
    DTSENC_putbits(0x6E000, 19);
    DTSENC_putbits((snddtsbitpos->Unknown01 - 1) | 0x021C0000, 26);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(22, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(23, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(7, 3);
    }
    DTSENC_putbits(8, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 0x18);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        j = 0;
        switch (snddtsbitpos->Unknown00) {
        case 1:
            for (; j < 14; j++) DTSENC_putbits(13, 5);
            for (; j < 24; j++) DTSENC_putbits(11, 5);
            break;
        case 2:
        default:
            for (; j < 5; j++) DTSENC_putbits(13, 5);
            for (; j < 14; j++) DTSENC_putbits(11, 5);
            for (; j < 24; j++) DTSENC_putbits(8, 5);
            break;
        }
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        DTSENC_putbits(0, 0x18);
        DTSENC_putbits(0, 0x18);
    }
    if (snddtsbitpos->Unknown00 == 1) {
        snddtsbitpos->Unknown08[0xE8] = 0;
        snddtsbitpos->Unknown08[0x7CB] = 0xFF;
        snddtsbitpos->Unknown08[0x7CA] = 0xFF;
    } else {
        snddtsbitpos->Unknown08[0x7D5] |= 7;
        snddtsbitpos->Unknown08[0x7D4] = 0xFF;
        snddtsbitpos->Unknown08[0x7D7] = 0xF8;
    }
}
#endif
