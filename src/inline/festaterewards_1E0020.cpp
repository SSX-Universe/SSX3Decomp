// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E0018.
#include "common.h"
#include "fe/festaterewards.h"

INCLUDE_ASM("inline/festaterewards_1E0020", onGainTransition__19cFEStateVideoPlayerb);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onGainTransition(bool gained)
{
    return true;
}
#endif

INCLUDE_ASM("inline/festaterewards_1E0020", onLoseTransition__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onLoseTransition()
{
    return true;
}
#endif
