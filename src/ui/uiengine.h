#ifndef UI_UIENGINE_H
#define UI_UIENGINE_H

#include "common.h"

// One texture rectangle in a UI texture bank. Size 0x20.
class cTextureElement {
public:
    /* 0x00 */ int mSourceShape;
    /* 0x04 */ float mWidth;
    /* 0x08 */ float mHeight;
    /* 0x0C */ float mTop;
    /* 0x10 */ float mLeft;
    /* 0x14 */ float mRight;
    /* 0x18 */ float mBottom;
    /* 0x1C */ unsigned int mHashID;
};

// The UI's textures. Same layout as the PSP build. Only the members used by decompiled code are declared.
class cUITextureBank {
public:
    cTextureElement* getElementByHashname(unsigned int hash);

    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ cTextureElement* mpElements;
    /* 0x10 */ int mNumElements;
};

#endif /* UI_UIENGINE_H */
