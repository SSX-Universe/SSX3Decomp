#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_001863E8", onInputBegin__17cFEOptionsCreditsP8cUIInput);
#ifdef SKIP_ASM
bool cFEOptionsCredits::onInputBegin(cUIInput* input)
{
    if (input->isUp()) {
        if (mScrollSpeed >= -7) {
            mScrollSpeed--;
        }
        return true;
    }
    if (input->isDown()) {
        if (mScrollSpeed < 8) {
            mScrollSpeed++;
        }
        return true;
    }
    return false;
}
#endif
