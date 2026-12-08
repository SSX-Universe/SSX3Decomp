// Out-of-line copies of the inlines in ovstaterewardslist.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002220C0.
// The func_ ones each build the next state with no engine and state 0 (unnamed; constructors with no arguments?).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstaterewardslist.h"
#endif
#include "fe/ovstaterewardslist.h"

INCLUDE_ASM("inline/ovstaterewardslist_222100", func_00222100);

INCLUDE_ASM("inline/ovstaterewardslist_222100", __19cOVStateRewardsListP9cUIEngine12tOVStateEnum);

INCLUDE_ASM("inline/ovstaterewardslist_222100", _$_19cOVStateRewardsList);
#ifdef SKIP_ASM
cOVStateRewardsList::~cOVStateRewardsList()
{
}
#endif

INCLUDE_ASM("inline/ovstaterewardslist_222100", _$_16cOVState_REWARDS);
#ifdef SKIP_ASM
cOVState_REWARDS::~cOVState_REWARDS()
{
}
#endif
