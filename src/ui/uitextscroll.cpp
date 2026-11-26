#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("ui/uitextscroll", clearBuffer__13cUITextScroll);

INCLUDE_ASM("ui/uitextscroll", allocLine__13cUITextScroll);

INCLUDE_ASM("ui/uitextscroll", func_003A19F8);

INCLUDE_ASM("ui/uitextscroll", cUITextScroll_addUnicodeString);

INCLUDE_ASM("ui/uitextscroll", func_003A1C80);

INCLUDE_ASM("ui/uitextscroll", setUnicodeStringWrap__13cUITextScrollPCUs);
#ifdef SKIP_ASM
// Replaces the whole buffer with the wrapped text.
void cUITextScroll::setUnicodeStringWrap(const unsigned short* text)
{
    clearBuffer();
    addUnicodeStringWrap(text);
}
#endif

INCLUDE_ASM("ui/uitextscroll", addUnicodeStringWrap__13cUITextScrollPCUs);

INCLUDE_ASM("ui/uitextscroll", addUnicodeStringByID__13cUITextScrollUi);
#ifdef SKIP_ASM
void cUITextScroll::addUnicodeStringByID(unsigned int stringID)
{
    mStringID = stringID;
    cUILocaleInterface* locale = getScreen()->getEngine()->getLocaleInterface();
    if (locale) {
        const unsigned short* text = locale->getStringByHash(mStringID);
        if (text) {
            addUnicodeStringWrap(text);
        }
        setCached(true);
    }
}
#endif

INCLUDE_ASM("ui/uitextscroll", func_003A1F90);

INCLUDE_RODATA("ui/uitextscroll", D_004940A8);

INCLUDE_RODATA("ui/uitextscroll", D_004940B8);

