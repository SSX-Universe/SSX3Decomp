#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/func_001D9E20", handleEvent__20cFEStateNetHelpPopupiPv);
#ifdef SKIP_ASM
// Passes events on to the parent state when mbReferEventsToParent is set.
int cFEStateNetHelpPopup::handleEvent(int event, void* data)
{
    if (mbReferEventsToParent) {
        if (mpParentState) {
            return mpParentState->handleEvent(event, data);
        }
    }
    return 0;
}
#endif
