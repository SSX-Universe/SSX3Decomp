#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6618", func_003D6618);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6618(unsigned long key) {
    int i;

    for (i = 0; i < 8; i++) {
        UnkBank* bank = D_0044FFB8[i].bank;
        if (bank != 0 && (unsigned int)D_0044FFB8[i].value == key) {
            unsigned char* flags = (unsigned char*)bank + (((bank->count * 2 + 3) & 0xFFFFFFFC) + 0x18);
            int j;
            for (j = 0; j < D_0044FFB8[i].bank->b12; j++) {
                flags[j] = 0xFF;
            }
        }
    }
}
#endif
