#ifndef UI_UITEXTSCROLL_H
#define UI_UITEXTSCROLL_H

#include "common.h"
#include "argb.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "argb.h"

class cFont;

// A scrolling block of text lines. Only the methods used by decompiled code are declared.
class cUITextScroll : public cUIThing {
public:
    void addUnicodeStringByID(unsigned int stringID);
    void func_003A19F8(const char* text); // adds an ASCII string (unnamed)
    void func_003A1F90(int unknown);      // unnamed
    virtual void updateLocale();
    cFont* getFont();
    void setInputMap(char map);
    void clearBuffer();
    unsigned short allocLine();
    void addUnicodeString(const unsigned short* text);
    void setUnicodeStringWrap(const unsigned short* text);
    void addUnicodeStringWrap(const unsigned short* text);

    // PSP names; a word on the PS2.
    struct tAttrTextScroll {
        unsigned int mMode : 1; // set for the chat window
        unsigned int mFont : 2;
        unsigned int mShadow : 1;
        unsigned int mUnicode : 1;
        unsigned int mStaticColour : 1;
    };

    // PSP inline.
    bool isChatWindowMode() const { return mAttrTextScroll.mMode; }
    virtual bool onInput(const cUIInput* input);

    /* 0x74 */ tAttrTextScroll mAttrTextScroll;
    /* 0x78 */ char Unknown78[0x10];
    /* 0x88 */ char mInputMap[4]; // the keys that scroll up and down come first
    /* 0x8C */ char Unknown8C[0x1C];
    /* 0xA8 */ tARGB mUnknownA8; // the chat room copies its colour here
    /* 0xB8 */ cUIScrollBar* mpScrollBar;
    /* 0xBC */ unsigned short** mpLineOffset; // 0xD4 in the PSP build
    /* 0xC0 */ unsigned int mStringID; // 0xD8 in the PSP build
    /* 0xC4 */ unsigned short mSelectedIndex;
    /* 0xC6 */ unsigned short mLinesOffset;
    /* 0xC8 */ unsigned short mLineSize;
};

#endif /* UI_UITEXTSCROLL_H */
