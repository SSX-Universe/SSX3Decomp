#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A5FA0", __12cUIScrollBarP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIScrollBar::cUIScrollBar(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mpObjBackground = 0;
    mpObjKnob = 0;
    mpUpArrow = 0;
    mpDownArrow = 0;
    mpHideOnEmpty = 0;
    mUnknown88 = 0;
    mValue = 0;
    mNumValues = 0;
    mPage = 0;
    mszUpHighlight[0] = 0;
    mszDownHighlight[0] = 0;
}
#endif
