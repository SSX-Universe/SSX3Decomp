#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetExtVecs);
#ifdef SKIP_ASM
extern int gSPCH_ExtVecs[];

void* SPCH_GetExtVecs(void) {
    return gSPCH_ExtVecs;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetSampleDataRate);
#ifdef SKIP_ASM
int SPCH_GetSampleDataRate(int width, int height, unsigned int mode) {
    int size = (width * height) / 8;

    switch (mode) {
    case 0:
        break;
    case 1:
        size = size / 10;
        break;
    case 2:
        size = size * 2 / 7;
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Deinit);
#ifdef SKIP_ASM

void SPCH_Deinit(void) {
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gSPCH_Initialized = 0;
        gCallbacks[0] = 0;
        gCallbacks[1] = 0;
        gCallbacks[2] = 0;
        iSPCH_DisposeBanks();
        iSPCH_InitEventDat();
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Init);
#ifdef SKIP_ASM

extern int gFilterSetting[];

int SPCH_Init(int a, int b, int c) {
    int i;
    long j;

    gCallbacks[0] = a;
    gDataRate = c;
    gCallbacks[1] = 0;
    gCallbacks[2] = 0;
    gSPCH_ExtVecs[0] = 0;
    gSPCH_ExtVecs[1] = 0;
    gSPCH_ExtVecs[2] = 0;
    gSPCH_AddEvent = SPCH_AddEventV;
    gGameNum = b;
    iSPCH_InitRandom(b);
    iSPCH_InitSentenceChoice();
    SPCH_SetPreLoadTicks(0);
    for (i = 7; i >= 0; i--) {
        gFilterSetting[i] = 0;
    }
    iSPCH_InitEventDat();
    for (j = 0; j < 8; j++) {
        gVoxInGame[(int)j].id = 0xFFFF;
        gVoxInGame[(int)j].value = 0;
    }
    iSPCH_InitBanks();
    iSPCH_InitEventQueue();
    gSPCH_Initialized = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitRuleCallbacks);
#ifdef SKIP_ASM

void SPCH_InitRuleCallbacks(int a, int b) {
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks[1] = a;
        gCallbacks[2] = b;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitReparmCallback);
#ifdef SKIP_ASM

void SPCH_InitReparmCallback(int a) {
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        D_0044FFA0[0] = a;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitEventRuleCallback);
#ifdef SKIP_ASM

void SPCH_InitEventRuleCallback(int a) {
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        D_0044FF9C[0] = a;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM

void iSPCH_InitInGame(void) {
    long i;

    for (i = 0; i < 8; i++) {
        gVoxInGame[(int)i].id = 0xFFFF;
        gVoxInGame[(int)i].value = 0;
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gCallbacks[] = {0, 0, 0};
int D_0044FF9C[] = {0};
int D_0044FFA0[] = {0, 0};
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gSPCH_ExtVecs[] = {0, 0};
#endif
