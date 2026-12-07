#ifndef UI_UIICON_H
#define UI_UIICON_H

#include "common.h"
#include "ui/uithing.h"

class cTextureElement;

// An icon's record in the screen data (PSP layout).
struct tUIIcon : public tUIBaseObject {
    /* 0x20 */ unsigned int mIconFlags; // bits 0-1: rotation; bit 2: flip
    /* 0x24 */ unsigned int mTextureID; // the texture's name hash
    /* 0x28 */ unsigned short mTiledU;  // hundredths
    /* 0x2A */ unsigned short mTiledV;
};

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
    virtual void setUIData(tUIBaseObject* data);

    // Inline in the PSP build too.
    cUIIcon(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent)
    {
        mTextureID = -1;
        mpTextureElem = 0;
    }

    void setTextureByHashValue(int hashValue);
    void setTileUV(float u, float v) { mTileUV = t2Vector(u, v); } // PSP name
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
