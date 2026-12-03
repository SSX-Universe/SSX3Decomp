#include "common.h"
#include <string.h>
#include "bx/memman.h"
#include "ustr.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "render/font.h"
#include "util/menu.h"

INCLUDE_ASM("ui/uitext", __7cUITextP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
// The colour new text widgets start with (static and disabled); see docs/unnamed_symbols.md.
extern tARGB D_004C66C8;

cUIText::cUIText(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mNumLines = 0;
    mpLineOffset = 0;
    mStringID = 0;
    mpString = 0;
    mStringSize = 0;
    mLineSize = 0;
    mStaticColour = D_004C66C8;
    mDisabledColour = D_004C66C8;
}
#endif

INCLUDE_ASM("ui/uitext", setUIData__7cUITextP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIText::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    tUIText* textData = static_cast<tUIText*>(data);
    setFontIndex(textData->mFontID);
    setShadow(textData->mBools1 & 1);
    setUnicodeStringByID(textData->mStringID);
    if (hasShadow()) {
        tARGB colour;
        colour.A = textData->mSColour.a * (1.0f / 255.0f);
        colour.R = textData->mSColour.r * (1.0f / 255.0f);
        colour.G = textData->mSColour.g * (1.0f / 255.0f);
        colour.B = textData->mSColour.b * (1.0f / 255.0f);
        setShadowColour(&colour);
    }
}
#endif

INCLUDE_ASM("ui/uitext", getFont__7cUIText);
#ifdef SKIP_ASM
cFont* cUIText::getFont()
{
    cUIEngine* engine = getScreen()->getEngine();
    if (engine) {
        return engine->getFontInterface()->getFont(mAttrText.mFont);
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uitext", updateLocale__7cUIText);
#ifdef SKIP_ASM
// Looks the string up again in the current language.
void cUIText::updateLocale()
{
    if (mStringID == 0) {
        return;
    }
    cUILocaleInterface* locale = getScreen()->getEngine()->getLocaleInterface();
    if (locale == 0) {
        return;
    }
    unsigned short* string = locale->getStringByHash(mStringID);
    if (string) {
        if (isWrap() || isEllipses()) {
            setUnicodeStringWrap(string);
        } else {
            setUnicodeStringPrivate(string);
        }
    }
    setCached(true);
}
#endif

INCLUDE_ASM("ui/uitext", render2D__7cUITextff);

INCLUDE_ASM("ui/uitext", deleteText__7cUIText);
#ifdef SKIP_ASM
void cUIText::deleteText()
{
    mNumLines = 0;
    if (mpLineOffset)
    {
        delete[] mpLineOffset;
        mpLineOffset = 0;
    }
    if (mpString)
    {
        delete[] mpString;
        mpString = 0;
    }
}
#endif

INCLUDE_ASM("ui/uitext", getNumTextLines__7cUIText);
#ifdef SKIP_ASM
// The new-line character (small data); its real name isn't known.
extern unsigned short D_004A47A8;

char cUIText::getNumTextLines()
{
    if (!mpString)
    {
        return 0;
    }
    int lines = 1;
    unsigned short* c = mpString;
    while (*c)
    {
        unsigned short c0 = c[0];
        unsigned short c1 = c[1];
        if (c0 == D_004A47A8 && c1 == D_004A47A8)
        {
            c += 2;
            lines++;
        }
        else if (c0 == '\r')
        {
            c++;
            lines++;
        }
        else
        {
            c++;
        }
    }
    return lines;
}
#endif

INCLUDE_ASM("ui/uitext", getAsciiString__C7cUIText);
#ifdef SKIP_ASM
const char* cUIText::getAsciiString() const
{
    if (!isUnicode())
    {
        return (const char*)mpString;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uitext", getUnicodeString__C7cUIText);
#ifdef SKIP_ASM
const unsigned short* cUIText::getUnicodeString() const
{
    if (isUnicode())
    {
        return mpString;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uitext", setAsciiString__7cUITextPCc);
#ifdef SKIP_ASM
void cUIText::setAsciiString(const char* string)
{
    mStringID = 0;
    setAsciiStringPrivate(string);
}
#endif

INCLUDE_ASM("ui/uitext", setAsciiStringPrivate__7cUITextPCc);
#ifdef SKIP_ASM
void cUIText::setAsciiStringPrivate(const char* string)
{
    setCached(true);
    setUnicode(false);
    int length = strlen(string) + 1;
    if (length < 0x200)
    {
        unsigned short unicode[512];
        UIAsciiToUnicode(unicode, string);
        setUnicodeStringPrivate(unicode);
    }
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeStringWrap__7cUITextPCUs);
#ifdef SKIP_ASM
// Breaks the string at spaces so each line fits the widget's width. Two backslashes already end a line.
void cUIText::setUnicodeStringWrap(const unsigned short* string)
{
    setCached(true);
    cFont* font = getFont();
    if (font) {
        int length = USTR_length(string);
        int lastSpace = -1;
        float width = 0.0f;
        int i = 0;
        unsigned short* text = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        USTR_copy(text, string);
        while (i < length) {
            if (text[i] == D_004A47A8 && text[i + 1] == D_004A47A8) {
                lastSpace = -1;
                width = 0.0f;
                i += 2;
            } else {
                width += font->charAdvance(text[i]) * mScale.x;
                if (text[i] == ' ') {
                    lastSpace = i;
                }
                if (mSize.x < width && lastSpace >= 0) {
                    text[lastSpace] = '\r';
                    i = lastSpace;
                    width = 0.0f;
                    lastSpace = -1;
                }
                i++;
            }
        }
        setUnicodeStringPrivate(text);
        delete[] text;
    }
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeString__7cUITextPCUs);
#ifdef SKIP_ASM
void cUIText::setUnicodeString(const unsigned short* string)
{
    mStringID = 0;
    setUnicodeStringPrivate(string);
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeStringPrivate__7cUITextPCUs);
#ifdef SKIP_ASM
// Copies the string and splits it into lines at the line breaks.
void cUIText::setUnicodeStringPrivate(const unsigned short* string)
{
    setCached(true);
    setUnicode(true);
    deleteText();

    int length = USTR_length(string);
    if (length > 800) {
        return;
    }
    mStringSize = length + 1;
    mpString = new ("UITextUStr", 0x100, 0) unsigned short[length + 1];
    USTR_copy(mpString, string);

    mNumLines = getNumTextLines();
    if (mNumLines > 1) {
        unsigned short** lines = new ("UITextLine", 0x100, 0) unsigned short*[mNumLines];
        mLineSize = mNumLines;
        mpLineOffset = lines;
        lines[0] = mpString;
        int line = 1;
        unsigned short* c = mpString;
        while (*c) {
            unsigned short c0 = c[0];
            unsigned short c1 = c[1];
            if (c0 == D_004A47A8 && c1 == D_004A47A8) {
                *c = 0;
                c += 2;
                lines[line++] = c;
            } else if (c0 == '\r') {
                *c = 0;
                c++;
                lines[line++] = c;
            } else {
                c++;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeStringByID__7cUITextUi);
#ifdef SKIP_ASM
void cUIText::setUnicodeStringByID(unsigned int stringID)
{
    mStringID = stringID;
    setCached(false);
}
#endif

INCLUDE_RODATA("ui/uitext", D_00494088);

INCLUDE_RODATA("ui/uitext", D_00494098);

INCLUDE_ASM("ui/uitext", func_003A1030__7cUITextR8t3Vector);
#ifdef SKIP_ASM
// 97.90% (same behaviour): retail inlines cUIThing::isCached here; see docs/problematic_functions.md.
// The text's width and height at its scale (zero with no string or font); refreshes the string first if needed.
void cUIText::func_003A1030(t3Vector& size)
{
    if (mpString == 0 || !mAttr.mCached) {
        updateLocale();
    }
    cFont* font = getFont();
    if (mpString && font) {
        tRect rect;
        font->textExtent(mScale.x, mScale.y, mpString, &rect, false);
        size.x = rect.W;
        size.y = rect.H;
    } else {
        size = t3Vector::Zero;
    }
}
#endif

