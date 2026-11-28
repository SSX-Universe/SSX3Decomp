#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setActive", setActive__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setActive(bool active)
{
    mAttr.mActive = active != 0;
}
#endif
