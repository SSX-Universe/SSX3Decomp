#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB5C0", func_003DB5C0);

#ifdef SKIP_ASM
/* 32 history pairs of {value, tag}, as func_003DB790 declares them. */
extern unsigned short D_00450B88[32][2];
extern int D_004A4858; /* gp+0x1768: index of the newest pair */

unsigned int func_003DB4D0(void);

int func_003DB5C0(int range, int tag) {
    int lim = range / 2;
    int tries = 0;
    int stop = 0;
    int best;
    int bestDist = -1;
    int v;
    int t;

    if (lim > 10) {
        lim = 10;
    }
    best = (func_003DB4D0() >> 16) * range >> 16;
    if (tag == -1) {
        return best;
    }
    t = tag & 0xFFFF;
    do {
        int n;
        int pos;
        int found;
        int i;
        int j;
        int done;

        v = (func_003DB4D0() >> 16) * range >> 16;
        n = lim;
        if (n > 32) {
            n = 32;
        }
        pos = D_004A4858;
        found = -1;
        i = 0;
        j = 0;
        done = 0;
        do {
            if (i < n) {
                if (D_00450B88[pos][1] == t) {
                    i++;
                    if (D_00450B88[pos][0] == v) {
                        done = 1;
                        found = i - 1;
                    }
                }
            } else {
                done = 1;
            }
            pos--;
            j++;
            if (pos < 0) {
                pos += 32;
            }
            if (j > 32) {
                done = 1;
            }
        } while (!done);
        if (found == -1) {
            best = v;
            stop = 1;
        } else if (bestDist < found) {
            bestDist = found;
            best = v;
        }
        if (++tries >= 32) {
            stop = 1;
        }
    } while (!stop);
    D_004A4858++;
    if (D_004A4858 >= 32) {
        D_004A4858 = 0;
    }
    D_00450B88[D_004A4858][0] = best;
    D_00450B88[D_004A4858][1] = t;
    return v;
}
#endif
