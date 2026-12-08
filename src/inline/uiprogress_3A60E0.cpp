// Out-of-line copies of the inlines in uiprogress.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A60D8.
#include "common.h"
#include "ui/uiprogress.h"

INCLUDE_ASM("inline/uiprogress_3A60E0", __11cUIProgress);
#ifdef SKIP_ASM
cUIProgress::cUIProgress() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uiprogress_3A60E0", __11cUIProgressP9cUIScreenP8cUIThing);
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

INCLUDE_ASM("inline/uiprogress_3A60E0", getType__11cUIProgress);
#ifdef SKIP_ASM
char cUIProgress::getType()
{
    return 0x19;
}
#endif

INCLUDE_ASM("inline/uiprogress_3A60E0", setBackgroundObject__11cUIProgressP8cUIThing);
#ifdef SKIP_ASM
void cUIProgress::setBackgroundObject(cUIThing* object)
{
    mpObjBackground = object;
}
#endif

INCLUDE_ASM("inline/uiprogress_3A60E0", setKnobObject__11cUIProgressP8cUIThing);
#ifdef SKIP_ASM
void cUIProgress::setKnobObject(cUIThing* object)
{
    mpObjKnob = object;
}
#endif
