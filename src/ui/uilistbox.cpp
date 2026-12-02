#include "common.h"
#include "ui/uilistbox.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "ui/uitext.h"
#include "bx/memman.h"
#include "ustr.h"
#include <string.h>

// Unnamed (see docs/unnamed_symbols.md).
extern tARGB D_004C66C8;
extern cUISoundInterface D_004A5A58; // the silent default sound interface

INCLUDE_ASM("ui/uilistbox", __10cUIListBoxP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIListBox::cUIListBox(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
{
    mNumEntries = 0;
    mCurrentEntry = 0;
    memset(mpEntries, 0, sizeof(mpEntries));
    mStaticColour = D_004C66C8;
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
                mpScreen->getParentState()->onWidgetEvent(this, 9);
            } else if (isWrap()) {
                mCurrentEntry = mNumEntries - 1;
                mpScreen->getParentState()->onWidgetEvent(this, 9);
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
                soundID = getSound(0);
            }
        } else if ((input->isRight() && (mAttr.mOrientation == 0)) || (input->isUp() && mAttr.mOrientation)) {
            if (mCurrentEntry + 1 < mNumEntries) {
                mCurrentEntry++;
                mpScreen->getParentState()->onWidgetEvent(this, 9);
            } else if (isWrap()) {
                mCurrentEntry = 0;
                mpScreen->getParentState()->onWidgetEvent(this, 9);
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
                soundID = getSound(0);
            }
        } else if (input->isPrevious()) {
            mpScreen->getParentState()->onWidgetEvent(this, 6);
            int flags = mpScreen->getParentState()->onWidgetListBox(this, 4);
            if (flags & 0x100) {
                unsigned short frame = getKeyframerEvent(3);
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
                }
            }
            if (flags & 1) {
                soundID = getSound(1);
            } else if (flags & 0x10) {
                soundID = getSound(0);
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
    mpScreen->getParentState()->onWidgetEvent(this, 9);
}
#endif

