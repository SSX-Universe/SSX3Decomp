#include "common.h"

INCLUDE_ASM("_Unknown/func_0021CB90", setHUDTrackerShown__Fi);
#ifdef SKIP_ASM
// Stores its argument in an unnamed small-data word; isHUDTrackerShown reads it back. Neither has a caller in
// retail. The word is not cOVStateManager::mStatus (that one is at gp-0x9F4).
extern int gHUDTrackerShown;

void setHUDTrackerShown(int value)
{
    gHUDTrackerShown = value;
}
#endif
