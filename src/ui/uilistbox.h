#ifndef UI_UILISTBOX_H
#define UI_UILISTBOX_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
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
    unsigned char getCurrentEntryIndex() const { return mCurrentEntry; } // PSP name
    cUIListBox(cUIScreen* screen, cUIThing* parent);
    virtual ~cUIListBox();
    virtual void setUIData(tUIBaseObject* data);
    virtual bool onInput(const cUIInput* input);
    virtual void updateLocale();
    virtual void render2D(float x, float y);
    virtual char getType();
    virtual void setShadow(bool shadow);
    bool hasShadow() const { return mAttrListBox.mShadow; }
    bool isUnicode() const { return mAttrListBox.mUnicode; }      // descriptive name
    bool hasCallback() const { return mAttrListBox.mCallback; }   // descriptive name
    bool getUseStaticColour() const { return mAttrListBox.mStaticColour; }
    bool isWrapping() const;
    void setFontIndex(unsigned char font) { mAttrListBox.mFont = font; }
    void setShadowColour(tARGB* colour) { mShadowColour = *colour; }
    void setWrapping(bool wrap);
    virtual void setUseStaticColour(bool use);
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
