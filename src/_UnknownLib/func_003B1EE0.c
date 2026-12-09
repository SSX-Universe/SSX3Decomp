#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1EE0", func_003B1EE0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x424];
    int scalableMode; // the extension's mode plus one
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;
extern int D_005095DC; // the layer id
extern int D_005095E0; // the lower layer's horizontal size
extern int D_005095E4; // the lower layer's vertical size
extern int D_005095E8; // the subsampling factors
extern int D_005095EC;
extern int D_005095F0;
extern int D_005095F4;
extern char D_004954F0[]; // "sequence_scalable_extension", the marker bit's label
extern char D_00495510[]; // the unsupported temporal scalability message
int func_003B1300(int bits); // reads that many bits from the bit reader
void func_003B2360(char* label); // checks a marker bit
void func_003B11E8__Fv(char* message); // reports a fatal error

// Parses an MPEG-2 sequence scalable extension (sequence_scalable_extension in DevvyDont's decomp; name kept func_).
void func_003B1EE0(void)
{
    D_0050A088->scalableMode = func_003B1300(2) + 1;
    D_005095DC = func_003B1300(4);
    if (D_0050A088->scalableMode == 2) {
        D_005095E0 = func_003B1300(0xE);
        func_003B2360(D_004954F0);
        D_005095E4 = func_003B1300(0xE);
        D_005095E8 = func_003B1300(5);
        D_005095EC = func_003B1300(5);
        D_005095F0 = func_003B1300(5);
        D_005095F4 = func_003B1300(5);
    }
    if (D_0050A088->scalableMode == 4) {
        func_003B11E8__Fv(D_00495510);
    }
}
#endif
