#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5450", func_003D5450);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see func_003D21C0 for the table D_0044F420.
typedef struct {
    char Unknown00[0x30];
    int Unknown30; // the id
    char* Unknown34; // the entries; zero when the bank is not loaded
    char Unknown38[0x928 - 0x38];
} tUnknownBank; // 0x928 bytes

extern tUnknownBank D_00517610[4];
extern tUnknownBank* D_0044F420; // the current bank
extern unsigned int D_0044F430;           // its id, or -1

// Makes bank `index` the current one when it is loaded, otherwise clears the id unless -1 was asked for; returns the
// id (name unknown).
unsigned int func_003D5450(int index)
{
    if (D_0044F430 == 0) {
        D_0044F430 = 0xFFFFFFFF;
    }
    if ((unsigned int)index < 4) {
        tUnknownBank* bank = &D_00517610[index];
        if (bank->Unknown34 != 0) {
            D_0044F420 = bank;
            D_0044F430 = bank->Unknown30;
            return D_0044F430;
        }
    }
    if (index != -1) {
        D_0044F430 = 0;
    }
    return D_0044F430;
}
#endif
