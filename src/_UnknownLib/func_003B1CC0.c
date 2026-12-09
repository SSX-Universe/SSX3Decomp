#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1CC0", func_003B1CC0);
#ifdef SKIP_ASM
extern int D_00509538[];
extern int D_0050953C[];
extern int D_00509540[];
extern int D_00509544[];
extern int D_00509548[];
extern int D_0050954C[];
extern int D_00509550[];
extern char D_004954D0[]; // "sequence_display_extension", the marker bit's label
int func_003B1300(int bits); // reads that many bits from the bit reader
void func_003B2360(char* label); // checks a marker bit

// Parses an MPEG-2 sequence display extension: video format, the optional colour description and the display size
// (sequence_display_extension in DevvyDont's decomp; name kept func_).
void func_003B1CC0(void)
{
    D_00509538[0] = func_003B1300(3);
    D_0050953C[0] = func_003B1300(1);
    if (D_0050953C[0] != 0) {
        D_00509540[0] = func_003B1300(8);
        D_00509544[0] = func_003B1300(8);
        D_00509548[0] = func_003B1300(8);
    }
    D_0050954C[0] = func_003B1300(0xE);
    func_003B2360(D_004954D0);
    D_00509550[0] = func_003B1300(0xE);
}
#endif
