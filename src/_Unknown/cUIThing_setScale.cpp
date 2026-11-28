#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setScale", setScale__8cUIThingRC8t3Vector);
#ifdef SKIP_ASM
void cUIThing::setScale(const t3Vector& scale)
{
    mScale = scale;
}
#endif
