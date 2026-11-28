#ifndef UI_UITEXTSCROLL_H
#define UI_UITEXTSCROLL_H

#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"

class cFont;

// A scrolling block of text lines. Only the methods used by decompiled code are declared.
class cUITextScroll : public cUIThing {
public:
    void addUnicodeStringByID(unsigned int stringID);
    cFont* getFont();
    void setInputMap(char map);
    void clearBuffer();
    unsigned short allocLine();
    void addUnicodeString(const unsigned short* text);
    void setUnicodeStringWrap(const unsigned short* text);
    void addUnicodeStringWrap(const unsigned short* text);

    /* 0x74 */ char Unknown74[0x14];
    /* 0x88 */ char mInputMap[4];
    /* 0x8C */ char Unknown8C[0x30];
    /* 0xBC */ unsigned short** mpLineOffset; // 0xD4 in the PSP build
    /* 0xC0 */ unsigned int mStringID; // 0xD8 in the PSP build
    /* 0xC4 */ unsigned short mSelectedIndex;
    /* 0xC6 */ unsigned short mLinesOffset;
    /* 0xC8 */ unsigned short mLineSize;
};

#endif /* UI_UITEXTSCROLL_H */
