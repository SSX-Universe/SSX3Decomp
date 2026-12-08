#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6020", setDownArrow__12cUIScrollBarP8cUIThing);
#ifdef SKIP_ASM
void cUIScrollBar::setDownArrow(cUIThing* object)
{
    mpDownArrow = object;
}
#endif
