#ifndef UI_UITEXTSCROLL_H
#define UI_UITEXTSCROLL_H

#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"

// A scrolling block of text lines. Only the methods used by decompiled code are declared.
class cUITextScroll : public cUIThing {
public:
    void addUnicodeStringByID(unsigned int stringID);
    void clearBuffer();
    void setUnicodeStringWrap(const unsigned short* text);
    void addUnicodeStringWrap(const unsigned short* text);

    /* 0x74 */ char Unknown74[0x4C];
    /* 0xC0 */ unsigned int mStringID; // 0xD8 in the PSP build
};

#endif /* UI_UITEXTSCROLL_H */
