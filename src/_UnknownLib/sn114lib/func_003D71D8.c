#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D71D8", func_003D71D8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

extern int D_004A4840;   /* gp+0x1750 */
extern short D_004A4844; /* gp+0x1754 */

void func_003D71D8(void) {
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        D_0044FFF8.counts[i] = 0;
        D_0044FFF8.a[i] = -1;
        D_0044FFF8.b[i] = -1;
    }
    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        D_0044FFF8.voices[i].active = 0;
        D_0044FFF8.voices[i].sub = 0;
        D_0044FFF8.voices[i].age = 0;
        D_0044FFF8.voices[i].sound = 0;
        D_0044FFF8.voices[i].slot = 0xFF;
        for (j = 19; j >= 0; j--) {
            D_0044FFF8.voices[i].data[j] = 0;
        }
    }
    D_004A4840 = 0;
    D_004A4844 = 0;
}
#endif
