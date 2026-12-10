#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBEC8", func_003CBEC8);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    void (*Callback)(void* self); // the effect's shutdown hook
} tUnknownEffect;

extern int D_0044E898;
extern int D_00515D54;
extern char* D_00515D40;
extern tUnknownEffect** D_00515D44;
extern void** D_00515D48;
extern void* D_005175F8;
extern void* D_005175FC;
extern void* D_00515D4C;
extern void* D_00515D50;
extern char D_00515D80[];

int SNDI_getb__FPvi(void* data, int size);
void SNDMEMI_free__FPv(void* ptr);
void* memset(void* dest, int value, int size);

// Shuts the sound effects down: runs and frees every effect's record, the tables and the working memory, and clears
// the state (the init flag last).
void func_003CBEC8(void)
{
    int count;
    int i;

    if (D_0044E898 == 0) {
        return;
    }
    count = SNDI_getb__FPvi(D_00515D40 + (D_00515D54 * 4 + 4), 4);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            if (D_00515D44[i]->Callback != 0) {
                D_00515D44[i]->Callback(D_00515D44[i]);
                D_00515D44[i]->Callback = 0;
            }
            if (D_00515D44[i] != 0) {
                SNDMEMI_free__FPv(D_00515D44[i]);
                D_00515D44[i] = 0;
            }
        }
    }
    if (D_00515D44 != 0) {
        SNDMEMI_free__FPv(D_00515D44);
        D_00515D44 = 0;
    }
    for (i = 0; i < 6; i++) {
        if (D_00515D48[i] != 0) {
            D_00515D48[i] = 0;
        }
    }
    if (D_00515D48 != 0) {
        SNDMEMI_free__FPv(D_00515D48);
        D_00515D48 = 0;
    }
    D_005175FC = 0;
    D_00515D4C = 0;
    D_005175F8 = 0;
    D_00515D50 = 0;
    D_0044E898 = 0;
    memset(D_00515D80, 0, 0x800);
}
#endif
