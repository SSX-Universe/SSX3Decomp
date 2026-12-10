#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF0F0", func_003BF0F0);
#ifdef SKIP_ASM
// The work area.
typedef struct {
    char Unknown000[0xA20];
    char* UnknownA20;          // the line buffer
    char* UnknownA24;          // the window table
    char* UnknownA28;          // the transform tables
    char* UnknownA2C;
    char* UnknownA30;
    char* UnknownA34;
    char* UnknownA38;
    unsigned char UnknownA3C;  // the work area is in the scratchpad
} tUnknown0050AC6C;

// The encoder state.
typedef struct {
    unsigned char Unknown00;   // the mode
    unsigned char Unknown01;   // the number of channels
    char Unknown02[2];
    unsigned short Unknown04;  // the filter length
    short Unknown06;           // the output bit position
    int Unknown08;             // the output frame
    char Unknown0C[0x84 - 0x0C];
    int* Unknown84[5];         // per channel, its history first
} tUnknown0050AC68;

extern tUnknown0050AC68* D_0050AC68;
extern tUnknown0050AC6C* D_0050AC6C;
extern char D_0044C980[];
extern char D_0044C990[];
extern char D_0044C9B0[];
extern char D_0044C9E0[];
extern char D_0044CA40[];
extern char D_0044CB00[];
extern char D_0044CF00[];
extern char D_0044D500[];

void func_003BC968(char* source, char* dest, int count, int flags); // DMA to the scratchpad
void func_003BCBA0(void);                                           // writes the frame header
void func_003BD220(int source, tUnknown0050AC6C* work, int line);
void func_003BD5B8(int channel);
void func_003BDE08(int channel);
void func_003BD9C0(void);
void func_003BE6E0(int* data);

// Encodes one frame from the channels' input into an output buffer; returns -3 for a misaligned input or output
// (DTSENC_encodeFrame in the DevvyDont decomp; name kept func_).
int func_003BF0F0(int* data, int output, char* buf)
{
    int i;

    if (output & 1) {
        return -3;
    }
    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    D_0050AC6C = (tUnknown0050AC6C*)buf;
    D_0050AC6C->UnknownA3C = ((int)buf & 0x70000000) == 0x70000000;
    if (D_0050AC6C->UnknownA3C) {
        buf += 0xA40;
        D_0050AC6C->UnknownA24 = buf;
        if (D_0050AC68->Unknown04 == 0xE0) {
            func_003BC968(D_0044CB00, buf, 0x40, 0);
            buf += 0x400;
        } else if (D_0050AC68->Unknown04 == 352) {
            func_003BC968(D_0044CF00, buf, 0x60, 0);
            buf += 0x600;
        } else {
            func_003BC968(D_0044D500, buf, 0x80, 0);
            buf += 0x800;
        }
        D_0050AC6C->UnknownA20 = buf;
        buf += (D_0050AC68->Unknown04 + 0x200) * 4;
        D_0050AC6C->UnknownA28 = buf;
        D_0050AC6C->UnknownA2C = buf + 0x10;
        D_0050AC6C->UnknownA30 = buf + 0x30;
        D_0050AC6C->UnknownA34 = buf + 0x60;
        D_0050AC6C->UnknownA38 = buf + 0xC0;
        func_003BC968(D_0044C980, buf, 18, 0x10000);
    } else {
        D_0050AC6C->UnknownA20 = buf + 0xA40;
        if (D_0050AC68->Unknown04 == 0xE0) {
            D_0050AC6C->UnknownA24 = D_0044CB00;
        } else if (D_0050AC68->Unknown04 == 352) {
            D_0050AC6C->UnknownA24 = D_0044CF00;
        } else if (D_0050AC68->Unknown04 == 0x1E0) {
            D_0050AC6C->UnknownA24 = D_0044D500;
        }
        D_0050AC6C->UnknownA28 = D_0044C980;
        D_0050AC6C->UnknownA2C = D_0044C990;
        D_0050AC6C->UnknownA30 = D_0044C9B0;
        D_0050AC6C->UnknownA34 = D_0044C9E0;
        D_0050AC6C->UnknownA38 = D_0044CA40;
    }
    if (D_0050AC68->Unknown08 != output) {
        D_0050AC68->Unknown08 = output;
        D_0050AC68->Unknown06 = 0;
        func_003BCBA0();
    }
    for (i = 0; i < D_0050AC68->Unknown01; i++) {
        if (data[i] & 0xF) {
            return -3;
        }
        func_003BD220(data[i], D_0050AC6C, *D_0050AC68->Unknown84[i]);
        if (D_0050AC68->Unknown00 == 1) {
            func_003BD5B8(i);
        } else {
            func_003BDE08(i);
        }
    }
    if (D_0050AC68->Unknown00 == 1) {
        func_003BD9C0();
    } else {
        func_003BE6E0(data);
    }
    return 0;
}
#endif
