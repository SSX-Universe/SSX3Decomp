// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEStateRewardGallery.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festaterewards.h"
#endif
#include "fe/festaterewards.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1DFFD0", __21cFEStatePreviewReward);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0008);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0010);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0018);

INCLUDE_ASM("inline/festaterewards_1DFFD0", onGainTransition__19cFEStateVideoPlayerb);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onGainTransition(bool gained)
{
    return true;
}
#endif

INCLUDE_ASM("inline/festaterewards_1DFFD0", onLoseTransition__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0030);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0038);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0040);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0048);

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1DFFD0", __20cFEStateMountainRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E00D0);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E00E0);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0110);

INCLUDE_ASM("inline/festaterewards_1DFFD0", func_001E0130);

INCLUDE_ASM("inline/festaterewards_1DFFD0", __16cFEStatePeakRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", _$_16cFEStatePeakRoom);
#ifdef SKIP_ASM
cFEStatePeakRoom::~cFEStatePeakRoom()
{
}
#endif

INCLUDE_ASM("inline/festaterewards_1DFFD0", __18cFEStateTrophyRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", _$_18cFEStateTrophyRoom);
#ifdef SKIP_ASM
cFEStateTrophyRoom::~cFEStateTrophyRoom()
{
    purgeTextures();
}
#endif

INCLUDE_ASM("inline/festaterewards_1DFFD0", __19cFEStateRewardsRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", _$_19cFEStateRewardsRoom);
#ifdef SKIP_ASM
cFEStateRewardsRoom::~cFEStateRewardsRoom()
{
}
#endif
