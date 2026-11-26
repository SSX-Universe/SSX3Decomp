#ifndef UI_UITEXTSCROLL_H
#define UI_UITEXTSCROLL_H

#include "common.h"

// A scrolling block of text lines. Only the methods used by decompiled code are declared.
class cUITextScroll {
public:
    void clearBuffer();
    void setUnicodeStringWrap(const unsigned short* text);
    void addUnicodeStringWrap(const unsigned short* text);
};

#endif /* UI_UITEXTSCROLL_H */
