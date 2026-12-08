#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6028", setHideOnEmpty__12cUIScrollBarP8cUIThing);
#ifdef SKIP_ASM
void cUIScrollBar::setHideOnEmpty(cUIThing* object)
{
    mpHideOnEmpty = object;
}
#endif
