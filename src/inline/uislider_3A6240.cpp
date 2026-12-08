// Out-of-line copies of the inlines in uislider.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A6238.
#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("inline/uislider_3A6240", setBackgroundObject__9cUISliderP8cUIThing);
#ifdef SKIP_ASM
void cUISlider::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}
#endif

INCLUDE_ASM("inline/uislider_3A6240", setKnobObject__9cUISliderP8cUIThing);
#ifdef SKIP_ASM
void cUISlider::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}
#endif
