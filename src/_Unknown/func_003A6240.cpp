#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("_Unknown/func_003A6240", setBackgroundObject__9cUISliderP8cUIThing);
#ifdef SKIP_ASM
void cUISlider::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}
#endif
