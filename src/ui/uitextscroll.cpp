#include "common.h"
#include "ui/uitextscroll.h"
#include "bx/memman.h"
#include "render/font.h"
#include "ustr.h"
#include "util/bxustr.h"
#include "ui/uiinput.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include <string.h>

#ifdef SKIP_ASM
// Retail inlines the attribute byte's constructor into the constructor below (and calls its out-of-line copy from
// the default constructor).
inline cUITextScroll::tAttrTextScroll::tAttrTextScroll()
{
    mMode = kTextScroll;
    mShadow = 0;
    mUnicode = 0;
    mStaticColour = 0;
}
#endif

INCLUDE_ASM("ui/uitextscroll", __13cUITextScrollP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUITextScroll::cUITextScroll(cUIScreen* pState, cUIThing* pParent) : cUIThing(pState, pParent)
{
    mpScrollBar = 0;
    mpLineOffset = 0;
    mStringID = 0;
    mSelectedIndex = 0;
    mLinesOffset = 0;
    mLineSize = 0;
    mPixelOffset = 0;
    setInputMap(0);
}
#endif

INCLUDE_ASM("ui/uitextscroll", setUIData__13cUITextScrollP13tUIBaseObject);
#ifdef SKIP_ASM
void cUITextScroll::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    tUITextScroll* scrollData = static_cast<tUITextScroll*>(pUIBase);
    mAttrTextScroll.mFont = scrollData->mFontID;
    setShadow(scrollData->mTextFlags & 1);
    if (scrollData->mStringID) {
        clearBuffer();
        addUnicodeStringByID(scrollData->mStringID);
    }
    if (hasShadow()) {
        tARGB colour;
        colour.A = scrollData->mSColour.a * (1.0f / 255.0f);
        colour.R = scrollData->mSColour.r * (1.0f / 255.0f);
        colour.G = scrollData->mSColour.g * (1.0f / 255.0f);
        colour.B = scrollData->mSColour.b * (1.0f / 255.0f);
        mShadowColour = colour;
    }
}
#endif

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
void cUITextScroll::setInputMap(char value)
{
    if (value == 0) {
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
bool cUITextScroll::onInput(const cUIInput* pInput)
{
    cFont* font = getFont();
    if (!font) {
        return false;
    }
    signed char visibleLines = static_cast<int>(mSize.Vector.Y / (mScale.Vector.Y * font->getMaxCharHeight() + 3.0f));
    if (isChatWindowMode()) {
        if (pInput->getState(mInputMap[0])) {
            if (mSelectedIndex) {
                mSelectedIndex--;
            }
            return true;
        } else if (pInput->getState(mInputMap[1])) {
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
        if (pInput->getState(mInputMap[0])) {
            if (mLinesOffset) {
                mLinesOffset--;
            }
            return true;
        } else if (pInput->getState(mInputMap[1])) {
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
#ifdef SKIP_ASM
// Draws as many lines as fit, from the line the view starts at, and updates the scroll bar.
void cUITextScroll::render2D(float x, float y)
{
    bool cached = mAttr.mCached; // cUIThing::isCached, which our header only declares
    if (!cached) {
        updateLocale();
    }
    cFont* font = getFont();
    if (!font) {
        return;
    }
    t2Vector scale(mScale.Vector.X, mScale.Vector.Y);
    font->setScale(scale);
    if (hasShadow()) {
        tARGB colour = mShadowColour;
        colour.A = mColour.A;
        font->ShadowColor = colour;
        font->setShadowOffset(t2Vector(2.0f, 2.0f));
    } else {
        font->clearShadowOffset();
    }
    // cUIThing::getDrawLayer, which our header only declares: retail loads mAttr's second byte (mLayer is its low five
    // bits). Reading the bitfield loads the whole word instead.
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
    t3Vector position;
    position.Vector.Z = 0.0f;
    position.Vector.X = mPosition.Vector.X + x;
    position.Vector.Y = mPosition.Vector.Y + y;
    float lineHeight = mScale.Vector.Y * font->getMaxCharHeight() + 3.0f;
    signed char visibleLines = static_cast<int>(mSize.Vector.Y / lineHeight);
    for (int i = 0; i < visibleLines; i++) {
        unsigned short line = mLinesOffset + i;
        if (line < mLineSize) {
            if (isChatWindowMode() && line == mSelectedIndex) {
                font->Color = mSelectedColour;
            } else {
                font->Color = mColour;
            }
            const unsigned short* string = mpLineOffset[i + mLinesOffset];
            tRect bounds;
            font->textExtent(mScale.Vector.X, mScale.Vector.Y, string, &bounds, false);
            t3Vector size(bounds.W, mScale.Vector.Y * font->getMaxCharHeight(), 0.0f);
            t3Vector textPosition = position;
            applyPivot(&textPosition, size);
            position.Vector.Y += lineHeight;
            font->text(textPosition.Vector.X, textPosition.Vector.Y + mPixelOffset, string);
        } else {
            break;
        }
    }
    if (mpScrollBar) {
        mpScrollBar->setValues(mLinesOffset, visibleLines, mLineSize);
    }
}
#endif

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

INCLUDE_ASM("ui/uitextscroll", addAsciiString__13cUITextScrollPCc);
#ifdef SKIP_ASM
// Appends text as lines that fit the widget's width, broken at spaces. A carriage return or two backslashes also end
// a line.
void cUITextScroll::addAsciiString(const char* string)
{
    setCached(true);
    cFont* font = getFont();
    if (font) {
        int length = strlen(string);
        int lastSpace = -1;
        int i = 0;
        float width = 0.0f;
        unsigned short* text = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        int start = 0;
        strcpy(text, string);
        while (i < length) {
            if (text[i] == '\\' && text[i + 1] == '\\') {
                text[i] = 0;
                i += 2;
                addUnicodeString(text + start);
                lastSpace = -1;
                width = 0.0f;
                start = i;
            } else if (text[i] == '\r') {
                text[i] = 0;
                i++;
                addUnicodeString(text + start);
                lastSpace = -1;
                width = 0.0f;
                start = i;
            } else {
                width += font->charAdvance(text[i]) * mScale.Vector.X;
                if (text[i] == ' ') {
                    lastSpace = i;
                }
                if (mSize.Vector.X < width) {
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

INCLUDE_ASM("ui/uitextscroll", addUnicodeString__13cUITextScrollPCUs);
#ifdef SKIP_ASM
// Appends a copy of text as a new line.
void cUITextScroll::addUnicodeString(const unsigned short* pString)
{
    int line = allocLine();
    unsigned short* copy = new ("UITXTSCRSTR", 0x100, 0) unsigned short[USTR_length(pString) + 1];
    USTR_copy(copy, pString);
    mpLineOffset[line] = copy;
}
#endif

INCLUDE_ASM("ui/uitextscroll", setAsciiString__13cUITextScrollPCc);
#ifdef SKIP_ASM
// Replaces the whole buffer with the wrapped text.
void cUITextScroll::setAsciiString(const char* text)
{
    clearBuffer();
    mStringID = 0;
    setCached(true);
    setUnicode(false);
    addAsciiString(text);
}
#endif

INCLUDE_ASM("ui/uitextscroll", setUnicodeStringWrap__13cUITextScrollPCUs);
#ifdef SKIP_ASM
// Replaces the whole buffer with the wrapped text.
void cUITextScroll::setUnicodeStringWrap(const unsigned short* pString)
{
    clearBuffer();
    addUnicodeStringWrap(pString);
}
#endif

INCLUDE_ASM("ui/uitextscroll", addUnicodeStringWrap__13cUITextScrollPCUs);
#ifdef SKIP_ASM
// Appends text as lines that fit the widget's width, broken at spaces. Two backslashes also end a line.
void cUITextScroll::addUnicodeStringWrap(const unsigned short* pString)
{
    setCached(true);
    cFont* font = getFont();
    if (font) {
        int length = USTR_length(pString);
        int lastSpace = -1;
        int i = 0;
        float width = 0.0f;
        unsigned short* text = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        int start = 0;
        USTR_copy(text, pString);
        while (i < length) {
            if (text[i] == '\\' && text[i + 1] == '\\') {
                text[i] = 0;
                i += 2;
                addUnicodeString(text + start);
                lastSpace = -1;
                width = 0.0f;
                start = i;
            } else {
                width += font->charAdvance(text[i]) * mScale.Vector.X;
                if (text[i] == ' ') {
                    lastSpace = i;
                }
                if (mSize.Vector.X < width) {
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
void cUITextScroll::addUnicodeStringByID(unsigned int hashname)
{
    mStringID = hashname;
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

INCLUDE_ASM("ui/uitextscroll", deleteLineByIndex__13cUITextScrolli);
#ifdef SKIP_ASM
// Frees one line and shrinks the line table.
void cUITextScroll::deleteLineByIndex(int index)
{
    if (mpLineOffset && index < mLineSize) {
        unsigned short** lines = new ("UITEXTSCBUF", 0x100, 0) unsigned short*[mLineSize - 1];
        if (index > 0) {
            memcpy(lines, mpLineOffset, index * sizeof(unsigned short*));
        }
        if (index < mLineSize - 1) {
            memcpy(lines + index, mpLineOffset + index + 1, (mLineSize - index - 1) * sizeof(unsigned short*));
        }
        delete[] mpLineOffset;
        mpLineOffset = lines;
        mLineSize--;
    }
}
#endif

INCLUDE_RODATA("ui/uitextscroll", D_004940A8);

INCLUDE_RODATA("ui/uitextscroll", D_004940B8);

INCLUDE_ASM("ui/uitextscroll", getStringByIndex__13cUITextScrolli);
#ifdef SKIP_ASM
unsigned short* cUITextScroll::getStringByIndex(int index)
{
    if (mpLineOffset && index >= 0 && index < mLineSize) {
        return mpLineOffset[index];
    }
    return 0;
}
#endif

