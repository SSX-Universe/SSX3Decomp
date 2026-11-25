#ifndef UI_UITEXT_H
#define UI_UITEXT_H

#include "common.h"
#include "ui/uithing.h"

// A text widget. Derives from cUIThing in the PSP build; the base isn't declared yet, so its members are
// padding here. The PS2 offsets are 0xC (attributes) and 0x18 (the rest) lower than the PSP ones.
// Converts an ASCII string to UTF-16 (ui/uiengine).
void UIAsciiToUnicode(unsigned short* dest, const char* src);

class cFont;

class cUIText : public cUIThing {
public:
    virtual char getType();
    virtual void setShadow(bool shadow);
    virtual void setUnicode(bool unicode);
    virtual void setUseStaticColour(bool use);
    virtual void setUseDisabledColour(bool use);

    void setUnicodeStringByID(unsigned int stringID);
    // Size 4 on PS2.
    struct tAttrText {
        unsigned int mFont : 2;
        unsigned int mShadow : 1;
        unsigned int mUnicode : 1;
        unsigned int mStaticColour : 1;
        unsigned int mDisabledColour : 1;
        unsigned int mEllipses : 1;
    };

    bool isUnicode() const { return mAttrText.mUnicode; }

    cFont* getFont();
    void deleteText();
    char getNumTextLines();
    void setAsciiStringPrivate(const char* string);
    void setUnicodeStringPrivate(const unsigned short* string);
    const char* getAsciiString() const;
    const unsigned short* getUnicodeString() const;
    void setAsciiString(const char* string);
    void setUnicodeString(const unsigned short* string);

    /* 0x74 */ tAttrText mAttrText;
    /* 0x78 */ char Unknown78[0x30]; // mShadowColour, mStaticColour, mDisabledColour
    /* 0xA8 */ int mNumLines;
    /* 0xAC */ unsigned short** mpLineOffset;
    /* 0xB0 */ unsigned int mStringID;
    /* 0xB4 */ unsigned short* mpString; // a char string unless mAttrText.mUnicode
};

#endif /* UI_UITEXT_H */
