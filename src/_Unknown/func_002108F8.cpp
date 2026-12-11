#include "common.h"
#include "fe/radarriderinfo.h"

INCLUDE_ASM("_Unknown/func_002108F8", resetRadarRiders__Fv);
#ifdef SKIP_ASM
extern tRadarRiderInfo gRadarRiderInfo[6];
extern int gRadarRidersReset;

// Resets six 0x18-byte entries (first word 1, the rest 0) and sets the flag gRadarRidersReset (devvy: the radar's
// riders-reset flag).
void resetRadarRiders()
{
    int i;
    for (i = 0; i < 6; i++) {
        gRadarRiderInfo[i].Reset();
    }
    gRadarRidersReset = 1;
}
#endif
