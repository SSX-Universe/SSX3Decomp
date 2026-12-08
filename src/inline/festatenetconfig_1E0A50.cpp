// Out-of-line copies of the inlines in festatenetconfig.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E0A08.
#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("inline/festatenetconfig_1E0A50", _$_30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::~cFEStateChallengeReceivedPopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0A50", onLoseTransition__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
bool cFEStateChallengeReceivedPopup::onLoseTransition()
{
    return true;
}
#endif
