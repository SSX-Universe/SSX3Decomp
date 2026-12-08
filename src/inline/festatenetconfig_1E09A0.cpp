// Out-of-line copies of the inlines in festatenetconfig.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E0950.
#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("inline/festatenetconfig_1E09A0", _$_22cFEStateChallengePopup);
#ifdef SKIP_ASM
cFEStateChallengePopup::~cFEStateChallengePopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E09A0", onLoseTransition__22cFEStateChallengePopup);
#ifdef SKIP_ASM
bool cFEStateChallengePopup::onLoseTransition()
{
    return true;
}
#endif
