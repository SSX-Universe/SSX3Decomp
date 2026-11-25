#ifndef UI_UILISTBOX_H
#define UI_UILISTBOX_H

#include "common.h"
#include "ui/uithing.h"

class cFont;

// A list of selectable text lines. Derives from cUIThing; only the members used by decompiled code are
// declared.
class cUIListBox : public cUIThing {
public:
    cFont* getFont();

    struct tAttrListBox {
        unsigned char mFont : 2;
        unsigned char mShadow : 1;
        unsigned char mUnicode : 1;
        unsigned char mCallback : 1;
        unsigned char mStaticColour : 1;
    };

    /* 0x74 */ tAttrListBox mAttrListBox;
};

#endif /* UI_UILISTBOX_H */
