#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/func_001D9D48", __20cFEStateNetHelpPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetHelpPopup::cFEStateNetHelpPopup(cUIEngine* engine, cUIState* parentState)
    : cUIState(engine, parentState)
{
    mHashName = 0x4C;
    miReleasedCount = 0;
    mbReferEventsToParent = 0;
    clear();
}
#endif
