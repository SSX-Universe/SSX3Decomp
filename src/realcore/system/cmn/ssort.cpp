#include "common.h"
#include <stdio.h>
#include "debug.h"

// File name from FIFA 2005's librealsystemz.a (ssort.cpp.obj).

// SORT_shell's gaps (PSP name: a static in SORT_shell there)
int inctable[14] = {
    1, 4, 13, 40, 121, 364, 1093,
    3280, 9841, 29524, 88573, 265720, 797161, 0x7FFFFFFF,
};

int func_003E6428(int unused, const char* text);

// The device names (strings in realcore/system/cmn/abortmsg's piece of .rodata).
extern char D_00495F18[];
extern char D_00495F20[];

// The print device table (PSP name), 8 entries: two unnamed slots and the console, which prints with
// func_003E6428 above.
PRINTDEVICEINFO PRINTdevicelist[8] = {
    { D_00495F18, 0, 0 },
    { D_00495F18, 0, 0 },
    { D_00495F20, (void (*)(PRINTCHANNEL, const char*))func_003E6428, 0 },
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

INCLUDE_ASM("realcore/system/cmn/ssort", func_003E6428__FiPCc);
#ifdef SKIP_ASM
// Prints a string, ignoring its first argument (no name or caller known; no counterpart in the PSP map, FIFA 2005's
// librealsystemz, NASCAR 2005, GoldenEye or MoH). It sits between SORT_shell and memfill's MEM_fill, so it goes with
// the file before it.
int func_003E6428(int unused, const char* text)
{
    return printf(text);
}
#endif
