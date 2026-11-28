#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_isEnabled", isEnabled__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isEnabled() const
{
    return mAttr.mEnabled;
}
#endif
