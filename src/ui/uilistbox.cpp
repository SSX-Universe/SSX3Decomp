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
extern cUISoundInterface gUISoundNull; // the silent default sound interface

INCLUDE_ASM("ui/uilistbox", __10cUIListBoxP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIListBox::cUIListBox(cUIScreen* pState, cUIThing* pParent) : cUIThing(pState, pParent)
{
    mNumEntries = 0;
    mCurrentEntry = 0;
    memset(mpEntries, 0, sizeof(mpEntries));
    mStaticColour = gStaticColour;
}
#endif

INCLUDE_ASM("ui/uilistbox", setUIData__10cUIListBoxP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIListBox::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    tUIListBox* listData = static_cast<tUIListBox*>(pUIBase);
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
bool cUIListBox::onInput(const cUIInput* pInput)
{
    if (mNumEntries == 0) {
        return false;
    }
    int soundID = 0;
    cUISoundInterface* sound = &gUISoundNull;
    cUIEngine* engine = getEngine();
    if (engine->mpSound != 0) {
        sound = engine->mpSound;
    }
    int flags;
    if ((pInput->isLeft() && isHorizontal()) || (pInput->isDown() && isVertical())) {
        int current = mCurrentEntry;
        if (current != 0) {
            mCurrentEntry = current - 1;
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
        } else {
            if (isWrap()) {
                mCurrentEntry = mNumEntries - 1;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            }
        }
        if (isHorizontal()) {
            flags = mpScreen->getParentState()->onWidgetListBox(this, 0);
        } else {
            flags = mpScreen->getParentState()->onWidgetListBox(this, 3);
        }
        if (flags & 0x100) {
            unsigned short frame = getKeyframerEvent(8);
            if (frame != 0xFFFF && mpScreen != 0) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        if (flags & 1) {
            soundID = 1;
        } else if (flags & 0x10) {
            soundID = getSound(cUIThing::kSOUNDERROR);
        }
        if (sound != 0) {
            sound->playSound(soundID);
        }
        return true;
    } else if ((pInput->isRight() && isHorizontal()) || (pInput->isUp() && isVertical())) {
        int next = mCurrentEntry + 1;
        if (next < mNumEntries) {
            mCurrentEntry = next;
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
        } else {
            if (isWrap()) {
                mCurrentEntry = 0;
                mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            }
        }
        if (isHorizontal()) {
            flags = mpScreen->getParentState()->onWidgetListBox(this, 1);
        } else {
            flags = mpScreen->getParentState()->onWidgetListBox(this, 2);
        }
        if (flags & 0x100) {
            unsigned short frame = getKeyframerEvent(9);
            if (frame != 0xFFFF && mpScreen != 0) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        if (flags & 1) {
            soundID = 1;
        } else if (flags & 0x10) {
            soundID = getSound(cUIThing::kSOUNDERROR);
        }
        if (sound != 0) {
            sound->playSound(soundID);
        }
        return true;
    } else if (pInput->isPrevious()) {
        mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONPREV);
        flags = mpScreen->getParentState()->onWidgetListBox(this, 4);
        if (flags & 0x100) {
            unsigned short frame = getKeyframerEvent(3);
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        if (flags & 1) {
            soundID = getSound(cUIThing::kSOUNDSELECT);
        } else if (flags & 0x10) {
            soundID = getSound(cUIThing::kSOUNDERROR);
        }
        if (sound != 0) {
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
void cUIListBox::setUnicodePrivate(unsigned char Index, const unsigned short* pUnicode)
{
    if (getScreen()->getEngine()->getLocaleInterface()) {
        delete[] mpEntries[Index].mpString;
        unsigned short* copy = new ("UILISTBOXSTR", 0x100, 0) unsigned short[USTR_length(pUnicode) + 1];
        USTR_copy(copy, pUnicode);
        mpEntries[Index].mpString = copy;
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
// Draws the current entry (the first one for a callback list box). With the locale's text box flag set it also
// outlines the box, or fills it when the text is wider than the box.
void cUIListBox::render2D(float x, float y)
{
    cFont* pFont = getFont();
    if (pFont == 0 || mNumEntries == 0) {
        return;
    }
    t2Vector Scale(mScale.Vector.X, mScale.Vector.Y);
    pFont->setScale(Scale);
    if (isStatic() && getUseStaticColour()) {
        pFont->setColor(mStaticColour);
    } else {
        pFont->setColor(mColour);
    }
    if (hasShadow()) {
        tARGB colour = mShadowColour;
        colour.A = mColour.A;
        pFont->ShadowColor = colour;
        pFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    } else {
        pFont->clearShadowOffset();
    }
    const unsigned short* pString;
    if (mAttrListBox.mCallback) {
        pString = mpEntries[0].mpString;
    } else {
        pString = mpEntries[mCurrentEntry].mpString;
    }
    // cUIThing::getDrawLayer (only declared): retail loads mAttr's second byte.
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
    bool bExceedTextBox = false;
    {
        tRect rect;
        pFont->textExtent(Scale.Vector.X, Scale.Vector.Y, pString, &rect, false);
        if (mSize.Vector.X < rect.W) {
            bExceedTextBox = true;
        }
        t3Vector size(rect.W, mScale.Vector.Y * pFont->getMaxCharHeight(), 0.0f);
        t3Vector pos(mPosition.Vector.X + x, mPosition.Vector.Y + y, 0.0f);
        applyPivot(&pos, size);
        pFont->text(pos.Vector.X, pos.Vector.Y, pString);
    }

    cUILocaleInterface* pLocale = getScreen()->getEngine()->getLocaleInterface();
    // Bit 2 of mAttrLocale (the PSP's isTextBoxFlag): retail tests it in the word that starts the object.
    if (pLocale && ((*reinterpret_cast<const int*>(pLocale) >> 26) & 1)) {
        t3Vector corner = mPosition;
        corner.Vector.X += x;
        corner.Vector.Y += y;
        applyPivot(&corner, mSize);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
        tBxVertex vertices[5];
        if (!bExceedTextBox) {
            for (unsigned int i = 0; i < 5; i++) {
                vertices[i].one = 1.0f;
                vertices[i].u = 0.0f;
                vertices[i].v = 0.0f;
                vertices[i].a = 255;
                vertices[i].r = 255;
                vertices[i].g = 0;
                vertices[i].b = 0;
                vertices[i].p = t4Vector(corner, 1.0f);
            }
            vertices[1].p.Vector.X += mSize.Vector.X;
            vertices[2].p.Vector.X += mSize.Vector.X;
            vertices[2].p.Vector.Y += mSize.Vector.Y;
            vertices[3].p.Vector.Y += mSize.Vector.Y;
            cGraphicsMan::TheGraphicsMan->RenderLineStrip(5, vertices, 0);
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
                vertices[i].p = t4Vector(corner, 1.0f);
            }
            vertices[1].p.Vector.X += mSize.Vector.X;
            vertices[2].p.Vector.Y += mSize.Vector.Y;
            vertices[3].p.Vector.X += mSize.Vector.X;
            vertices[3].p.Vector.Y += mSize.Vector.Y;
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        }
    }
}
#endif

INCLUDE_ASM("ui/uilistbox", addEntryByAsciiString__10cUIListBoxPCcPv);
#ifdef SKIP_ASM
// Adds an entry with a Unicode copy of the string. Nothing checks that the 32 entries aren't full.
unsigned char cUIListBox::addEntryByAsciiString(const char* pAscii, void* pData)
{
    unsigned short* unicode = new ("UILBAscii", 0x100, 0) unsigned short[strlen(pAscii) + 1];
    UIAsciiToUnicode(unicode, pAscii);
    mpEntries[mNumEntries].mpAsciiString = pAscii;
    mpEntries[mNumEntries].mpString = unicode;
    mpEntries[mNumEntries].mpData = pData;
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
unsigned char cUIListBox::addEntryByStringID(unsigned int id, void* pData)
{
    cUILocaleInterface* locale = mpScreen->getEngine()->getLocaleInterface();
    if (locale) {
        const unsigned short* string = locale->getStringByHash(id);
        if (string) {
            unsigned short* copy = new ("UILBStrID", 0x100, 0) unsigned short[USTR_length(string) + 1];
            USTR_copy(copy, string);
            mpEntries[mNumEntries].mpAsciiString = 0;
            mpEntries[mNumEntries].mpString = copy;
            mpEntries[mNumEntries].mpData = pData;
            mpEntries[mNumEntries].mStringID = id;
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
bool cUIListBox::getEntryByData(void* pData, unsigned char* pIndex)
{
    for (int i = 0; i < mNumEntries; i++) {
        if (mpEntries[i].mpData == pData) {
            *pIndex = i;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uilistbox", setCurrentEntryByIndex__10cUIListBoxUc);
#ifdef SKIP_ASM
void cUIListBox::setCurrentEntryByIndex(unsigned char Index)
{
    if (Index < mNumEntries) {
        mCurrentEntry = Index;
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

