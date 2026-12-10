#include "common.h"

INCLUDE_ASM("_Unknown/func_00210608", unloadRadarCourse__FPc);
#ifdef SKIP_ASM
extern int D_004A2750;
extern int D_004A2754;
extern int D_004A2758;

// Clears three small-data words next to the one func_0021CB90 sets; the argument is unused.
void unloadRadarCourse(char*)
{
    D_004A2750 = 0;
    D_004A2754 = 0;
    D_004A2758 = 0;
}
#endif
