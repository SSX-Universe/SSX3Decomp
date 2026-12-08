// Out-of-line copies of the inlines in festatenetconfig.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEStateAuthDNASError.
#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("inline/festatenetconfig_1E0C90", onGainTransition__21cFEStateNetAccountMemb);
#ifdef SKIP_ASM
bool cFEStateNetAccountMem::onGainTransition(bool gained)
{
    return true;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0C90", onLoseTransition__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
bool cFEStateNetAccountMem::onLoseTransition() {
    return true;
}
#endif
