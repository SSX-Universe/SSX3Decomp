#ifndef UI_UITEXT_H
#define UI_UITEXT_H

#include "common.h"
#include "ui/uithing.h"
#include "argb.h"

// A text widget. Derives from cUIThing in the PSP build; the base isn't declared yet, so its members are
// padding here. The PS2 offsets are 0xC (attributes) and 0x18 (the rest) lower than the PSP ones.
// Converts an ASCII string to UTF-16 (ui/uiengine).
void UIAsciiToUnicode(unsigned short* dest, const char* src);

class cFont;

class cUIText : public cUIThing {
protected:
    cUIText() {} // for the derived classes whose constructors aren't declared yet

public:
    cUIText(cUIScreen* screen, cUIThing* parent);
    virtual char getType();
    virtual void setShadow(bool shadow);
    virtual void setUnicode(bool unicode);
    virtual void setUseStaticColour(bool use);
    virtual void setUseDisabledColour(bool use);

    void setUnicodeStringByID(unsigned int stringID);
    // One byte of flags.
    struct tAttrText {
        tAttrText()
        {
            mShadow = 1;
            mUnicode = 0;
            mStaticColour = 0;
            mDisabledColour = 0;
            mEllipses = 0;
        }

        unsigned char mFont : 2;
        unsigned char mShadow : 1;
        unsigned char mUnicode : 1;
        unsigned char mStaticColour : 1;
        unsigned char mDisabledColour : 1;
        unsigned char mEllipses : 1;
    };

    bool isUnicode() const { return mAttrText.mUnicode; }

    cFont* getFont();
    void deleteText();
    char getNumTextLines();
    void updateLocale();
    bool isEllipses() const { return mAttrText.mEllipses; }
    void setUnicodeStringWrap(const unsigned short* string);
    void setAsciiStringPrivate(const char* string);
    void setUnicodeStringPrivate(const unsigned short* string);
    const char* getAsciiString() const;
    const unsigned short* getUnicodeString() const;
    void setAsciiString(const char* string);
    void setUnicodeString(const unsigned short* string);

    /* 0x74 */ tAttrText mAttrText;
    /* 0x78 */ tARGB mShadowColour;
    /* 0x88 */ tARGB mStaticColour;
    /* 0x98 */ tARGB mDisabledColour;
    /* 0xA8 */ int mNumLines;
    /* 0xAC */ unsigned short** mpLineOffset;
    /* 0xB0 */ unsigned int mStringID;
    /* 0xB4 */ unsigned short* mpString; // a char string unless mAttrText.mUnicode
    /* 0xB8 */ unsigned short mStringSize;
    /* 0xBA */ unsigned short mLineSize;
};

#endif /* UI_UITEXT_H */
