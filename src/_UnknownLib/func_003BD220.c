#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD220", DTSENC_filterblock);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown000[0x600];
    char Unknown600[0x200]; // two work blocks the passes bounce between
    char Unknown800[0x220];
    char* UnknownA20;       // the line buffer
    void* UnknownA24;
    void* UnknownA28;
    void* UnknownA2C;
    void* UnknownA30;
    void* UnknownA34;
    void* UnknownA38;
    unsigned char UnknownA3C; // whether DMA may be used
} tUnknown0050AC6C;

typedef struct {
    char Unknown0[4];
    unsigned short Unknown4; // the width
} tUnknown0050AC68;

extern tUnknown0050AC6C* snddtsstate[];
extern tUnknown0050AC68* snddtsbitpos[];

void DTSENC_dmatospr(void* source, void* dest, int count, int flags);
void DTSENC_dmafromspr(void* source, void* dest, int count, int flags);
void DTSENC_copyblock(void* source, void* dest, int count);
void DTSENC_s16tofloat(void* source, void* dest, int count);
void DTSENC_window4(void* source, void* table, void* dest);
void DTSENC_window6(void* source, void* table, void* dest);
void DTSENC_window8(void* source, void* table, void* dest);
void DTSENC_transform1(void* block);
void DTSENC_transform2(void* source, void* dest);
void DTSENC_transform3(void* source, void* dest);
void DTSENC_transform4(void* source, void* dest);
void DTSENC_transform5(void* source, void* dest);
void DTSENC_transform6(void* block, void* table);
void DTSENC_transform7(void* source, void* table, void* dest);
void DTSENC_transform8(void* source, void* table, void* dest);
void DTSENC_transform9(void* source, void* table, void* dest);
void DTSENC_transform10(void* source, void* table, void* dest, int stride);

// Decodes the four
// parts of a block through the transform passes, using scratchpad DMA when both buffers are in main memory.
void DTSENC_filterblock(char* source, char* output, char* line)
{
    short useDma; // the short type keeps retail's registers
    int i;

    if (snddtsstate[0]->UnknownA3C) {
        useDma = 0;
        if (((unsigned int)source & 0x70000000) != 0x70000000) {
            useDma = ((unsigned int)line & 0x70000000) != 0x70000000;
        }
    } else {
        useDma = 0;
    }
    if (useDma) {
        DTSENC_dmatospr(line, snddtsstate[0]->UnknownA20, snddtsbitpos[0]->Unknown4 >> 2, 0);
        DTSENC_s16tofloat(source, snddtsstate[0]->UnknownA20 + snddtsbitpos[0]->Unknown4 * 4, 0x200);
        if (*(volatile int*)0x1000D400 & 0x100) { // waits for the toSPR DMA channel
            while (*(volatile int*)0x1000D400 & 0x100) {
            }
        }
    } else {
        DTSENC_copyblock(line, snddtsstate[0]->UnknownA20, snddtsbitpos[0]->Unknown4);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (snddtsbitpos[0]->Unknown4 == 0xE0) {
                DTSENC_window4(snddtsstate[0]->UnknownA20 + i * 0x200, snddtsstate[0]->UnknownA24,
                              snddtsstate[0]->Unknown600);
            } else if (snddtsbitpos[0]->Unknown4 == 0x160) {
                DTSENC_window6(snddtsstate[0]->UnknownA20 + i * 0x200, snddtsstate[0]->UnknownA24,
                              snddtsstate[0]->Unknown600);
            } else {
                DTSENC_window8(snddtsstate[0]->UnknownA20 + i * 0x200, snddtsstate[0]->UnknownA24,
                              snddtsstate[0]->Unknown600);
            }
        } else {
            DTSENC_s16tofloat(source, snddtsstate[0]->UnknownA20 + snddtsbitpos[0]->Unknown4 * 4, 0x80);
            if (snddtsbitpos[0]->Unknown4 == 0xE0) {
                DTSENC_window4(snddtsstate[0]->UnknownA20, snddtsstate[0]->UnknownA24, snddtsstate[0]->Unknown600);
            } else if (snddtsbitpos[0]->Unknown4 == 0x160) {
                DTSENC_window6(snddtsstate[0]->UnknownA20, snddtsstate[0]->UnknownA24, snddtsstate[0]->Unknown600);
            } else {
                DTSENC_window8(snddtsstate[0]->UnknownA20, snddtsstate[0]->UnknownA24, snddtsstate[0]->Unknown600);
            }
            DTSENC_copyblock(snddtsstate[0]->UnknownA20 + 0x200, snddtsstate[0]->UnknownA20, snddtsbitpos[0]->Unknown4);
        }
        source += 0x100;
        DTSENC_transform1(snddtsstate[0]->Unknown600);
        DTSENC_transform2(snddtsstate[0]->Unknown600, snddtsstate[0]->Unknown800);
        DTSENC_transform3(snddtsstate[0]->Unknown800, snddtsstate[0]->Unknown600);
        DTSENC_transform4(snddtsstate[0]->Unknown600, snddtsstate[0]->Unknown800);
        DTSENC_transform5(snddtsstate[0]->Unknown800, snddtsstate[0]->Unknown600);
        DTSENC_transform6(snddtsstate[0]->Unknown600, snddtsstate[0]->UnknownA28);
        DTSENC_transform7(snddtsstate[0]->Unknown600, snddtsstate[0]->UnknownA2C, snddtsstate[0]->Unknown800);
        DTSENC_transform8(snddtsstate[0]->Unknown800, snddtsstate[0]->UnknownA30, snddtsstate[0]->Unknown600);
        DTSENC_transform9(snddtsstate[0]->Unknown600, snddtsstate[0]->UnknownA34, snddtsstate[0]->Unknown800);
        DTSENC_transform10(snddtsstate[0]->Unknown800, snddtsstate[0]->UnknownA38, output, 0x40);
        output += 0x10;
    }

    if (useDma) {
        DTSENC_dmafromspr(snddtsstate[0]->UnknownA20 + 0x800, line, snddtsbitpos[0]->Unknown4 >> 2, 0x10000);
    } else {
        DTSENC_copyblock(snddtsstate[0]->UnknownA20, line, snddtsbitpos[0]->Unknown4);
    }
}
#endif
