#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00396C30", SetBlendMatrices__15cPS2GraphicsManP18tUnknownMatrixListP8t4MatrixPPUl);
#ifdef SKIP_ASM
// A count and the indices of the matrices to upload (no source names).
struct tUnknownMatrixList {
    int Count;
    int* Index;
};

extern char D_80[]; // VU1 microprogram addresses (absolute symbols)
extern char D_70[];

// Appends a VIF packet that uploads matrices[list->Index[i]] for each i to the packet at *cursor: a DMA header,
// STCYCL and UNPACK V4-32 codes, the matrices (copied with VU0), then UNPACK S-32 of the count and two microprogram
// calls (D_80, D_70); advances *cursor (devvy: cPS2GraphicsMan::SetBlendMatrices).
void cPS2GraphicsMan::SetBlendMatrices(tUnknownMatrixList* list, t4Matrix* matrices, unsigned long** cursor)
{
    int count = list->Count;
    int* index = list->Index;
    unsigned long* packet = *cursor;
    packet[0] = (count << 2) | 0x10000002;
    packet[2] = (unsigned long)0x8000 << 45;
    packet[3] = ((unsigned long)(unsigned int)((count << 18) | 0x6C000011) << 32) | 0x1000101;
    packet[1] = 0;
    packet += 4;
    for (int i = 0; i < count; i++) {
        *(t4Matrix*)packet = matrices[index[i]];
        packet += 8;
    }
    packet[0] = ((unsigned long)count << 32) | 0x600103FF;
    packet[1] = (unsigned long)(((unsigned int)D_80 >> 3) | 0x14000000) |
                ((unsigned long)(((unsigned int)D_70 >> 3) | 0x14000000) << 32);
    packet += 2;
    *cursor = packet;
}
#endif
