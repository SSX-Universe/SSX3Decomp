#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4918", SNDDRV_transferdone);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    char Unknown4[0xC];
} tUnknown0050AD00Entry;

typedef struct {
    char Unknown000[0xCC0];
    volatile unsigned char UnknownCC0;
    char UnknownCC1;
    volatile char UnknownCC2;
    char UnknownCC3[5];
    tUnknown0050AD00Entry UnknownCC8[0x1C];
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;
void SNDDRV_kicktransfers(int value);

void SNDDRV_transferdone(int id)
{
    int i;
    for (i = 0; i < 0x1C; i++) {
        if (SndDrvPs2.UnknownCC8[i].Unknown0 == id) {
            SndDrvPs2.UnknownCC2 = 0;
            SndDrvPs2.UnknownCC0--;
            SndDrvPs2.UnknownCC8[i].Unknown0 = 0;
            SNDDRV_kicktransfers(1);
            return;
        }
    }
}
#endif
