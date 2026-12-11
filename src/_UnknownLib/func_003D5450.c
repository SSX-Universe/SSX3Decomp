#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5450", PATHI_switchproject);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see PATHI_seteventfilter for the table pfstate.
typedef struct {
    char Unknown00[0x30];
    int Unknown30; // the id
    char* Unknown34; // the entries; zero when the bank is not loaded
    char Unknown38[0x928 - 0x38];
} tUnknownBank; // 0x928 bytes

extern tUnknownBank pfstates[4];
extern tUnknownBank* pfstate; // the current bank
extern unsigned int pflock;           // its id, or -1

// Makes bank `index` the current one when it is loaded, otherwise clears the id unless -1 was asked for; returns the
// id (name unknown).
unsigned int PATHI_switchproject(int index)
{
    if (pflock == 0) {
        pflock = 0xFFFFFFFF;
    }
    if ((unsigned int)index < 4 && pfstates[index].Unknown34 != 0) {
        pflock = pfstates[index].Unknown30;
        pfstate = &pfstates[index];
        return pflock;
    }
    if (index != -1) {
        pflock = 0;
    }
    return pflock;
}
#endif
