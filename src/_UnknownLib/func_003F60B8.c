#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F60B8", func_003F60B8);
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

int func_003F6040(int start);
int func_0040C390(int index, tUnknown00525F80Entry* entry);

void func_003F60B8()
{
    int index = func_003F6040(D_00525F80.UnknownA4 + 1);
    if (index != -1) {
        tUnknown00525F80Entry* entry;
        D_00525F80.UnknownA4 = index;
        entry = &D_00525F80.UnknownA8[index];
        D_00525F80.UnknownAC = entry->Unknown00;
        D_00525F80.UnknownB0 = entry->Unknown04;
        if (func_0040C390(index, entry) == 0) {
            D_00525F80.Unknown9C = 2;
            D_00525F80.UnknownA0 = 1;
        }
    }
}
#endif
