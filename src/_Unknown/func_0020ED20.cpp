#include "common.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_0020ED20", func_0020ED20);
#ifdef SKIP_ASM
extern int D_004A2750; // set while the unnamed rider table below is in use
extern int D_004A2760;
struct tUnknownRiderEntry {
    /* 0x00 */ int Unknown00;
    char Unknown04[0x14];
};
extern tUnknownRiderEntry D_004C8BC8[];
extern "C" void func_00210618(int index);

// Clears the table of entries for the riders in the AI and the flag that says it is in use (unnamed).
extern "C" void func_0020ED20()
{
    if (D_004A2750) {
        cAI* ai = SSXApp->Game->AI;
        for (int i = 0; i < ai->NumberOfRidersAllocated; i++) {
            func_00210618(i);
            D_004C8BC8[i].Unknown00 = 0;
        }
        D_004A2760 = 0;
    }
}
#endif
