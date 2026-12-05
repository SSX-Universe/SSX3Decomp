#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7B98", func_003D7B98);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D69A8(void);

void func_003D7B98(void) {
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active) {
            D_0044FFF8.voices[i].active = 0;
            D_0044FFF8.counts[D_0044FFF8.voices[i].slot]--;
        }
    }
    for (i = 0; i < 8; i++) {
        D_0044FFF8.b[i] = -1;
        D_0044FFF8.a[i] = -1;
        if (D_0044FFF8.counts[i] != 0) {
            D_0044FFF8.counts[i] = 0;
        }
    }
    func_003D69A8();
}
#endif
