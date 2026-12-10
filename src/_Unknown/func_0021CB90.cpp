#include "common.h"

INCLUDE_ASM("_Unknown/func_0021CB90", func_0021CB90__Fi);
#ifdef SKIP_ASM
// Stores its argument in an unnamed small-data word; func_0021CB98 reads it back. Neither has a caller in
// retail. The word is not cOVStateManager::mStatus (that one is at gp-0x9F4).
extern int gHUDTrackerShown;

void func_0021CB90(int value)
{
    gHUDTrackerShown = value;
}
#endif
