// Out-of-line copies of the inlines in radarriderinfo.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cOVState_MESSAGECENTER_21CAE0.
#include "common.h"
#include "fe/radarriderinfo.h"

INCLUDE_ASM("inline/radarriderinfo_21CB70", Reset__15tRadarRiderInfo);
#ifdef SKIP_ASM
void tRadarRiderInfo::Reset()
{
    Unknown00 = 1;
    Unknown04 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
}
#endif
