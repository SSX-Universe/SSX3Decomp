#include "common.h"
#include <string.h>
#include "bx/memman.h"
#include "ustr.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "render/font.h"
#include "util/menu.h"
#include "render/graphicsman.h"

#ifdef SKIP_ASM
// The new-line character (small data); its real name isn't known. The INCLUDE_ASM build takes it from splat's
// piece of this unit's .sdata, which also holds the "%s..." literal of the compiled code.
unsigned short gUSTRBackSlash = '\\';
#endif

#ifdef SKIP_ASM
// Retail inlines the attribute byte's constructor into the constructor below (and calls its out-of-line copy from
// the default constructor).
inline cUIText::tAttrText::tAttrText()
{
    mShadow = 1;
    mUnicode = 0;
    mStaticColour = 0;
    mDisabledColour = 0;
    mEllipses = 0;
}
#endif

INCLUDE_ASM("ui/uitext", __7cUITextP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
// The colour new text widgets start with, static and disabled (PSP name).
extern tARGB gStaticColour;

cUIText::cUIText(cUIScreen* pState, cUIThing* pParent) : cUIThing(pState, pParent)
{
    mNumLines = 0;
    mpLineOffset = 0;
    mStringID = 0;
    mpString = 0;
    mStringSize = 0;
    mLineSize = 0;
    mStaticColour = gStaticColour;
    mDisabledColour = gStaticColour;
}
#endif

INCLUDE_ASM("ui/uitext", setUIData__7cUITextP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIText::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    tUIText* textData = static_cast<tUIText*>(pUIBase);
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
#ifdef SKIP_ASM
extern unsigned short gpUINumChars[];
extern t2Vector kDefaultShadowOffset;
void usprintf(unsigned short* s, const char* fmt, ...);

// Draws the text at its position plus the parent's offset, one line at a time. Lines that don't fit are cut
// short with "..." when the ellipses flag is set.
void cUIText::render2D(float x, float y)
{
    if (!mpString || !isCached()) {
        updateLocale();
    }
    cUILocaleInterface* locale = getScreen()->getEngine()->getLocaleInterface();
    if (locale && ((*reinterpret_cast<int*>(locale) >> 27) & 1)) {
        cFont* widthFont = getFont();
        if (!widthFont) {
            return;
        }
        int count = static_cast<int>(mSize.Vector.X / (widthFont->charAdvance(static_cast<char>('W')) * mScale.Vector.X));
        int i = 0;
        if (count < 0x400) {
            for (; i < count; i++) {
                gpUINumChars[i] = 'W';
            }
        }
        gpUINumChars[i] = 0;
    }
    if (!mpString) {
        return;
    }
    cFont* font = getFont();
    if (!font) {
        return;
    }
    t2Vector scale(mScale.Vector.X, mScale.Vector.Y);
    font->setScale(scale);
    if (isStatic() && getUseStaticColour()) {
        font->Color = mStaticColour;
    } else if (!isEnabled() && getUseDisabledColour()) {
        font->Color = mDisabledColour;
    } else {
        font->Color = mColour;
    }
    if (hasShadow()) {
        tARGB colour = mShadowColour;
        colour.A = mColour.A;
        font->ShadowColor = colour;
        font->setShadowOffset(kDefaultShadowOffset);
    } else {
        font->clearShadowOffset();
    }
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
    t3Vector position;
    position.Vector.Z = 0.0f;
    position.Vector.X = mPosition.Vector.X + x;
    position.Vector.Y = mPosition.Vector.Y + y;
    int line = 0;
    if (mNumLines > 0) do {
        unsigned short* string = line ? mpLineOffset[line] : mpString;
        if (locale && ((*reinterpret_cast<int*>(locale) >> 27) & 1)) {
            string = gpUINumChars;
        }
        if (isEllipses() && mNumLines >= 2) {
            unsigned short* buffer = new ("UITEXTTEMP", 0x100, 0) unsigned short[USTR_length(string) + 5];
            usprintf(buffer, "%s...", string);
            tRect bounds;
            font->textExtent(scale.Vector.X, scale.Vector.Y, buffer, &bounds, false);
            t3Vector size(bounds.W, mScale.Vector.Y * font->getMaxCharHeight(), 0.0f);
            t3Vector textPosition = position;
            applyPivot(&textPosition, size);
            position.Vector.Y += font->getMaxCharHeight() * scale.Vector.Y + 3.0f;
            font->text(textPosition.Vector.X, textPosition.Vector.Y, buffer);
            if (buffer) {
                delete[] buffer;
            }
            return;
        }
        tRect bounds;
        font->textExtent(scale.Vector.X, scale.Vector.Y, string, &bounds, false);
        line++;
        t3Vector size(bounds.W, mScale.Vector.Y * font->getMaxCharHeight(), 0.0f);
        t3Vector textPosition = position;
        applyPivot(&textPosition, size);
        position.Vector.Y += font->getMaxCharHeight() * scale.Vector.Y + 3.0f;
        font->text(textPosition.Vector.X, textPosition.Vector.Y, string);
    } while (line < mNumLines);
}
#endif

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
char cUIText::getNumTextLines()
{
    if (!mpString)
    {
        return 0;
    }
    int lines = 1;
    unsigned short* pText = mpString;
    while (*pText)
    {
        unsigned short c0 = pText[0];
        unsigned short c1 = pText[1];
        if (c0 == gUSTRBackSlash && c1 == gUSTRBackSlash)
        {
            pText += 2;
            lines++;
        }
        else if (c0 == '\r')
        {
            pText++;
            lines++;
        }
        else
        {
            pText++;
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
void cUIText::setAsciiString(const char* pAscii)
{
    mStringID = 0;
    setAsciiStringPrivate(pAscii);
}
#endif

INCLUDE_ASM("ui/uitext", setAsciiStringPrivate__7cUITextPCc);
#ifdef SKIP_ASM
void cUIText::setAsciiStringPrivate(const char* pAscii)
{
    setCached(true);
    setUnicode(false);
    int length = strlen(pAscii) + 1;
    if (length < 0x200)
    {
        unsigned short unicode[512];
        UIAsciiToUnicode(unicode, pAscii);
        setUnicodeStringPrivate(unicode);
    }
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeStringWrap__7cUITextPCUs);
#ifdef SKIP_ASM
// Breaks the string at spaces so each line fits the widget's width. Two backslashes already end a line.
void cUIText::setUnicodeStringWrap(const unsigned short* pString)
{
    setCached(true);
    cFont* font = getFont();
    if (font) {
        int length = USTR_length(pString);
        int lastSpace = -1;
        float width = 0.0f;
        int i = 0;
        unsigned short* text = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        USTR_copy(text, pString);
        while (i < length) {
            if (text[i] == gUSTRBackSlash && text[i + 1] == gUSTRBackSlash) {
                lastSpace = -1;
                width = 0.0f;
                i += 2;
            } else {
                width += font->charAdvance(text[i]) * mScale.Vector.X;
                if (text[i] == ' ') {
                    lastSpace = i;
                }
                if (mSize.Vector.X < width && lastSpace >= 0) {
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
void cUIText::setUnicodeString(const unsigned short* pString)
{
    mStringID = 0;
    setUnicodeStringPrivate(pString);
}
#endif

INCLUDE_ASM("ui/uitext", setUnicodeStringPrivate__7cUITextPCUs);
#ifdef SKIP_ASM
// Copies the string and splits it into lines at the line breaks.
void cUIText::setUnicodeStringPrivate(const unsigned short* pString)
{
    setCached(true);
    setUnicode(true);
    deleteText();

    int length = USTR_length(pString);
    if (length > 800) {
        return;
    }
    mStringSize = length + 1;
    mpString = new ("UITextUStr", 0x100, 0) unsigned short[length + 1];
    USTR_copy(mpString, pString);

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
            if (c0 == gUSTRBackSlash && c1 == gUSTRBackSlash) {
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
void cUIText::setUnicodeStringByID(unsigned int hashname)
{
    mStringID = hashname;
    setCached(false);
}
#endif

INCLUDE_RODATA("ui/uitext", D_00494078);

INCLUDE_RODATA("ui/uitext", D_00494088);

INCLUDE_RODATA("ui/uitext", D_00494098);

INCLUDE_ASM("ui/uitext", getTextExtent__7cUITextR8t3Vector);
#ifdef SKIP_ASM
// The text's width and height at its scale (zero with no string or font); refreshes the string first if needed.
void cUIText::getTextExtent(t3Vector& size)
{
    if (mpString == 0 || !isCached()) {
        updateLocale();
    }
    cFont* font = getFont();
    if (mpString && font) {
        tRect rect;
        font->textExtent(mScale.Vector.X, mScale.Vector.Y, mpString, &rect, false);
        size.Vector.X = rect.W;
        size.Vector.Y = rect.H;
    } else {
        size = t3Vector::Zero;
    }
}
#endif

INCLUDE_ASM("ui/uitext", getNumLinesOfString__7cUIText);
#ifdef SKIP_ASM
// The number of lines the string takes, laid out again first unless it is cached.
int cUIText::getNumLinesOfString()
{
    if (mpString == 0 || !isCached()) {
        updateLocale();
    }
    return mNumLines;
}
#endif
