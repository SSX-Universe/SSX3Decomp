#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0B78", PATHI_conditiondone);
#ifdef SKIP_ASM
// Marks the items of a path event as skipped (flag 0x4000000 in +0x8) between unmatched block ends
// (PATHI_skipToBlockEnd in DevvyDont's decomp; name kept func_). Walks the 16-byte items after base up to lim: type 1
// items (byte +0x9) open a nested block when bits 0x300000 of +0x8 are 0x100000 and close one when they are 0x200000
// or 0x300000, and a close at depth 0 counts n down. Every item reached while n is below 1 is flagged; it stops once
// n is below 0.
void PATHI_conditiondone(char* base, int n, char* lim)
{
    int depth = 0;
    char* item = base + 0x10;
    while (item <= lim && n >= 0) {
        if (((unsigned char*)item)[9] == 1) {
            unsigned blockBits = *(unsigned*)(item + 8) & 0x300000;
            if (blockBits == 0x100000) {
                depth++;
            } else if (blockBits == 0x300000) {
                if (depth-- < 1) {
                    n--;
                }
            } else if (blockBits == 0x200000) {
                if (depth-- < 1) {
                    n--;
                }
            }
        }
        if (n < 1) {
            *(unsigned*)(item + 8) |= 0x4000000;
        }
        item += 0x10;
    }
}
#endif
