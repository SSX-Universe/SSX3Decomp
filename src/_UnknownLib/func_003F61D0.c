#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F61D0", func_003F61D0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x88];
    unsigned char Unknown88;
    char Unknown89[3];
} tUnknown00525F80Entry;

typedef struct {
    char Unknown00[0x10];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[3];
    int UnknownA4;
    tUnknown00525F80Entry* UnknownA8;
    int UnknownAC;
    int UnknownB0;
    int UnknownB4;
    int UnknownB8;
    void (*UnknownBC)();
    void (*UnknownC0)();
} tUnknown00525F80;

extern tUnknown00525F80 D_00525F80;

int func_003F5DA8(const char* path, const char* args);
int func_0040C028(int* count);
void func_003F6358();
void func_003F61C8();
void func_003F5F08(void);
int func_003F5F88(void);

int func_003F61D0(const char* path, const char* args, tUnknown00525F80Entry* entries, void (*first)(),
                  void (*second)())
{
    int i;
    if (func_003F5DA8(path, args) < 0 || func_0040C028(&D_00525F80.Unknown90) == -1) {
        return -1;
    }
    if (D_00525F80.Unknown90 > 8) {
        D_00525F80.Unknown90 = 8;
    }
    D_00525F80.UnknownA8 = entries;
    for (i = 0; i < D_00525F80.Unknown90; i++) {
        D_00525F80.Unknown10[i] = 0;
        D_00525F80.Unknown94[i] = 0;
        entries[i].Unknown88 = 0;
    }
    D_00525F80.UnknownA4 = 0;
    D_00525F80.UnknownB8 = 0x3C;
    D_00525F80.UnknownB4 = 0x3C;
    D_00525F80.UnknownA0 = 0;
    D_00525F80.UnknownBC = first ? first : func_003F6358;
    D_00525F80.UnknownC0 = second ? second : func_003F61C8;
    func_003F5F08();
    while (func_003F5F88()) {
    }
    return 0;
}
#endif
