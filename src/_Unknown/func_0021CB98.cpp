#include "common.h"

// Unnamed (see docs/unnamed_symbols.md): only this getter and the setter before it (setHUDTrackerShown) use it.
extern int gHUDTrackerShown;

INCLUDE_ASM("_Unknown/func_0021CB98", isHUDTrackerShown__Fv);
#ifdef SKIP_ASM
int isHUDTrackerShown()
{
    return gHUDTrackerShown;
}
#endif
