// Out-of-line copies of the inlines in radarriderinfo.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/messagecenter_21CAE0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "radarriderinfo.h"
#endif
#include "fe/radarriderinfo.h"

INCLUDE_ASM("inline/radarriderinfo_21CB70", Reset__15tRadarRiderInfo);

INCLUDE_ASM("inline/radarriderinfo_21CB70", setHUDTrackerShown__Fi);
#ifdef SKIP_ASM
// Stores its argument in an unnamed small-data word; isHUDTrackerShown reads it back. Neither has a caller in
// retail. The word is not cOVStateManager::mStatus (that one is at gp-0x9F4).
extern int gHUDTrackerShown;

void setHUDTrackerShown(int value)
{
    gHUDTrackerShown = value;
}
#endif

// Unnamed (see docs/unnamed_symbols.md): only this getter and the setter before it (setHUDTrackerShown) use it.
extern int gHUDTrackerShown;

INCLUDE_ASM("inline/radarriderinfo_21CB70", isHUDTrackerShown__Fv);
#ifdef SKIP_ASM
int isHUDTrackerShown()
{
    return gHUDTrackerShown;
}
#endif
