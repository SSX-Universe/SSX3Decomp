#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setStatic", setStatic__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setStatic(bool isStatic)
{
    mAttr.mStatic = isStatic != 0;
}
#endif
