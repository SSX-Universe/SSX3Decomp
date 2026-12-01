#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A63B8", setShadowColour__13cUITextScrollP5tARGB);
#ifdef SKIP_ASM
void cUITextScroll::setShadowColour(tARGB* colour)
{
    mShadowColour = *colour;
}
#endif
