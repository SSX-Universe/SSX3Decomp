#include "common.h"
#include "ui/uiprogress.h"

INCLUDE_ASM("_Unknown/func_003A6178", setKnobObject__11cUIProgressP8cUIThing);
#ifdef SKIP_ASM
void cUIProgress::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}
#endif
