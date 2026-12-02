#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "fe/festatetransition.h"

INCLUDE_ASM("_Unknown/cFEStateTransition_onScreenEvent", onScreenEvent__18cFEStateTransitionP9cUIScreenUi);
#ifdef SKIP_ASM
// The screen's "end" event hides the state and the screen, and "start" shows them.
bool cFEStateTransition::onScreenEvent(cUIScreen* screen, unsigned int event)
{
    unsigned int end = GetHashValue32("end");
    unsigned int start = GetHashValue32("start");
    if (event == end) {
        mAttrState.mVisible = false;
        screen->mRootGroup.mAttr.mVisible = false;
    } else if (event == start) {
        mAttrState.mVisible = true;
        screen->mRootGroup.mAttr.mVisible = true;
    }
    return false;
}
#endif
