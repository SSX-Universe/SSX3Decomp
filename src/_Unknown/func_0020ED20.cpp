#include "common.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_0020ED20", updateRadarRiders__Fv);
#ifdef SKIP_ASM
extern int gpRadarCourse; // set while the unnamed rider table below is in use
extern int gRadarRidersReset;
struct tUnknownRiderEntry {
    /* 0x00 */ int Unknown00;
    char Unknown04[0x14];
};
extern tUnknownRiderEntry gRadarRiderInfo[];
void updateRadarRider(int index);

// Clears the table of entries for the riders in the AI and the flag that says it is in use (unnamed).
void updateRadarRiders()
{
    if (gpRadarCourse) {
        cAI* ai = SSXApp->Game->AI;
        for (int i = 0; i < ai->NumberOfRidersAllocated; i++) {
            updateRadarRider(i);
            gRadarRiderInfo[i].Unknown00 = 0;
        }
        gRadarRidersReset = 0;
    }
}
#endif
