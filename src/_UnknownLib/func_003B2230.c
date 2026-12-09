#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2230", func_003B2230);
#ifdef SKIP_ASM
extern char* D_0050A088[]; // the stream decoder state
extern int D_005095F8[];
extern int D_005095FC[];
extern int D_00509600[];
extern int D_00509604[];
extern int D_00509608[];
extern int D_0050960C[];
extern char D_00495598[];
extern char D_004955D0[];

int func_003B1300(int bits);
void func_003B2360(char* label);

// Reads an MPEG-2 picture spatial scalable extension header (picture_spatial_scalable_extension in DevvyDont's
// decomp; name kept func_): the lower layer's temporal reference, its signed 15-bit horizontal and vertical offsets
// (each followed by a checked marker bit), the spatial-temporal weight table index and two lower-layer field flags;
// marks the stream as spatially scalable (+0x430).
void func_003B2230(void)
{
    *(int*)(D_0050A088[0] + 0x430) = 1;
    D_005095F8[0] = func_003B1300(10);
    func_003B2360(D_00495598);
    D_005095FC[0] = func_003B1300(0xF);
    if (D_005095FC[0] >= 0x4000) {
        D_005095FC[0] -= 0x8000;
    }
    func_003B2360(D_004955D0);
    D_00509600[0] = func_003B1300(0xF);
    if (D_00509600[0] >= 0x4000) {
        D_00509600[0] -= 0x8000;
    }
    D_00509604[0] = func_003B1300(2);
    D_00509608[0] = func_003B1300(1);
    D_0050960C[0] = func_003B1300(1);
}
#endif
