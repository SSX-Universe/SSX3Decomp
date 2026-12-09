#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B20B8", func_003B20B8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x428];
    int Unknown428;
    int Unknown42C;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int D_00509570[];
extern int D_00509580[];
extern int D_00509584[];
extern int D_00509588[];
extern int D_0050958C[];
extern int D_00509590[];
extern int D_00509594[];
extern int D_00509598[];
extern int D_0050959C[];
extern int D_005095A0[];
extern int D_005095A4[];
extern int D_005095A8[];
extern int D_005095AC[];
extern int D_005095B0[];
extern int D_005095B4[];
extern int D_005095B8[];

int func_003B1300(int bits); // reads the next bits of the stream

// Reads the header fields of the stream (no source names).
void func_003B20B8(void)
{
    D_00509570[0] = func_003B1300(4);
    D_00509570[1] = func_003B1300(4);
    D_00509570[2] = func_003B1300(4);
    D_00509570[3] = func_003B1300(4);
    D_00509580[0] = func_003B1300(2);
    D_00509584[0] = func_003B1300(2);
    D_00509588[0] = func_003B1300(1);
    D_0050958C[0] = func_003B1300(1);
    D_00509590[0] = func_003B1300(1);
    D_0050A088[0]->Unknown428 = func_003B1300(1);
    D_00509594[0] = func_003B1300(1);
    D_0050A088[0]->Unknown42C = func_003B1300(1);
    D_00509598[0] = func_003B1300(1);
    D_0050959C[0] = func_003B1300(1);
    D_005095A0[0] = func_003B1300(1);
    D_005095A4[0] = func_003B1300(1);
    if (D_005095A4[0]) {
        D_005095A8[0] = func_003B1300(1);
        D_005095AC[0] = func_003B1300(3);
        D_005095B0[0] = func_003B1300(1);
        D_005095B4[0] = func_003B1300(7);
        D_005095B8[0] = func_003B1300(8);
    }
}
#endif
