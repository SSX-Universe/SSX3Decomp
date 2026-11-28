#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_isActive", isActive__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isActive() const
{
    return mAttr.mActive;
}
#endif
