#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7D58", func_003D7D58);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D7D58(int index) {
    unsigned int slot = D_0044FFF8.voices[index].slot;
    unsigned int age = D_0044FFF8.voices[index].age;
    unsigned int sub = D_0044FFF8.voices[index].sub;
    unsigned int vage;
    unsigned int vsub;
    int i;

    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!D_0044FFF8.voices[i].active || D_0044FFF8.voices[i].slot != slot || D_0044FFF8.voices[i].busy != 0) {
            continue;
        }
        vage = D_0044FFF8.voices[i].age;
        vsub = D_0044FFF8.voices[i].sub;
        if (vage < age || (vage == age && vsub < sub)) {
            if (!((D_0044FFF8.voices[i].sound->flags >> 2) & 1)) {
                func_003D7C38(i);
            }
        } else if (D_0044FFF8.voices[i].sound->priority == 100) {
            if (D_0044FFF8.voices[i].slot == slot) {
                D_0044FFF8.stolen = 1;
            }
        }
    }
}
#endif
