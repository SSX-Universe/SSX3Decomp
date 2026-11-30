#include "common.h"
#include "ui/uitextscroll.h"
#include "bx/memman.h"
#include "render/font.h"
#include "ustr.h"
#include "ui/uiinput.h"
#include <string.h>

INCLUDE_ASM("ui/uitextscroll", getFont__13cUITextScroll);
#ifdef SKIP_ASM
cFont* cUITextScroll::getFont()
{
    cUIEngine* engine = getScreen()->getEngine();
    if (engine) {
        return engine->getFontInterface()->getFont(mAttrTextScroll.mFont);
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uitextscroll", setInputMap__13cUITextScrollc);
#ifdef SKIP_ASM
void cUITextScroll::setInputMap(char map)
{
    if (map == 0) {
        mInputMap[0] = 0;
        mInputMap[1] = 1;
        mInputMap[2] = 2;
        mInputMap[3] = 3;
    } else {
        mInputMap[0] = 4;
        mInputMap[1] = 5;
        mInputMap[2] = 6;
        mInputMap[3] = 7;
    }
}
#endif

INCLUDE_ASM("ui/uitextscroll", updateLocale__13cUITextScroll);
#ifdef SKIP_ASM
void cUITextScroll::updateLocale()
{
    if (mStringID == 0) {
        return;
    }
    cUILocaleInterface* locale = getScreen()->getEngine()->getLocaleInterface();
    if (locale) {
        const unsigned short* text = locale->getStringByHash(mStringID);
        if (text) {
            setUnicodeStringWrap(text);
        }
        setCached(true);
    }
}
#endif

INCLUDE_ASM("ui/uitextscroll", onInput__13cUITextScrollPC8cUIInput);
#ifdef SKIP_ASM
// In chat window mode the keys move the selected line and the view follows it; otherwise they scroll the view.
bool cUITextScroll::onInput(const cUIInput* input)
{
    cFont* font = getFont();
    if (!font) {
        return false;
    }
    signed char visibleLines = static_cast<int>(mSize.y / (mScale.y * font->getMaxCharHeight() + 3.0f));
    if (isChatWindowMode()) {
        if (input->getState(mInputMap[0])) {
            if (mSelectedIndex) {
                mSelectedIndex--;
            }
            return true;
        } else if (input->getState(mInputMap[1])) {
            if (mSelectedIndex < mLineSize - 1) {
                mSelectedIndex++;
            }
            return true;
        } else {
            short line = mSelectedIndex - mLinesOffset;
            if (line < 0) {
                mLinesOffset = mSelectedIndex;
            } else if (line >= visibleLines) {
                mLinesOffset = mSelectedIndex - visibleLines + 1;
            }
        }
    } else {
        if (input->getState(mInputMap[0])) {
            if (mLinesOffset) {
                mLinesOffset--;
            }
            return true;
        } else if (input->getState(mInputMap[1])) {
            if (mLinesOffset < mLineSize - visibleLines) {
                mLinesOffset++;
            }
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uitextscroll", render2D__13cUITextScrollff);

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

INCLUDE_ASM("ui/uitextscroll", func_003A19F8__13cUITextScrollPCc);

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
#ifdef SKIP_ASM
// Appends text as lines that fit the widget's width, broken at spaces. Two backslashes also end a line.
void cUITextScroll::addUnicodeStringWrap(const unsigned short* string)
{
    setCached(true);
    cFont* font = getFont();
    if (font) {
        int length = USTR_length(string);
        int lastSpace = -1;
        int i = 0;
        float width = 0.0f;
        unsigned short* text = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        int start = 0;
        USTR_copy(text, string);
        while (i < length) {
            if (text[i] == '\\' && text[i + 1] == '\\') {
                text[i] = 0;
                i += 2;
                addUnicodeString(text + start);
                lastSpace = -1;
                width = 0.0f;
                start = i;
            } else {
                width += font->charAdvance(text[i]) * mScale.x;
                if (text[i] == ' ') {
                    lastSpace = i;
                }
                if (mSize.x < width) {
                    if (lastSpace < 0) {
                        lastSpace = i - 1;
                    }
                    if (lastSpace > 0) {
                        text[lastSpace] = 0;
                        i = lastSpace;
                        width = 0.0f;
                        addUnicodeString(text + start);
                        lastSpace = -1;
                        start = i + 1;
                    }
                }
                i++;
            }
        }
        if (start != i) {
            addUnicodeString(text + start);
        }
        delete[] text;
    }
}
#endif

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

INCLUDE_ASM("ui/uitextscroll", func_003A1F90__13cUITextScrolli);

INCLUDE_RODATA("ui/uitextscroll", D_004940A8);

INCLUDE_RODATA("ui/uitextscroll", D_004940B8);

