// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E0130.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festaterewards.h"
#endif
#include "fe/festaterewards.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1E0178", __16cFEStatePeakRoom);

INCLUDE_ASM("inline/festaterewards_1E0178", _$_16cFEStatePeakRoom);
#ifdef SKIP_ASM
cFEStatePeakRoom::~cFEStatePeakRoom()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1E0178", __18cFEStateTrophyRoom);

INCLUDE_ASM("inline/festaterewards_1E0178", _$_18cFEStateTrophyRoom);
#ifdef SKIP_ASM
cFEStateTrophyRoom::~cFEStateTrophyRoom()
{
    purgeTextures();
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1E0178", __19cFEStateRewardsRoom);

INCLUDE_ASM("inline/festaterewards_1E0178", _$_19cFEStateRewardsRoom);
#ifdef SKIP_ASM
cFEStateRewardsRoom::~cFEStateRewardsRoom()
{
}
#endif
