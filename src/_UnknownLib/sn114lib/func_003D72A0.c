#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D72A0", func_003D72A0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

unsigned int func_003DB9A0(void);
void func_003D7C38(unsigned int index);

int func_003D72A0(unsigned int level, int slot, int flag) {
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active == 0) {
            result = i;
            goto end;
        }
    }
    if (flag) {
        skip = D_0044FFF8.b[slot];
    }
    now = func_003DB9A0();
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int t = D_0044FFF8.voices[i].sound->timeout;
            if (t != 0 && t < now - D_0044FFF8.voices[i].age && skip != i) {
                func_003D7C38(i);
                result = i;
                goto end;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_0044FFF8.voices[i].sound->level;
            vs = D_0044FFF8.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_0044FFF8.voices[i].active = 0;
                result = i;
                D_0044FFF8.counts[vs]--;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif
