#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF0F0", DTSENC_encodeframe);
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

extern tUnknown0050AC68* snddtsbitpos;
extern tUnknown0050AC6C* snddtsstate;
extern char snddtscos4[];
extern char snddtscos8[];
extern char snddtscos16[];
extern char snddtscos32[];
extern char snddtsbandlevels[];
extern char snddtsqmfwindow0[];
extern char snddtsqmfwindow1[];
extern char snddtsqmfwindow2[];

void DTSENC_dmatospr(char* source, char* dest, int count, int flags); // DMA to the scratchpad
void DTSENC_writeheader(void);                                           // writes the frame header
void DTSENC_filterblock(int source, tUnknown0050AC6C* work, int line);
void DTSENC_quantize40(int channel);
void DTSENC_quantize51(int channel);
void DTSENC_packscales40(void);
void DTSENC_packscales51(int* data);

// Encodes one frame from the channels' input into an output buffer; returns -3 for a misaligned input or output
// (DTSENC_encodeFrame in the DevvyDont decomp; name kept func_).
int DTSENC_encodeframe(int* data, int output, char* buf)
{
    int i;

    if (output & 1) {
        return -3;
    }
    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    snddtsstate = (tUnknown0050AC6C*)buf;
    snddtsstate->UnknownA3C = ((int)buf & 0x70000000) == 0x70000000;
    if (snddtsstate->UnknownA3C) {
        buf += 0xA40;
        snddtsstate->UnknownA24 = buf;
        if (snddtsbitpos->Unknown04 == 0xE0) {
            DTSENC_dmatospr(snddtsqmfwindow0, buf, 0x40, 0);
            buf += 0x400;
        } else if (snddtsbitpos->Unknown04 == 352) {
            DTSENC_dmatospr(snddtsqmfwindow1, buf, 0x60, 0);
            buf += 0x600;
        } else {
            DTSENC_dmatospr(snddtsqmfwindow2, buf, 0x80, 0);
            buf += 0x800;
        }
        snddtsstate->UnknownA20 = buf;
        buf += (snddtsbitpos->Unknown04 + 0x200) * 4;
        snddtsstate->UnknownA28 = buf;
        snddtsstate->UnknownA2C = buf + 0x10;
        snddtsstate->UnknownA30 = buf + 0x30;
        snddtsstate->UnknownA34 = buf + 0x60;
        snddtsstate->UnknownA38 = buf + 0xC0;
        DTSENC_dmatospr(snddtscos4, buf, 18, 0x10000);
    } else {
        snddtsstate->UnknownA20 = buf + 0xA40;
        if (snddtsbitpos->Unknown04 == 0xE0) {
            snddtsstate->UnknownA24 = snddtsqmfwindow0;
        } else if (snddtsbitpos->Unknown04 == 352) {
            snddtsstate->UnknownA24 = snddtsqmfwindow1;
        } else if (snddtsbitpos->Unknown04 == 0x1E0) {
            snddtsstate->UnknownA24 = snddtsqmfwindow2;
        }
        snddtsstate->UnknownA28 = snddtscos4;
        snddtsstate->UnknownA2C = snddtscos8;
        snddtsstate->UnknownA30 = snddtscos16;
        snddtsstate->UnknownA34 = snddtscos32;
        snddtsstate->UnknownA38 = snddtsbandlevels;
    }
    if (snddtsbitpos->Unknown08 != output) {
        snddtsbitpos->Unknown08 = output;
        snddtsbitpos->Unknown06 = 0;
        DTSENC_writeheader();
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        if (data[i] & 0xF) {
            return -3;
        }
        DTSENC_filterblock(data[i], snddtsstate, *snddtsbitpos->Unknown84[i]);
        if (snddtsbitpos->Unknown00 == 1) {
            DTSENC_quantize40(i);
        } else {
            DTSENC_quantize51(i);
        }
    }
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_packscales40();
    } else {
        DTSENC_packscales51(data);
    }
    return 0;
}
#endif
