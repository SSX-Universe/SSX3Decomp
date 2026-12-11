#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5450", PATHI_switchproject);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see PATHI_seteventfilter for the table D_0044F420.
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
unsigned int PATHI_switchproject(int index)
{
    if (D_0044F430 == 0) {
        D_0044F430 = 0xFFFFFFFF;
    }
    if ((unsigned int)index < 4 && D_00517610[index].Unknown34 != 0) {
        D_0044F430 = D_00517610[index].Unknown30;
        D_0044F420 = &D_00517610[index];
        return D_0044F430;
    }
    if (index != -1) {
        D_0044F430 = 0;
    }
    return D_0044F430;
}
#endif
