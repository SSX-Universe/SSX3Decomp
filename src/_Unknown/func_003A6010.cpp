#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6010", setKnobObject__12cUIScrollBarP8cUIThing);
#ifdef SKIP_ASM
void cUIScrollBar::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}
#endif
