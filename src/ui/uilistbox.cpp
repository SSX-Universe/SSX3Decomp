#include "common.h"
#include "ui/uilistbox.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/memman.h"
#include "ustr.h"
#include <string.h>

// Unnamed (see docs/unnamed_symbols.md).
extern tARGB D_004C66C8;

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

INCLUDE_ASM("ui/uilistbox", func_0039A8D8__10cUIListBoxUc);

