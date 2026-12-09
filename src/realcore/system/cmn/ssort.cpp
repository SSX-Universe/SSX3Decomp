#include "common.h"

// File name from FIFA 2005's librealsystemz.a (ssort.cpp.obj).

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
