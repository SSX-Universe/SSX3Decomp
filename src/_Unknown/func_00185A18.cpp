#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_00185A18", __17cFEOptionsCreditsP9cUIEngine);
#ifdef SKIP_ASM
cFEOptionsCredits::cFEOptionsCredits(cUIEngine* engine) : cFEState(engine)
{
    mScrollPos = -100;
    mScrollSpeed = 1;
    setHashName(0x24);
    Unknown58 = 0;
    Unknown5C = 0;
    Unknown48 = 0;
}
#endif
