// Out-of-line copies of the inlines in uislider.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uiprogress_3A6188.
#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("inline/uislider_3A6190", __9cUISlider);
#ifdef SKIP_ASM
cUISlider::cUISlider() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uislider_3A6190", __9cUISliderP9cUIScreenP8cUIThing);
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

INCLUDE_ASM("inline/uislider_3A6190", getType__9cUISlider);
#ifdef SKIP_ASM
char cUISlider::getType()
{
    return 0x16;
}
#endif
