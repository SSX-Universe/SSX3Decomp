#ifndef UI_UILISTBOX_H
#define UI_UILISTBOX_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "argb.h"

class cFont;

// The data a list box is built from (PSP layout). Size 0x28.
struct tUIListBox : public tUIBaseObject {
    /* 0x20 */ unsigned char mFontID;
    /* 0x21 */ unsigned char mNumEntries;
    /* 0x22 */ unsigned short mFlags; // bit 0: shadow
    /* 0x24 */ tUIARGB mSColour;
};

// A list of selectable text lines. Derives from cUIThing; only the members used by decompiled code are
// declared.
class cUIListBox : public cUIThing {
public:
    cUIListBox() : cUIThing(0, 0) {}
    cUIListBox(cUIScreen* screen, cUIThing* parent);
    virtual ~cUIListBox() { deleteAllEntries(); }
    virtual char getType() { return 0x12; }
    virtual void setUIData(tUIBaseObject* data);
    void setFontIndex(unsigned char font) { mAttrListBox.mFont = font; }
    bool hasShadow() const { return mAttrListBox.mShadow; }
    virtual void setShadow(bool shadow) { mAttrListBox.mShadow = shadow != 0; }
    bool getUseStaticColour() const { return mAttrListBox.mStaticColour; }
    virtual void setUseStaticColour(bool use) { mAttrListBox.mStaticColour = use ? 1 : 0; }
    bool isWrapping() const { return isWrap(); }
    void setWrapping(bool wrap) { setWrap(wrap != 0); }
    void setShadowColour(tARGB* colour) { mShadowColour = *colour; }
    void setStaticColour(tARGB* colour) { mStaticColour = *colour; }
    virtual bool onInput(const cUIInput* input);
    virtual void updateLocale();
    virtual void render2D(float x, float y);
    unsigned char getCurrentEntryIndex() const { return mCurrentEntry; } // PSP name
    unsigned char getNumEntries() const { return mNumEntries; }          // PSP name
    cFont* getFont();
    unsigned char addEntryByAsciiString(const char* ascii, void* data);
    void setEntryByAsciiString(unsigned char index, const char* ascii, void* data);
    unsigned char addEntryByStringID(unsigned int stringID, void* data);
    void setCurrentEntryByIndex(unsigned char index);
    void* getCurrentEntryData() const;
    const char* getCurrentAsciiText() const;
    void setEntryDataByIndex(unsigned char index, void* data);
    unsigned char addEntryByUnicodeString(const unsigned short* string, void* data);
    void deleteAllEntries();
    void setCallbackListBox(unsigned char numEntries); // PSP name, placed by method order
    void setUnicodePrivate(unsigned char index, const unsigned short* string);
    bool getEntryByData(void* data, unsigned char* index);

    struct tAttrListBox {
        tAttrListBox()
        {
            mFont = 0;
            mShadow = 1;
            mUnicode = 0;
            mCallback = 0;
            mStaticColour = 0;
        }

        unsigned char mFont : 2;
        unsigned char mShadow : 1;
        unsigned char mUnicode : 1;
        unsigned char mCallback : 1;
        unsigned char mStaticColour : 1;
    };

    /* 0x074 */ tAttrListBox mAttrListBox;
    /* 0x078 */ tARGB mShadowColour;
    /* 0x088 */ tARGB mStaticColour;

    struct tListBoxEntry {
        tListBoxEntry()
        {
            mStringID = 0;
            mpString = 0;
            mpAsciiString = 0;
            mpData = 0;
            mUnicodeBufferSize = 0;
        }

        /* 0x00 */ unsigned int mStringID;
        /* 0x04 */ const unsigned short* mpString;
        /* 0x08 */ const char* mpAsciiString;
        /* 0x0C */ void* mpData;
        /* 0x10 */ char mUnicodeBufferSize;
    };

    /* 0x098 */ tListBoxEntry mpEntries[32];
    /* 0x318 */ unsigned char mNumEntries; // PSP 0x330
    /* 0x319 */ unsigned char mCurrentEntry;
};

#endif /* UI_UILISTBOX_H */
