#include "common.h"
#include "snd.h"

// The generator's six state words, and the six constants the seed is added to (unnamed globals).
extern unsigned int D_0050AC50[6];
extern unsigned int SNDIrandseedorig[6];

INCLUDE_ASM("snd/cmn/srandom", SNDI_randomseed__FUi);
#ifdef SKIP_ASM
void SNDI_randomseed(unsigned int seed)
{
    int i;

    for (i = 0; i < 6; i++) {
        D_0050AC50[i] = SNDIrandseedorig[i] + seed;
    }
}
#endif

INCLUDE_ASM("snd/cmn/srandom", iSNDrandom__Fv);
#ifdef SKIP_ASM
// Six words added with carry, then a 6-word counter step.
unsigned int iSNDrandom()
{
    unsigned int result;
    unsigned int carry = 0;

    result = D_0050AC50[5] + D_0050AC50[4];
    if (result < D_0050AC50[5] || result < D_0050AC50[4]) {
        carry = 1;
    }
    D_0050AC50[4] = result;
    result = result + D_0050AC50[3] + carry;
    carry = result < D_0050AC50[3];
    D_0050AC50[3] = result;
    result = result + D_0050AC50[2] + carry;
    carry = result < D_0050AC50[2];
    D_0050AC50[2] = result;
    result = result + D_0050AC50[1] + carry;
    carry = result < D_0050AC50[1];
    D_0050AC50[1] = result;
    result = result + D_0050AC50[0] + carry;
    D_0050AC50[0] = result;
    if (++D_0050AC50[5] == 0) {
        if (++D_0050AC50[4] == 0) {
            if (++D_0050AC50[3] == 0) {
                if (++D_0050AC50[2] == 0) {
                    if (++D_0050AC50[1] == 0) {
                        result = ++D_0050AC50[0];
                    }
                }
            }
        }
    }
    return result;
}
#endif
