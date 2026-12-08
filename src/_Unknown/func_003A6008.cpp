#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6008", setBackgroundObject__12cUIScrollBarP8cUIThing);
#ifdef SKIP_ASM
void cUIScrollBar::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}
#endif
