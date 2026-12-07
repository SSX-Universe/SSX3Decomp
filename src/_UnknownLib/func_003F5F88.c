#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5F88", func_003F5F88);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x10];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[0x1B];
    void (*UnknownBC)(int index, int value);
} tUnknown00525F80;

extern tUnknown00525F80 D_00525F80;

int func_0040C810(int mode, int* status);

int func_003F5F88(void)
{
    int status[4];
    int result = func_0040C810(1, status);
    if (result != 0) {
        return result;
    }
    {
        int i;
        for (i = 0; i < D_00525F80.Unknown90; i++) {
            if (D_00525F80.Unknown94[i] != D_00525F80.Unknown10[i]) {
                D_00525F80.UnknownBC(i, D_00525F80.Unknown10[i]);
            }
        }
        D_00525F80.UnknownA0 = 0;
        D_00525F80.Unknown9C = 0;
    }
    return result;
}
#endif
