#include "common.h"
#include "snd.h"

// The generator's six state words (PSP name), and the six constants the seed is added to (unnamed).
extern unsigned int SNDIrandseed[6];
unsigned int SNDIrandseedorig[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x0702C49C, 0x9E353F7D, 0x6FDF3B64 };

INCLUDE_ASM("snd/cmn/srandom", SNDI_randomseed__FUi);
#ifdef SKIP_ASM
void SNDI_randomseed(unsigned int seed)
{
    int i;

    for (i = 0; i < 6; i++) {
        SNDIrandseed[i] = SNDIrandseedorig[i] + seed;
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

    result = SNDIrandseed[5] + SNDIrandseed[4];
    if (result < SNDIrandseed[5] || result < SNDIrandseed[4]) {
        carry = 1;
    }
    SNDIrandseed[4] = result;
    result = result + SNDIrandseed[3] + carry;
    carry = result < SNDIrandseed[3];
    SNDIrandseed[3] = result;
    result = result + SNDIrandseed[2] + carry;
    carry = result < SNDIrandseed[2];
    SNDIrandseed[2] = result;
    result = result + SNDIrandseed[1] + carry;
    carry = result < SNDIrandseed[1];
    SNDIrandseed[1] = result;
    result = result + SNDIrandseed[0] + carry;
    SNDIrandseed[0] = result;
    if (++SNDIrandseed[5] == 0) {
        if (++SNDIrandseed[4] == 0) {
            if (++SNDIrandseed[3] == 0) {
                if (++SNDIrandseed[2] == 0) {
                    if (++SNDIrandseed[1] == 0) {
                        result = ++SNDIrandseed[0];
                    }
                }
            }
        }
    }
    return result;
}
#endif
