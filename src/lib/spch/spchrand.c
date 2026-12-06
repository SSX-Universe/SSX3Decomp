#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchrand", iSPCH_EACrandom);
#ifdef SKIP_ASM
extern unsigned int D_00450B70[];

unsigned int iSPCH_EACrandom(void) {
    unsigned int x = D_00450B70[5] + D_00450B70[4];
    unsigned int c = 0;

    if (x < D_00450B70[5] || x < D_00450B70[4]) {
        c = 1;
    }
    D_00450B70[4] = x;
    x = x + D_00450B70[3] + c;
    c = x < D_00450B70[3];
    D_00450B70[3] = x;
    x = x + D_00450B70[2] + c;
    c = x < D_00450B70[2];
    D_00450B70[2] = x;
    x = x + D_00450B70[1] + c;
    c = x < D_00450B70[1];
    D_00450B70[1] = x;
    x = x + D_00450B70[0] + c;
    D_00450B70[0] = x;
    if (++D_00450B70[5] == 0 && ++D_00450B70[4] == 0 && ++D_00450B70[3] == 0 && ++D_00450B70[2] == 0 &&
        ++D_00450B70[1] == 0) {
        D_00450B70[0] = x + 1;
        x = D_00450B70[0];
    }
    return x;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", iSPCH_Rand);

#ifdef SKIP_ASM
/* 32 history pairs of {value, tag}, as iSPCH_InitRandom declares them. */
extern unsigned short D_00450B88[32][2];
extern int D_004A4858; /* gp+0x1768: index of the newest pair */

unsigned int iSPCH_EACrandom(void);

int iSPCH_Rand(int range, int tag) {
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
    best = (iSPCH_EACrandom() >> 16) * range >> 16;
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

        v = (iSPCH_EACrandom() >> 16) * range >> 16;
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

INCLUDE_ASM("lib/spch/spchrand", iSPCH_InitRandom);
#ifdef SKIP_ASM

extern unsigned short D_00450B88[32][2];
extern unsigned int D_00450B70[];
extern int D_004A4858; /* gp+0x1768 */

void iSPCH_InitRandom(int seed) {
    unsigned int v;
    int i;

    for (i = 0; i < 32; i++) {
        D_00450B88[i][0] = 0xFFFF;
        D_00450B88[i][1] = 0xFFFF;
    }
    seed += seed << 16;
    v = seed + 0xF22D0E56;
    D_00450B70[0] = v;
    v += 0x96041893;
    D_00450B70[1] = v;
    v += 0x3DF3B646;
    D_00450B70[2] = v;
    v += 0x40DDE76D;
    D_00450B70[3] = v;
    v += 0x97327AE1;
    D_00450B70[4] = v;
    v += 0xD1A9FBE7;
    D_004A4858 = 0;
    D_00450B70[5] = v;
}
#endif
