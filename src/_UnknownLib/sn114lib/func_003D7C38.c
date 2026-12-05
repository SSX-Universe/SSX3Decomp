#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7C38", func_003D7C38);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D7C38(unsigned int index) {
    int slot;
    int next = -1;

    if (index < 16) {
        if (D_0044FFF8.voices[index].busy == 0) {
            slot = D_0044FFF8.voices[index].slot;
            D_0044FFF8.voices[index].active = 0;
            if (index == D_0044FFF8.b[slot]) {
                D_0044FFF8.b[slot] = -1;
            }
            if (index == D_0044FFF8.a[slot]) {
                D_0044FFF8.a[slot] = -1;
            }
            next = D_0044FFF8.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (D_0044FFF8.voices[next].busy == 0) {
                    next = -1;
                } else if (D_0044FFF8.voices[next].active != 0) {
                    if (next == D_0044FFF8.a[slot]) {
                        D_0044FFF8.a[slot] = -1;
                    }
                    D_0044FFF8.voices[next].active = 0;
                    next = D_0044FFF8.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (D_0044FFF8.voices[index].busy == 0) {
                D_0044FFF8.counts[slot]--;
            }
            if (D_0044FFF8.counts[slot] < 0) {
                D_0044FFF8.counts[slot] = 0;
            }
        }
    }
}
#endif
