#include "common.h"

INCLUDE_ASM("_Unknown/func_00210608", unloadRadarCourse__FPc);
#ifdef SKIP_ASM
extern int gpRadarCourse;
extern int gpRadarSegments;
extern int gpRadarMarkers;

// Clears three small-data words next to the one setHUDTrackerShown sets; the argument is unused.
void unloadRadarCourse(char*)
{
    gpRadarCourse = 0;
    gpRadarSegments = 0;
    gpRadarMarkers = 0;
}
#endif
