// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEStateRewardGallery.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festaterewards.h"
#endif
#include "fe/festaterewards.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1DFFD0", __21cFEStatePreviewReward);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isRewardHorizontal__21cFEStatePreviewReward);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isRewardVertical__21cFEStatePreviewReward);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isRewardSquare__21cFEStatePreviewReward);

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

INCLUDE_ASM("inline/festaterewards_1DFFD0", setInterruptible__19cFEStateVideoPlayerb);

INCLUDE_ASM("inline/festaterewards_1DFFD0", setFullScreen__19cFEStateVideoPlayerb);

INCLUDE_ASM("inline/festaterewards_1DFFD0", setSound__19cFEStateVideoPlayerb);

INCLUDE_ASM("inline/festaterewards_1DFFD0", setOptions__19cFEStateVideoPlayerP17tMoviePlayOptions);

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1DFFD0", __20cFEStateMountainRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isPeakPassLoaded__20cFEStateMountainRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", hidePass__20cFEStateMountainRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isPassVisible__20cFEStateMountainRoom);

INCLUDE_ASM("inline/festaterewards_1DFFD0", isPassFrontVisible__20cFEStateMountainRoom);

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
