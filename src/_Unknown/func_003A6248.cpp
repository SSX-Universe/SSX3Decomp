#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("_Unknown/func_003A6248", setKnobObject__9cUISliderP8cUIThing);
#ifdef SKIP_ASM
void cUISlider::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}
#endif
