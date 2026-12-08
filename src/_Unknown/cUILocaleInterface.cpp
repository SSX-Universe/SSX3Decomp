#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uiengine.h"
#endif
#include "ui/uiengine.h"

// An inline destructor (ui/uiengine.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cUILocaleInterface", _$_18cUILocaleInterface);

INCLUDE_ASM("_Unknown/cUILocaleInterface", setDisplayMode__18cUILocaleInterfacec);
#ifdef SKIP_ASM
// Mode 2 turns on the text character-count option.
void cUILocaleInterface::setDisplayMode(char mode)
{
    mDisplayMode = mode;
    setTextNumCharFlag(mode == 2);
}
#endif

INCLUDE_ASM("_Unknown/cUILocaleInterface", setLanguage__18cUILocaleInterfacec);
#ifdef SKIP_ASM
void cUILocaleInterface::setLanguage(char language)
{
    mLanguage = language;
}
#endif

INCLUDE_ASM("_Unknown/cUILocaleInterface", __Q218cUILocaleInterface11tAttrLocale);
#ifdef SKIP_ASM
cUILocaleInterface::tAttrLocale::tAttrLocale()
{
    mFlags &= ~0x1F; // clears the five option bits
}
#endif

INCLUDE_ASM("_Unknown/cUILocaleInterface", getStringByHash__18cUILocaleInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cUILocaleInterface::getStringByHash(unsigned int hash)
{
    return 0;
}
#endif
