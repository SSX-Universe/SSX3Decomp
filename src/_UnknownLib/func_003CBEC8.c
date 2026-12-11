#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBEC8", SNDMIXI_freefx);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    void (*Callback)(void* self); // the effect's shutdown hook
} tUnknownEffect;

extern int sndfxinited;
extern int sndfxcount;
extern char* sndfxdesc;
extern tUnknownEffect** sndfxnodes;
extern void** sndfxoutputs;
extern void* sndfxbufa;
extern void* sndfxbufb;
extern void* sndfxwork;
extern void* sndfxtables;
extern char sndfxsend[];

int SNDI_getb__FPvi(void* data, int size);
void SNDMEMI_free__FPv(void* ptr);
void* memset(void* dest, int value, int size);

// Shuts the sound effects down: runs and frees every effect's record, the tables and the working memory, and clears
// the state (the init flag last).
void SNDMIXI_freefx(void)
{
    int count;
    int i;

    if (sndfxinited == 0) {
        return;
    }
    count = SNDI_getb__FPvi(sndfxdesc + (sndfxcount * 4 + 4), 4);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            if (sndfxnodes[i]->Callback != 0) {
                sndfxnodes[i]->Callback(sndfxnodes[i]);
                sndfxnodes[i]->Callback = 0;
            }
            if (sndfxnodes[i] != 0) {
                SNDMEMI_free__FPv(sndfxnodes[i]);
                sndfxnodes[i] = 0;
            }
        }
    }
    if (sndfxnodes != 0) {
        SNDMEMI_free__FPv(sndfxnodes);
        sndfxnodes = 0;
    }
    for (i = 0; i < 6; i++) {
        if (sndfxoutputs[i] != 0) {
            sndfxoutputs[i] = 0;
        }
    }
    if (sndfxoutputs != 0) {
        SNDMEMI_free__FPv(sndfxoutputs);
        sndfxoutputs = 0;
    }
    sndfxbufb = 0;
    sndfxwork = 0;
    sndfxbufa = 0;
    sndfxtables = 0;
    sndfxinited = 0;
    memset(sndfxsend, 0, 0x800);
}
#endif
