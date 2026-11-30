#include "common.h"
#include "ui/uislider.h"

INCLUDE_ASM("_Unknown/func_0039DFB0", setUIData__9cUISliderP13tUIBaseObject);
#ifdef SKIP_ASM
void cUISlider::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    mNumValues = 10;
    mBackWidth = 100;
}
#endif
