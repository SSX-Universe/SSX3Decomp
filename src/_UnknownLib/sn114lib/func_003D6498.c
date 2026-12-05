#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6498", func_003D6498);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003DA3A8(UnkBank* bank, int* b8, int* b9);

/* func_003D6618, inlined. */
static __inline__ void UnkBank_setFlags(unsigned long key) {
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

int func_003D6498(UnkBank* bank, unsigned int key) {
    int b8;
    int b9;
    int i;
    int ok = 0;

    if (*(unsigned short*)bank == 0xC03) { /* bank format id */
        func_003DA3A8(bank, &b8, &b9);
        for (i = 0; i < 8; i++) {
            if (D_0044FFB8[i].bank != 0 && D_0044FFB8[i].bank->b9 == b9 && D_0044FFB8[i].bank->b8 == b8) {
                goto end;
            }
        }
        for (i = 0; i < 8; i++) {
            if (D_0044FFB8[i].bank == 0) {
                D_0044FFB8[i].bank = bank;
                D_0044FFB8[i].value = key;
                ok = 1;
                break;
            }
        }
        UnkBank_setFlags(key);
    }
end:
    return ok;
}
#endif
