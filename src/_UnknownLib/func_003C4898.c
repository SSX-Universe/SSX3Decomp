#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4898", SNDDRV_waittransfer);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    char Unknown4[0xC];
} tUnknown0050AD00Entry;

typedef struct {
    char Unknown000[0xCC0];
    volatile signed char Unknown0CC0;
    char Unknown0CC1[3];
    unsigned int Unknown0CC4;
    tUnknown0050AD00Entry Unknown0CC8[28];
} tUnknown0050AD00;

typedef struct {
    char Unknown000[0x180];
    unsigned int Unknown180;
} tUnknown0050A8E8;

extern tUnknown0050AD00 SndDrvPs2;
extern tUnknown0050A8E8 sndgs;
void SNDDRV_startnexttransfer(int arg);

int SNDDRV_waittransfer(int id)
{
    if (SndDrvPs2.Unknown0CC0 > 0) {
        int i;
        for (i = 0; i < 28; i++) {
            if (SndDrvPs2.Unknown0CC8[i].Unknown0 == id) {
                if (SndDrvPs2.Unknown0CC4 + 500 < sndgs.Unknown180) {
                    SNDDRV_startnexttransfer(0);
                }
                return 0;
            }
        }
    }
    return 1;
}
#endif
