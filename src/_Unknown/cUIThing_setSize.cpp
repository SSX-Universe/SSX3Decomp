#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setSize", setSize__8cUIThingRC8t3Vector);
#ifdef SKIP_ASM
void cUIThing::setSize(const t3Vector& size)
{
    mSize = size;
}
#endif
