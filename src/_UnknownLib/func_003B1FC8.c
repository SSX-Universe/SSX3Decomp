#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1FC8", func_003B1FC8);
#ifdef SKIP_ASM
extern int D_00509524; // progressive sequence
extern int D_00509584; // picture structure (3: a frame picture)
extern int D_00509588; // top field first
extern int D_00509598; // repeat first field
extern int D_005095C0[]; // the frame centre offsets
extern int D_005095D0[];
extern char D_00495538[]; // "picture_display_extension", the first marker bit's label
extern char D_00495568[]; // the second marker bit's label
int func_003B1300(int bits); // reads that many bits from the bit reader
void func_003B2360(char* label); // checks a marker bit

// Parses an MPEG-2 picture display extension (picture_display_extension in DevvyDont's decomp; name kept func_): the
// number of frame centre offsets depends on the sequence and picture structure, each one is two 16-bit values.
void func_003B1FC8(void)
{
    int n;
    int i;
    if (D_00509524 != 0) {
        if (D_00509598 == 0) {
            n = 1;
        } else {
            n = D_00509588 != 0 ? 3 : 2;
        }
    } else if (D_00509584 != 3) {
        n = 1;
    } else {
        n = D_00509598 != 0 ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        D_005095C0[i] = func_003B1300(0x10);
        func_003B2360(D_00495538);
        D_005095D0[i] = func_003B1300(0x10);
        func_003B2360(D_00495568);
    }
}
#endif
