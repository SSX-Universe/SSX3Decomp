#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setCached", setCached__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setCached(bool cached)
{
    mAttr.mCached = cached != 0;
}
#endif
