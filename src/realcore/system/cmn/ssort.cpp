#include "common.h"
#include <stdio.h>
#include "debug.h"

// File name from FIFA 2005's librealsystemz.a (ssort.cpp.obj).

// SORT_shell's gaps (PSP name: a static in SORT_shell there)
int inctable[14] = {
    1, 4, 13, 40, 121, 364, 1093,
    3280, 9841, 29524, 88573, 265720, 797161, 0x7FFFFFFF,
};

int PRINT_debuggerfunc(PRINTCHANNEL channel, const char* text);

// The device names (strings in realcore/system/cmn/abortmsg's piece of .rodata).
extern char D_00495F18[];
extern char D_00495F20[];

// The print device table (PSP name), 8 entries: two unnamed slots and the console, which prints with
// PRINT_debuggerfunc above.
PRINTDEVICEINFO PRINTdevicelist[8] = {
    { D_00495F18, 0, 0 },
    { D_00495F18, 0, 0 },
    { D_00495F20, (void (*)(PRINTCHANNEL, const char*))PRINT_debuggerfunc, 0 },
};

INCLUDE_ASM("realcore/system/cmn/ssort", SORT_shell);
#ifdef SKIP_ASM
#include "realmem.h"

extern int D_00451218[]; // the step sizes of the sort, ascending (no source name)

void SORT_shell(int count, int* keys, int* order)
{
    int k;
    int h;
    int i;
    for (k = 1; D_00451218[k] < count; k++) {
    }
    do {
        k--;
        h = D_00451218[k];
        for (i = h; i < count; i++) {
            int key = keys[i];
            int value = order[i];
            int j = i - h;
            do {
                if (keys[j] >= key) {
                    break;
                }
                keys[j + h] = keys[j];
                order[j + h] = order[j];
                j -= h;
            } while (j >= 0);
            keys[j + h] = key;
            order[j + h] = value;
        }
    } while (h > 1);
}
#endif

INCLUDE_ASM("realcore/system/cmn/ssort", PRINT_debuggerfunc__F12PRINTCHANNELPCc);
#ifdef SKIP_ASM
// The console print device's function (GoldenEye/MoH name PRINT_debuggerfunc__F12PRINTCHANNELPCc, printps2.o in
// the PSP map): prints the string and ignores the channel.
int PRINT_debuggerfunc(PRINTCHANNEL channel, const char* text)
{
    return printf(text);
}
#endif
