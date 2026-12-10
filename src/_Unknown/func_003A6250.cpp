#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A6250", __13cUITextScroll);
#ifdef SKIP_ASM
// A cUITextScroll built with no screen or parent: the base class constructor with (0, 0), the attribute byte's
// constructor and the line list's.
cUITextScroll::cUITextScroll() : cUIThing(0, 0)
{
}
#endif
