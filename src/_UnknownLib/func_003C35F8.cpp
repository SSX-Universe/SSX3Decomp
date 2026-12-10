#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C35F8", func_003C35F8);
#ifdef SKIP_ASM
extern short D_0050AB08[]; // platform settings (names unknown)
extern short D_0050AAF4[];
extern int D_00515B50;

extern "C" void func_003C3500(int value);
extern "C" void func_003C3450(int value);
extern "C" void func_003CC630(int a, int b);
extern "C" void func_003CC848(void);

// Applies the sound platform setting for one rendermode bit (8, 0x100 or 4), inside the critical section.
extern "C" void func_003C35F8(int rendermode)
{
    SNDSYS_entercritical();
    if (rendermode == 0x8) {
        func_003C3500(D_0050AB08[0]);
    } else if (rendermode == 0x100) {
        func_003C3450(D_0050AAF4[0]);
    } else if (rendermode == 0x4) {
        if (sndgs.fxbus0[0].Unknown00 != 1 || sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            if (sndgs.sso.set.routemaincpufxtoiopcpu == 0) {
                D_00515B50 = 0;
            }
            func_003CC848();
        } else {
            func_003CC630(sndgs.sso.set.outputrate, sndgs.fxbus0[0].Unknown04.Word);
        }
    }
    SNDSYS_leavecritical();
}
#endif
