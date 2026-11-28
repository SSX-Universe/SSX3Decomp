#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_getDrawLayer", getDrawLayer__C8cUIThing);
#ifdef SKIP_ASM
unsigned char cUIThing::getDrawLayer() const
{
    return mAttr.mLayer;
}
#endif
