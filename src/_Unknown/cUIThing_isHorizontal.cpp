#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_isHorizontal", isHorizontal__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isHorizontal() const
{
    return !mAttr.mOrientation;
}
#endif
