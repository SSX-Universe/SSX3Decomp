#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_getSize", getSize__8cUIThingR8t3Vector);
#ifdef SKIP_ASM
void cUIThing::getSize(t3Vector& size)
{
    size = mSize;
}
#endif
