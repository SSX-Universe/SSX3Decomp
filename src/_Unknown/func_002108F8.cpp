#include "common.h"

INCLUDE_ASM("_Unknown/func_002108F8", resetRadarRiders__Fv);
#ifdef SKIP_ASM
struct tUnknown2108F8Entry {
    // Inline in the original (devvy: Reset); the inlining gives retail's separate loop pointer.
    void Reset()
    {
        Unknown00 = 1;
        Unknown04 = 0;
        Unknown08 = 0;
        Unknown0C = 0;
        Unknown10 = 0;
        Unknown14 = 0;
    }
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
};

extern tUnknown2108F8Entry gRadarRiderInfo[6];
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
