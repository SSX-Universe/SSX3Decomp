#include "common.h"
#include "ui/uiprogress.h"

INCLUDE_ASM("_Unknown/func_003A6120", __11cUIProgressP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIProgress::cUIProgress(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mpObjBackground = 0;
    mpObjKnob = 0;
    mValue = 0;
    mNumValues = 0;
    mBackWidth = 0;
}
#endif
