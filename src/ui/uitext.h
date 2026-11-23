#ifndef UI_UITEXT_H
#define UI_UITEXT_H

#include "common.h"

// A text widget. Derives from cUIThing in the PSP build; the base isn't declared yet, so its members are
// padding here. The PS2 offsets are 0xC (attributes) and 0x18 (the rest) lower than the PSP ones.
class cUIText {
public:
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

    void deleteText();
    char getNumTextLines();
    void setAsciiStringPrivate(const char* string);
    void setUnicodeStringPrivate(const unsigned short* string);
    const char* getAsciiString() const;
    const unsigned short* getUnicodeString() const;
    void setAsciiString(const char* string);
    void setUnicodeString(const unsigned short* string);

    /* 0x00 */ char Unknown00[0x74];
    /* 0x74 */ tAttrText mAttrText;
    /* 0x78 */ char Unknown78[0x30]; // mShadowColour, mStaticColour, mDisabledColour
    /* 0xA8 */ int mNumLines;
    /* 0xAC */ unsigned short** mpLineOffset;
    /* 0xB0 */ unsigned int mStringID;
    /* 0xB4 */ unsigned short* mpString; // a char string unless mAttrText.mUnicode
};

#endif /* UI_UITEXT_H */
