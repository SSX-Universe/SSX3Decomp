#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchrslv", iSPCH_BindData);
#ifdef SKIP_ASM

void SPCH_GetEventDatInfo(VoxDat* bank, int* b8, int* b9);

/* SPCH_ClearMatchParmSettings, inlined. */
static __inline__ void UnkBank_setFlags(unsigned long key) {
    int i;

    for (i = 0; i < 8; i++) {
        VoxDat* bank = D_0044FFB8[i].bank;
        if (bank != 0 && (unsigned int)D_0044FFB8[i].value == key) {
            unsigned char* flags = (unsigned char*)bank + (((bank->count * 2 + 3) & 0xFFFFFFFC) + 0x18);
            int j;
            for (j = 0; j < D_0044FFB8[i].bank->b12; j++) {
                flags[j] = 0xFF;
            }
        }
    }
}

int iSPCH_BindData(VoxDat* bank, unsigned int key) {
    int b8;
    int b9;
    int i;
    int ok = 0;

    if (*(unsigned short*)bank == 0xC03) { /* bank format id */
        SPCH_GetEventDatInfo(bank, &b8, &b9);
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

INCLUDE_ASM("lib/spch/spchrslv", SPCH_ClearMatchParmSettings);
#ifdef SKIP_ASM

void SPCH_ClearMatchParmSettings(unsigned long key) {
    int i;

    for (i = 0; i < 8; i++) {
        VoxDat* bank = D_0044FFB8[i].bank;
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

INCLUDE_ASM("lib/spch/spchrslv", SPCH_AddEventDB);
#ifdef SKIP_ASM

int SPCH_AddEventDB(int a, unsigned int b) {
    int result = 0;

    if (b < 8) {
        result = iSPCH_BindData((VoxDat*)a, b);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_RemoveEventDB);
#ifdef SKIP_ASM

int SPCH_RemoveEventDB(int key, int value) {
    int i;

    if (key == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if ((int)D_0044FFB8[i].bank == key && D_0044FFB8[i].value == value) {
            D_0044FFB8[i].bank = 0;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_ResolveData);
#ifdef SKIP_ASM

int SPCH_ResolveData(int a) {
    return iSPCH_BindData((VoxDat*)a, 0);
}
#endif
