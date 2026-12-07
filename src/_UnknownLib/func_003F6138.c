#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6138", func_003F6138);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    char Unknown0C[0x7C];
    unsigned char Unknown88;
    char Unknown89[3];
} tUnknown00525F80Entry;

typedef struct {
    char Unknown00[8];
    char Unknown08[8];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[3];
    int UnknownA4; // the current entry
    tUnknown00525F80Entry* UnknownA8;
    int UnknownAC;
    int UnknownB0;
} tUnknown00525F80;

extern tUnknown00525F80 D_00525F80;

int func_0040C810(int mode, int* result);

int func_003F6138()
{
    int result;
    int status = func_0040C810(0, &result);
    if (status != 0) {
        return status;
    }
    {
        tUnknown00525F80Entry* entry = &D_00525F80.UnknownA8[D_00525F80.UnknownA4];
        if (entry->Unknown08 > 0 || entry->Unknown04 != D_00525F80.UnknownB0
            || entry->Unknown00 != D_00525F80.UnknownAC) {
            entry->Unknown88 = 1;
        }
        D_00525F80.UnknownA0 = 0;
        D_00525F80.Unknown9C = 0;
    }
    return status;
}
#endif
