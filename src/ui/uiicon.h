#ifndef UI_UIICON_H
#define UI_UIICON_H

#include "common.h"
#include "ui/uithing.h"

class cTextureElement;

// A UI element that draws a texture from the engine's texture bank. The PSP build has the members 0xC
// bytes further on. Only the members used by decompiled code are declared.
class cUIIcon : public cUIThing {
public:
    void setTextureByHashValue(int hashValue);
    void setElement(const cTextureElement* element)
    {
        mTextureID = -1;
        mpTextureElem = element;
    }

    void setTexture(int textureID)
    {
        mTextureID = textureID;
        mpTextureElem = 0;
    }

    /* 0x74 */ char Unknown74[0x4]; // tAttrIcon mAttrIcon
    /* 0x78 */ int mTextureID;
    /* 0x7C */ const cTextureElement* mpTextureElem;
};

#endif /* UI_UIICON_H */
