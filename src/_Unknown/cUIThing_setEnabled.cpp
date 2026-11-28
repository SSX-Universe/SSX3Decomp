#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setEnabled", setEnabled__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setEnabled(bool enabled)
{
    mAttr.mEnabled = enabled != 0;
}
#endif
