#include "common.h"
#include "ui/uitextscroll.h"
#include "bx/memman.h"
#include "ustr.h"
#include <string.h>

INCLUDE_ASM("ui/uitextscroll", clearBuffer__13cUITextScroll);
#ifdef SKIP_ASM
// Frees every line and the line table.
void cUITextScroll::clearBuffer()
{
    if (mpLineOffset) {
        for (unsigned short i = 0; i < mLineSize; i++) {
            delete[] mpLineOffset[i];
        }
        delete[] mpLineOffset;
        mpLineOffset = 0;
    }
    mLinesOffset = 0;
    mLineSize = 0;
}
#endif

INCLUDE_ASM("ui/uitextscroll", allocLine__13cUITextScroll);
#ifdef SKIP_ASM
// Grows the line table by one and returns the new line's index.
unsigned short cUITextScroll::allocLine()
{
    unsigned short line = mLineSize;
    mLineSize++;
    unsigned short** lines = new ("UITEXTSCBUF", 0x100, 0) unsigned short*[mLineSize];
    if (mpLineOffset) {
        memcpy(lines, mpLineOffset, line * sizeof(unsigned short*));
        lines[line] = 0;
        delete[] mpLineOffset;
    }
    mpLineOffset = lines;
    return line;
}
#endif

INCLUDE_ASM("ui/uitextscroll", func_003A19F8);

INCLUDE_ASM("ui/uitextscroll", addUnicodeString__13cUITextScrollPCUs);
#ifdef SKIP_ASM
// Appends a copy of text as a new line.
void cUITextScroll::addUnicodeString(const unsigned short* text)
{
    int line = allocLine();
    unsigned short* copy = new ("UITXTSCRSTR", 0x100, 0) unsigned short[USTR_length(text) + 1];
    USTR_copy(copy, text);
    mpLineOffset[line] = copy;
}
#endif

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

