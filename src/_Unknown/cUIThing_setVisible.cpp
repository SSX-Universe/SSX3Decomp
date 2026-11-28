#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setVisible", setVisible__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setVisible(bool visible)
{
    mAttr.mVisible = visible != 0;
}
#endif
