#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F63F0", func_003F63F0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x9C];
    unsigned int Unknown9C;
    char UnknownA0[0x14];
    int UnknownB4;
    int UnknownB8;
    int UnknownBC;
    int (*UnknownC0)(int value);
} tUnknown00525F80;

extern tUnknown00525F80 D_00525F80;

int func_003F5F88(void);
int func_003F6138(void);
void func_003F5F08(void);
void func_003F60B8(void);

void func_003F63F0(void)
{
    switch (D_00525F80.Unknown9C) {
    case 0:
        break;
    case 1:
        func_003F5F88();
        break;
    case 2:
        func_003F6138();
        break;
    case 3:
        if (D_00525F80.UnknownC0(1)) {
            D_00525F80.Unknown9C = 0;
        }
        break;
    }
    if (D_00525F80.Unknown9C == 0) {
        if (D_00525F80.UnknownC0(0)) {
            D_00525F80.Unknown9C = 3;
        }
        if (D_00525F80.Unknown9C == 0) {
            D_00525F80.UnknownB4++;
            if (D_00525F80.UnknownB4 > D_00525F80.UnknownB8) {
                D_00525F80.UnknownB4 = 0;
                func_003F5F08();
            } else {
                func_003F60B8();
            }
        }
    }
}
#endif
