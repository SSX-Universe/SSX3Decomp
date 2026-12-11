#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1940", PATH_clearallevents);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[0xDC];
    int UnknownDC[0x10];
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);
void PATHI_releaseevent(int slot, int mode);

// Cancels the pending events of the path players a mask selects (PATH_cancelEvents in DevvyDont's decomp; name kept
// func_): does nothing unless the path system is up and idle; matches players by class and group bits, and for each
// removes every pending event with mode 2. Clears the selection at the end.
void PATH_clearallevents(unsigned int mask)
{
    int i, j;
    unsigned int fl, classBits, groupBits;
    if (D_0044F42C[0] != 0) {
        if (D_0044F430[0] == 0) {
            if (PATHI_switchproject(-1) != 0) {
                for (i = 0; i < 4; i++) {
                    if (D_00517610[i].Unknown34 != 0) {
                        fl = D_00517610[i].Unknown30;
                        classBits = fl & 0xF0000000;
                        if ((classBits & mask) != 0 && (groupBits = fl & 0x0F000000, (groupBits & mask) != 0)) {
                            if (PATHI_switchproject(i & 0xFF) != 0) {
                                for (j = 0; j < 0x10; j++) {
                                    if (D_0044F420[0]->UnknownDC[j] != 0) {
                                        PATHI_releaseevent(j, 2);
                                    }
                                }
                            }
                        }
                    }
                }
                D_0044F420[0] = 0;
                D_0044F430[0] = 0;
            }
        }
    }
}
#endif
