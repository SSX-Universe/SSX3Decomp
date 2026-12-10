#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5128", func_003D5128);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see func_003D5450 for the same bank table.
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

int func_002AF370__Fv(void);
void func_002AEFA8__Fi(int on);
void func_003D4B00(void);
void func_003D4F10(void);

// Selects bank i the way func_003D5450 does (retail inlines it here).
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
// brackets the work with func_002AEFA8 (0) and (1); each bank in use is selected and has its leading voice found and
// its voices serviced. Clears the selection at the end.
void func_003D5128(unsigned char k)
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
    D_0044F438 = func_002AF370__Fv();
    func_002AEFA8__Fi(0);
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 == 0)
            continue;
        if (D_0044F430 == 0)
            D_0044F430 = 0xFFFFFFFF;
        if (selectBank(i) != 0) {
            func_003D4B00();
            func_003D4F10();
        }
    }
    func_002AEFA8__Fi(1);
    D_0044F430 = 0;
    D_0044F420 = 0;
}
#endif
