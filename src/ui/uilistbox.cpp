#include "common.h"
#include "ui/uilistbox.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "ui/uitext.h"
#include "ui/uivector.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "bx/memman.h"
#include "ustr.h"
#include <string.h>

// Unnamed (see docs/unnamed_symbols.md).
extern tARGB gStaticColour;
extern cUISoundInterface D_004A5A58; // the silent default sound interface

INCLUDE_ASM("ui/uilistbox", __10cUIListBoxP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIListBox::cUIListBox(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mNumEntries = 0;
    mCurrentEntry = 0;
    memset(mpEntries, 0, sizeof(mpEntries));
    mStaticColour = gStaticColour;
}
#endif

INCLUDE_ASM("ui/uilistbox", setUIData__10cUIListBoxP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIListBox::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    tUIListBox* listData = static_cast<tUIListBox*>(data);
    setFontIndex(listData->mFontID);
    setShadow(listData->mFlags & 1);
    if (hasShadow()) {
        tARGB colour;
        colour.A = listData->mSColour.a * (1.0f / 255.0f);
        colour.R = listData->mSColour.r * (1.0f / 255.0f);
        colour.G = listData->mSColour.g * (1.0f / 255.0f);
        colour.B = listData->mSColour.b * (1.0f / 255.0f);
        setShadowColour(&colour);
    }
    setWrap(true);
}
#endif

INCLUDE_ASM("ui/uilistbox", getFont__10cUIListBox);
#ifdef SKIP_ASM
cFont* cUIListBox::getFont()
{
    cUIEngine* engine;
    if ((engine = getEngine()) != 0) {
        return engine->getFontInterface()->getFont(mAttrListBox.mFont);
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uilistbox", onInput__10cUIListBoxPC8cUIInput);
#ifdef SKIP_ASM
// Direction keys step the current entry (wrapping if the thing wraps) and tell the screen's state (widget event
// 9, then list box event 0 to 3). A press of the previous button is event 6 / list box event 4. Bit 0 of the
// state's answer plays sound 1, bit 4 the thing's sound 0.
bool cUIListBox::onInput(const cUIInput* input)
{
    if (mNumEntries != 0) {
        cUISoundInterface* sound = &D_004A5A58;
        cUISoundInterface* engineSound = getEngine()->mpSound;
        if (engineSound) {
            sound = engineSound;
        }
        int soundID = 0;
        if ((input->isLeft() && (mAttr.mOrientation == 0)) || (input->isDown() && mAttr.mOrientation)) {
            if (mCurrentEntry != 0) {
                mCurrentEntry--;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            } else if (isWrap()) {
                mCurrentEntry = mNumEntries - 1;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            }
            int flags;
            if ((mAttr.mOrientation == 0)) {
                flags = mpScreen->getParentState()->onWidgetListBox(this, 0);
            } else {
                flags = mpScreen->getParentState()->onWidgetListBox(this, 3);
            }
            if (flags & 0x100) {
                unsigned short frame = getKeyframerEvent(8);
                if (frame != 0xFFFF && getScreen() != 0) {
                    getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
                }
            }
            if (flags & 1) {
                soundID = 1;
            } else if (flags & 0x10) {
                soundID = getSound(cUIThing::kSOUNDERROR);
            }
        } else if ((input->isRight() && (mAttr.mOrientation == 0)) || (input->isUp() && mAttr.mOrientation)) {
            if (mCurrentEntry + 1 < mNumEntries) {
                mCurrentEntry++;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            } else if (isWrap()) {
                mCurrentEntry = 0;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            }
            int flags;
            if ((mAttr.mOrientation == 0)) {
                flags = mpScreen->getParentState()->onWidgetListBox(this, 1);
            } else {
                flags = mpScreen->getParentState()->onWidgetListBox(this, 2);
            }
            if (flags & 0x100) {
                unsigned short frame = getKeyframerEvent(9);
                if (frame != 0xFFFF && getScreen() != 0) {
                    getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
                }
            }
            if (flags & 1) {
                soundID = 1;
            } else if (flags & 0x10) {
                soundID = getSound(cUIThing::kSOUNDERROR);
            }
        } else if (input->isPrevious()) {
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONPREV);
            int flags = mpScreen->getParentState()->onWidgetListBox(this, 4);
            if (flags & 0x100) {
                unsigned short frame = getKeyframerEvent(3);
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
                }
            }
            if (flags & 1) {
                soundID = getSound(cUIThing::kSOUNDSELECT);
            } else if (flags & 0x10) {
                soundID = getSound(cUIThing::kSOUNDERROR);
            }
        } else {
            return false;
        }
        if (sound) {
            sound->playSound(soundID);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uilistbox", setUnicodePrivate__10cUIListBoxUcPCUs);
#ifdef SKIP_ASM
// Gives the entry its own copy of the string.
void cUIListBox::setUnicodePrivate(unsigned char index, const unsigned short* string)
{
    if (getScreen()->getEngine()->getLocaleInterface()) {
        delete[] mpEntries[index].mpString;
        unsigned short* copy = new ("UILISTBOXSTR", 0x100, 0) unsigned short[USTR_length(string) + 1];
        USTR_copy(copy, string);
        mpEntries[index].mpString = copy;
    }
}
#endif

INCLUDE_ASM("ui/uilistbox", updateLocale__10cUIListBox);
#ifdef SKIP_ASM
// Fetches the strings of the entries added by ID again, for the current language.
void cUIListBox::updateLocale()
{
    cUILocaleInterface* locale = mpScreen->getEngine()->getLocaleInterface();
    if (locale == 0) {
        return;
    }
    for (unsigned char i = 0; i < mNumEntries; i++) {
        if (mpEntries[i].mStringID != 0) {
            const unsigned short* string = locale->getStringByHash(mpEntries[i].mStringID);
            if (string != 0) {
                setUnicodePrivate(i, string);
            }
        }
    }
    setCached(true);
}
#endif

INCLUDE_ASM("ui/uilistbox", render2D__10cUIListBoxff);
#ifdef SKIP_ASM
// tBxVertex with the position as plain floats: the PSP's position is a t4vect, which has no constructor, and retail
// runs no constructor loop over these arrays.
struct tUnknownListBoxVertex {
    /* 0x00 */ float u;
    /* 0x04 */ float v;
    /* 0x08 */ float one;
    /* 0x0C */ float pad;
    /* 0x10 */ unsigned int r;
    /* 0x14 */ unsigned int g;
    /* 0x18 */ unsigned int b;
    /* 0x1C */ unsigned int a;
    /* 0x20 */ float p[4] __attribute__((aligned(16)));
};

// 94.20% (same behaviour): see docs/problematic_functions.md.
// Draws the current entry (the first one for a callback list box). With the locale's text box flag set it also
// outlines the box, or fills it when the text is wider than the box.
void cUIListBox::render2D(float x, float y)
{
    cFont* font = getFont();
    if (font == 0 || mNumEntries == 0) {
        return;
    }
    t2Vector scale(mScale.x, mScale.y);
    font->setScale(scale);
    if (isStatic() && getUseStaticColour()) {
        font->setColor(mStaticColour);
    } else {
        font->setColor(mColour);
    }
    if (hasShadow()) {
        tARGB colour = mShadowColour;
        colour.A = mColour.A;
        font->ShadowColor = colour;
        font->setShadowOffset(t2Vector(2.0f, 2.0f));
    } else {
        font->clearShadowOffset();
    }
    const unsigned short* string;
    if (mAttrListBox.mCallback) {
        string = mpEntries[0].mpString;
    } else {
        string = mpEntries[mCurrentEntry].mpString;
    }
    // cUIThing::getDrawLayer (only declared): retail loads mAttr's second byte.
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
    bool tooWide = false;
    {
        tRect rect;
        font->textExtent(scale.x, scale.y, string, &rect, false);
        if (mSize.x < rect.W) {
            tooWide = true;
        }
        t3Vector size(rect.W, mScale.y * font->getMaxCharHeight(), 0.0f);
        t3Vector pos(mPosition.x + x, mPosition.y + y, 0.0f);
        applyPivot(&pos, size);
        font->text(pos.x, pos.y, string);
    }

    cUILocaleInterface* locale = getScreen()->getEngine()->getLocaleInterface();
    // Bit 2 of mAttrLocale (the PSP's isTextBoxFlag): retail tests it in the word that starts the object.
    if (locale && ((*reinterpret_cast<const int*>(locale) >> 26) & 1)) {
        tUnknownListBoxVertex vertices[5];
        t3Vector corner = mPosition;
        corner.x += x;
        corner.y += y;
        applyPivot(&corner, mSize);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
        if (!tooWide) {
            for (unsigned int i = 0; i < 5; i++) {
                vertices[i].one = 1.0f;
                vertices[i].u = 0.0f;
                vertices[i].v = 0.0f;
                vertices[i].a = 255;
                vertices[i].r = 255;
                vertices[i].g = 0;
                vertices[i].b = 0;
                *reinterpret_cast<t4Vector*>(vertices[i].p) = t4Vector(corner, 1.0f);
            }
            vertices[1].p[0] += mSize.x;
            vertices[2].p[0] += mSize.x;
            vertices[2].p[1] += mSize.y;
            vertices[3].p[1] += mSize.y;
            cGraphicsMan::TheGraphicsMan->RenderLineStrip(
                5, reinterpret_cast<const tUnknownMenuVertex*>(vertices), 0);
        } else {
            cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
            for (unsigned int i = 0; i < 4; i++) {
                vertices[i].one = 1.0f;
                vertices[i].u = 0.0f;
                vertices[i].v = 0.0f;
                vertices[i].a = 64;
                vertices[i].r = 128;
                vertices[i].g = 0;
                vertices[i].b = 0;
                *reinterpret_cast<t4Vector*>(vertices[i].p) = t4Vector(corner, 1.0f);
            }
            vertices[1].p[0] += mSize.x;
            vertices[2].p[1] += mSize.y;
            vertices[3].p[0] += mSize.x;
            vertices[3].p[1] += mSize.y;
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(
                4, reinterpret_cast<const tUnknownMenuVertex*>(vertices), 0);
        }
    }
}
#endif

INCLUDE_ASM("ui/uilistbox", addEntryByAsciiString__10cUIListBoxPCcPv);
#ifdef SKIP_ASM
// Adds an entry with a Unicode copy of the string. Nothing checks that the 32 entries aren't full.
unsigned char cUIListBox::addEntryByAsciiString(const char* ascii, void* data)
{
    unsigned short* unicode = new ("UILBAscii", 0x100, 0) unsigned short[strlen(ascii) + 1];
    UIAsciiToUnicode(unicode, ascii);
    mpEntries[mNumEntries].mpAsciiString = ascii;
    mpEntries[mNumEntries].mpString = unicode;
    mpEntries[mNumEntries].mpData = data;
    return mNumEntries++;
}
#endif

INCLUDE_ASM("ui/uilistbox", addEntryByUnicodeString__10cUIListBoxPCUsPv);
#ifdef SKIP_ASM
unsigned char cUIListBox::addEntryByUnicodeString(const unsigned short* string, void* data)
{
    unsigned short* copy = new ("UILISTBOXSTR", 0x100, 0) unsigned short[USTR_length(string) + 1];
    USTR_copy(copy, string);
    mpEntries[mNumEntries].mpAsciiString = 0;
    mpEntries[mNumEntries].mpString = copy;
    mpEntries[mNumEntries].mpData = data;
    return mNumEntries++;
}
#endif

INCLUDE_ASM("ui/uilistbox", addEntryByStringID__10cUIListBoxUiPv);
#ifdef SKIP_ASM
// Adds an entry with a copy of the localised string. The entry slot is used up even when there is no string.
unsigned char cUIListBox::addEntryByStringID(unsigned int stringID, void* data)
{
    cUILocaleInterface* locale = mpScreen->getEngine()->getLocaleInterface();
    if (locale) {
        const unsigned short* string = locale->getStringByHash(stringID);
        if (string) {
            unsigned short* copy = new ("UILBStrID", 0x100, 0) unsigned short[USTR_length(string) + 1];
            USTR_copy(copy, string);
            mpEntries[mNumEntries].mpAsciiString = 0;
            mpEntries[mNumEntries].mpString = copy;
            mpEntries[mNumEntries].mpData = data;
            mpEntries[mNumEntries].mStringID = stringID;
        }
    }
    return mNumEntries++;
}
#endif

INCLUDE_ASM("ui/uilistbox", deleteAllEntries__10cUIListBox);
#ifdef SKIP_ASM
void cUIListBox::deleteAllEntries()
{
    if (mAttrListBox.mCallback) {
        delete[] mpEntries[0].mpString;
    } else {
        for (int i = 0; i < mNumEntries; i++) {
            delete[] mpEntries[i].mpString;
        }
    }
    mCurrentEntry = 0;
    mNumEntries = 0;
}
#endif

INCLUDE_ASM("ui/uilistbox", getCurrentAsciiText__C10cUIListBox);
#ifdef SKIP_ASM
const char* cUIListBox::getCurrentAsciiText() const
{
    if (mCurrentEntry < mNumEntries) {
        return mpEntries[mCurrentEntry].mpAsciiString;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uilistbox", getCurrentEntryData__C10cUIListBox);
#ifdef SKIP_ASM
void* cUIListBox::getCurrentEntryData() const
{
    if (mCurrentEntry < mNumEntries) {
        return mpEntries[mCurrentEntry].mpData;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uilistbox", getEntryByData__10cUIListBoxPvPUc);
#ifdef SKIP_ASM
bool cUIListBox::getEntryByData(void* data, unsigned char* index)
{
    for (int i = 0; i < mNumEntries; i++) {
        if (mpEntries[i].mpData == data) {
            *index = i;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uilistbox", setCurrentEntryByIndex__10cUIListBoxUc);
#ifdef SKIP_ASM
void cUIListBox::setCurrentEntryByIndex(unsigned char index)
{
    if (index < mNumEntries) {
        mCurrentEntry = index;
    }
}
#endif

INCLUDE_ASM("ui/uilistbox", setEntryDataByIndex__10cUIListBoxUcPv);
#ifdef SKIP_ASM
void cUIListBox::setEntryDataByIndex(unsigned char index, void* data)
{
    if (index < mNumEntries) {
        mpEntries[index].mpData = data;
    }
}
#endif

INCLUDE_ASM("ui/uilistbox", setEntryByAsciiString__10cUIListBoxUcPCcPv);
#ifdef SKIP_ASM
void cUIListBox::setEntryByAsciiString(unsigned char index, const char* ascii, void* data)
{
    int length = strlen(ascii) + 1;
    unsigned short* unicode = const_cast<unsigned short*>(mpEntries[index].mpString);
    if (unicode) {
        // The buffer is dropped when the new length is below its size, and the size is never stored here.
        if (length < mpEntries[index].mUnicodeBufferSize) {
            delete[] unicode;
            unicode = 0;
        }
    }
    if (!unicode) {
        unicode = new ("UIListBoxEntry", 0x100, 0) unsigned short[length];
    }
    UIAsciiToUnicode(unicode, ascii);
    mpEntries[index].mpString = unicode;
    mpEntries[index].mpAsciiString = ascii;
    mpEntries[index].mpData = data;
}
#endif

INCLUDE_RODATA("ui/uilistbox", D_00493DC0);

INCLUDE_RODATA("ui/uilistbox", D_00493DD0);

INCLUDE_RODATA("ui/uilistbox", D_00493DE0);

INCLUDE_RODATA("ui/uilistbox", D_00493DF0);

INCLUDE_ASM("ui/uilistbox", setCallbackListBox__10cUIListBoxUc);
#ifdef SKIP_ASM
// Sets the entry count for a list box whose strings are supplied by the state (PSP name, placed by method order after setEntryByAsciiString).
void cUIListBox::setCallbackListBox(unsigned char numEntries)
{
    mNumEntries = numEntries;
    mCurrentEntry = 0;
    mAttrListBox.mCallback = 1;
    mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
}
#endif

