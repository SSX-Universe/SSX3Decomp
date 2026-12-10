#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/func_003A5D60", __7cUIText);
#ifdef SKIP_ASM
// A cUIText built with no screen or parent (for the derived classes whose constructors aren't declared yet): the
// base class constructor with (0, 0) and the attribute byte's constructor; the colours and strings stay unset.
cUIText::cUIText() : cUIThing(0, 0)
{
}
#endif
