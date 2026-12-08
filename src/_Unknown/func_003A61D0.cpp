#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("_Unknown/func_003A61D0", __9cUISliderP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUISlider::cUISlider(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mValue = 0;
    mNumValues = 0;
    mStartPixel = 0;
    mBackWidth = 0;
    mpObjBackground = 0;
    mpObjKnob = 0;
}
#endif
