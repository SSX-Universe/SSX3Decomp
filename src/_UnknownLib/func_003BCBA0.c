#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BCBA0", func_003BCBA0);
#ifdef SKIP_ASM
// The encoder state.
typedef struct {
    unsigned char Unknown00;   // the mode
    unsigned char Unknown01;   // the number of channels
    char Unknown02[4];
    unsigned short Unknown06;  // the output bit position
    unsigned char* Unknown08;  // the output frame
} tUnknown0050AC68;

extern tUnknown0050AC68* D_0050AC68;

void func_003BCAE8(int value, int bits); // writes bits to the frame

// Writes the fixed header and side information of a frame (DTSENC_writeFrameHeader in the DevvyDont decomp; name kept
// func_).
void func_003BCBA0(void)
{
    int i;
    int j;

    D_0050AC68->Unknown06 = 0;
    func_003BCAE8(0xF8724E1F, 0x20);
    func_003BCAE8(0xB3EE8, 0x20);
    func_003BCAE8(0x7FFE8001, 0x20);
    func_003BCAE8(0x0FC3C7DC, 0x1C);
    if (D_0050AC68->Unknown00 == 1) {
        func_003BCAE8(8, 6);
    } else {
        func_003BCAE8(9, 6);
    }
    func_003BCAE8(0x6E000, 19);
    func_003BCAE8((D_0050AC68->Unknown01 - 1) | 0x021C0000, 26);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(22, 5);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(23, 5);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(0, 3);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(3, 2);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(6, 3);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(6, 3);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(7, 3);
    }
    func_003BCAE8(8, 5);
    for (i = 0; i < D_0050AC68->Unknown01; i++) func_003BCAE8(0, 0x18);
    for (i = 0; i < D_0050AC68->Unknown01; i++) {
        j = 0;
        switch (D_0050AC68->Unknown00) {
        case 1:
            for (; j < 14; j++) func_003BCAE8(13, 5);
            for (; j < 24; j++) func_003BCAE8(11, 5);
            break;
        case 2:
        default:
            for (; j < 5; j++) func_003BCAE8(13, 5);
            for (; j < 14; j++) func_003BCAE8(11, 5);
            for (; j < 24; j++) func_003BCAE8(8, 5);
            break;
        }
    }
    for (i = 0; i < D_0050AC68->Unknown01; i++) {
        func_003BCAE8(0, 0x18);
        func_003BCAE8(0, 0x18);
    }
    if (D_0050AC68->Unknown00 == 1) {
        D_0050AC68->Unknown08[0xE8] = 0;
        D_0050AC68->Unknown08[0x7CB] = 0xFF;
        D_0050AC68->Unknown08[0x7CA] = 0xFF;
    } else {
        D_0050AC68->Unknown08[0x7D5] |= 7;
        D_0050AC68->Unknown08[0x7D4] = 0xFF;
        D_0050AC68->Unknown08[0x7D7] = 0xF8;
    }
}
#endif
