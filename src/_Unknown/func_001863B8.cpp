#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_001863B8", onUpdate__17cFEOptionsCredits);
#ifdef SKIP_ASM
void cFEOptionsCredits::onUpdate()
{
    mScrollPos += mScrollSpeed;
    cUIState::onUpdate();
}
#endif
