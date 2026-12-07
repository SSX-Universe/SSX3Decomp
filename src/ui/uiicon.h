#ifndef UI_UIICON_H
#define UI_UIICON_H

#include "common.h"
#include "ui/uithing.h"

class cTextureElement;

// A UI element that draws a texture from the engine's texture bank. The PSP build has the members 0xC
// bytes further on. Only the members used by decompiled code are declared.
class cUIIcon : public cUIThing {
public:
    // PSP name; its constructor is out of line (fe/ovstatehud).
    struct tAttrIcon {
        tAttrIcon();
        unsigned char mIconTiled : 1;
        unsigned char mIconFlip : 1;
        unsigned char mIconRotate : 2;
    };

    virtual ~cUIIcon();
    virtual char getType();

    // Inline in the PSP build too.
    cUIIcon(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
    {
        mTextureID = -1;
        mpTextureElem = 0;
    }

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

    /* 0x74 */ tAttrIcon mAttrIcon;
    /* 0x78 */ int mTextureID;
    /* 0x7C */ const cTextureElement* mpTextureElem;
    /* 0x80 */ t2Vector mTileUV;
};

#endif /* UI_UIICON_H */
