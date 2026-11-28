#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState_onMenuGainFocus", onMenuGainFocus__8cUIStateP8cUIGroup);
#ifdef SKIP_ASM
void cUIState::onMenuGainFocus(cUIGroup* group)
{
    group->setFocus(true);
}
#endif
