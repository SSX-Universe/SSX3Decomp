#include "common.h"
#include "ui/uiengine.h"

INCLUDE_ASM("_Unknown/func_001DCC40", __Q218cUILocaleInterface11tAttrLocale);
#ifdef SKIP_ASM
cUILocaleInterface::tAttrLocale::tAttrLocale()
{
    mFlags &= ~0x1F; // clears the five option bits
}
#endif
