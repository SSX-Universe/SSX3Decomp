// Out-of-line copies of the inlines in rideranim.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/rideranim_144610.
#include "common.h"
#include "ai/rideranim.h"

INCLUDE_ASM("inline/rideranim_144630", __10cRiderAnim);
#ifdef SKIP_ASM
cRiderAnim::cRiderAnim()
{
    Rider = 0;
    FERider = 0;
}
#endif
