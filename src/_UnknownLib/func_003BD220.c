#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BD220", func_003BD220);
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

extern tUnknown0050AC6C* D_0050AC6C[];
extern tUnknown0050AC68* D_0050AC68[];

void func_003BC968(void* source, void* dest, int count, int flags);
void func_003BCA28(void* source, void* dest, int count, int flags);
void func_003BF3E0(void* source, void* dest, int count);
void func_003BF440(void* source, void* dest, int count);
void func_003BF4C0(void* source, void* table, void* dest);
void func_003BF5A0(void* source, void* table, void* dest);
void func_003BF6B0(void* source, void* table, void* dest);
void func_003BF800(void* block);
void func_003BF8D0(void* source, void* dest);
void func_003BF960(void* source, void* dest);
void func_003BFAC0(void* source, void* dest);
void func_003BFB90(void* source, void* dest);
void func_003BFC50(void* block, void* table);
void func_003BFD60(void* source, void* table, void* dest);
void func_003BFE80(void* source, void* table, void* dest);
void func_003BFFA0(void* source, void* table, void* dest);
void func_003C01A0(void* source, void* table, void* dest, int stride);

// Decodes the four
// parts of a block through the transform passes, using scratchpad DMA when both buffers are in main memory.
void func_003BD220(char* source, char* output, char* line)
{
    short useDma; // the short type keeps retail's registers
    int i;

    if (D_0050AC6C[0]->UnknownA3C) {
        useDma = 0;
        if (((unsigned int)source & 0x70000000) != 0x70000000) {
            useDma = ((unsigned int)line & 0x70000000) != 0x70000000;
        }
    } else {
        useDma = 0;
    }
    if (useDma) {
        func_003BC968(line, D_0050AC6C[0]->UnknownA20, D_0050AC68[0]->Unknown4 >> 2, 0);
        func_003BF440(source, D_0050AC6C[0]->UnknownA20 + D_0050AC68[0]->Unknown4 * 4, 0x200);
        if (*(volatile int*)0x1000D400 & 0x100) { // waits for the toSPR DMA channel
            while (*(volatile int*)0x1000D400 & 0x100) {
            }
        }
    } else {
        func_003BF3E0(line, D_0050AC6C[0]->UnknownA20, D_0050AC68[0]->Unknown4);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (D_0050AC68[0]->Unknown4 == 0xE0) {
                func_003BF4C0(D_0050AC6C[0]->UnknownA20 + i * 0x200, D_0050AC6C[0]->UnknownA24,
                              D_0050AC6C[0]->Unknown600);
            } else if (D_0050AC68[0]->Unknown4 == 0x160) {
                func_003BF5A0(D_0050AC6C[0]->UnknownA20 + i * 0x200, D_0050AC6C[0]->UnknownA24,
                              D_0050AC6C[0]->Unknown600);
            } else {
                func_003BF6B0(D_0050AC6C[0]->UnknownA20 + i * 0x200, D_0050AC6C[0]->UnknownA24,
                              D_0050AC6C[0]->Unknown600);
            }
        } else {
            func_003BF440(source, D_0050AC6C[0]->UnknownA20 + D_0050AC68[0]->Unknown4 * 4, 0x80);
            if (D_0050AC68[0]->Unknown4 == 0xE0) {
                func_003BF4C0(D_0050AC6C[0]->UnknownA20, D_0050AC6C[0]->UnknownA24, D_0050AC6C[0]->Unknown600);
            } else if (D_0050AC68[0]->Unknown4 == 0x160) {
                func_003BF5A0(D_0050AC6C[0]->UnknownA20, D_0050AC6C[0]->UnknownA24, D_0050AC6C[0]->Unknown600);
            } else {
                func_003BF6B0(D_0050AC6C[0]->UnknownA20, D_0050AC6C[0]->UnknownA24, D_0050AC6C[0]->Unknown600);
            }
            func_003BF3E0(D_0050AC6C[0]->UnknownA20 + 0x200, D_0050AC6C[0]->UnknownA20, D_0050AC68[0]->Unknown4);
        }
        source += 0x100;
        func_003BF800(D_0050AC6C[0]->Unknown600);
        func_003BF8D0(D_0050AC6C[0]->Unknown600, D_0050AC6C[0]->Unknown800);
        func_003BF960(D_0050AC6C[0]->Unknown800, D_0050AC6C[0]->Unknown600);
        func_003BFAC0(D_0050AC6C[0]->Unknown600, D_0050AC6C[0]->Unknown800);
        func_003BFB90(D_0050AC6C[0]->Unknown800, D_0050AC6C[0]->Unknown600);
        func_003BFC50(D_0050AC6C[0]->Unknown600, D_0050AC6C[0]->UnknownA28);
        func_003BFD60(D_0050AC6C[0]->Unknown600, D_0050AC6C[0]->UnknownA2C, D_0050AC6C[0]->Unknown800);
        func_003BFE80(D_0050AC6C[0]->Unknown800, D_0050AC6C[0]->UnknownA30, D_0050AC6C[0]->Unknown600);
        func_003BFFA0(D_0050AC6C[0]->Unknown600, D_0050AC6C[0]->UnknownA34, D_0050AC6C[0]->Unknown800);
        func_003C01A0(D_0050AC6C[0]->Unknown800, D_0050AC6C[0]->UnknownA38, output, 0x40);
        output += 0x10;
    }

    if (useDma) {
        func_003BCA28(D_0050AC6C[0]->UnknownA20 + 0x800, line, D_0050AC68[0]->Unknown4 >> 2, 0x10000);
    } else {
        func_003BF3E0(D_0050AC6C[0]->UnknownA20, line, D_0050AC68[0]->Unknown4);
    }
}
#endif
