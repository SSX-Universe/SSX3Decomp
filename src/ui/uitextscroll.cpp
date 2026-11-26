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

INCLUDE_ASM("ui/uitextscroll", func_003A1F90);

INCLUDE_RODATA("ui/uitextscroll", D_004940A8);

INCLUDE_RODATA("ui/uitextscroll", D_004940B8);

