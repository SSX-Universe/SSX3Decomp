#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5128", PATHI_service);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see PATHI_switchproject for the same bank table.
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30; // the id
    int Unknown34;          // the entries; zero when the bank is not loaded
    char Unknown38[0x928 - 0x38];
} tUnknownBank; // 0x928 bytes

extern tUnknownBank D_00517610[4];
extern tUnknownBank* D_0044F420; // the current bank
extern unsigned int D_0044F430;  // its id, or -1
extern unsigned char D_0044F42C; // the path system is up
extern unsigned char D_0044F42D; // paused
extern unsigned char D_0044F434; // the pass kind
extern int D_0044F438;           // the tick time

int PATH_milliseconds__Fv(void);
void PATHI_serviceplayers__Fi(int on);
void PATHI_getmastertrack(void);
void PATHI_serviceproject(void);

// Selects bank i the way PATHI_switchproject does (retail inlines it here).
static inline unsigned int selectBank(int i)
{
    if ((unsigned int)i < 4) {
        D_0044F420 = &D_00517610[i];
        return D_0044F430 = D_00517610[i].Unknown30;
    } else if (i != -1) {
        D_0044F430 = 0;
    }
    return D_0044F430;
}

// Runs one service tick of the path system over every bank in use (PATHI_serviceTick in DevvyDont's decomp; name kept
// func_), unless it is paused, down or busy: records the pass kind, marks the system busy, reads the tick time and
// brackets the work with PATHI_serviceplayers (0) and (1); each bank in use is selected and has its leading voice found and
// its voices serviced. Clears the selection at the end.
void PATHI_service(unsigned char k)
{
    unsigned char i;
    if (D_0044F42D != 0)
        return;
    if (D_0044F42C == 0)
        return;
    if (D_0044F430 != 0)
        return;
    D_0044F434 = k;
    D_0044F430 = 0xFFFFFFFF;
    D_0044F438 = PATH_milliseconds__Fv();
    PATHI_serviceplayers__Fi(0);
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 == 0)
            continue;
        if (D_0044F430 == 0)
            D_0044F430 = 0xFFFFFFFF;
        if (selectBank(i) != 0) {
            PATHI_getmastertrack();
            PATHI_serviceproject();
        }
    }
    PATHI_serviceplayers__Fi(1);
    D_0044F430 = 0;
    D_0044F420 = 0;
}
#endif
