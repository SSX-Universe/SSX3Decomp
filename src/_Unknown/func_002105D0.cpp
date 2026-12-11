#include "common.h"

INCLUDE_ASM("_Unknown/func_002105D0", loadRadarCourse__FPc);
#ifdef SKIP_ASM
extern char* gpRadarCourse;
extern char* gpRadarSegments;
extern char* gpRadarMarkers;

void resetRadarRiders();

// Sets up three pointers into a loaded data block (the header's words 1 and 3 are offsets) and calls
// resetRadarRiders; unloadRadarCourse clears them.
void loadRadarCourse(char* data)
{
    char* second = data + ((int*)data)[1];
    char* third = data + ((int*)data)[3];
    gpRadarCourse = data;
    gpRadarSegments = second;
    gpRadarMarkers = third;
    resetRadarRiders();
}
#endif
