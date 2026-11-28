#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_isCached", isCached__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isCached() const
{
    return mAttr.mCached;
}
#endif
