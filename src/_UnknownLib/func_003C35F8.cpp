#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C35F8", SNDDRV_initfx);
#ifdef SKIP_ASM
extern short D_0050AB08[]; // platform settings (names unknown)
extern short D_0050AAF4[];
extern int D_00515B50;

extern "C" void SNDDRV_reverbmode(int value);
extern "C" void SNDDRV_setupiopfx(int value);
extern "C" void MIX_startsoftwarefx(int a, int b);
extern "C" void MIX_stopsoftwarefx(void);

// Applies the sound platform setting for one rendermode bit (8, 0x100 or 4), inside the critical section.
extern "C" void SNDDRV_initfx(int rendermode)
{
    SNDSYS_entercritical();
    if (rendermode == 0x8) {
        SNDDRV_reverbmode(D_0050AB08[0]);
    } else if (rendermode == 0x100) {
        SNDDRV_setupiopfx(D_0050AAF4[0]);
    } else if (rendermode == 0x4) {
        if (sndgs.fxbus0[0].Unknown00 != 1 || sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            if (sndgs.sso.set.routemaincpufxtoiopcpu == 0) {
                D_00515B50 = 0;
            }
            MIX_stopsoftwarefx();
        } else {
            MIX_startsoftwarefx(sndgs.sso.set.outputrate, sndgs.fxbus0[0].Unknown04.Word);
        }
    }
    SNDSYS_leavecritical();
}
#endif
