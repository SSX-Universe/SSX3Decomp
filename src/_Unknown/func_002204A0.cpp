#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "util/menu.h"
#include "ui/uiengine.h"

INCLUDE_ASM("_Unknown/func_002204A0", func_002204A0__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb);
#ifdef SKIP_ASM
// The big radio text colours: lines past the song lines, the first line and the other song lines (runtime-initialised
// tARGB globals in .bss, not yet named).
extern const tARGB D_004C86E8;
extern const tARGB D_004C86A8;
extern const tARGB D_004C86C8;

// Draws the big radio box at HUD element 60: the background (the left, middle and right pieces of mpGenTexElem[20]
// to [22]), sliding in while mBigRadioBkgdAnimFrame is under 1, then the text lines, the first one in the HUD
// font, aligned by the element's pivotX.
void cOVStateHUD1P::func_002204A0(const tHUDDef* defs, bool sideways)
{
    t2Vector one;
    tARGB colour;
    t2Vector pos;
    t2Vector scale;
    t2Vector size;
    t2Vector box;
    float invScale = 1.0f / cGraphicsMan::TheGraphicsMan->GetTVDisplayFormat().mfTVYScale;
    const tHUDDef* def = &defs[60];
    one.x = 1.0f;
    one.y = 1.0f;
    def->getPos(pos);
    def->getScale(scale);
    scale.y *= invScale;
    int alignX = def->pivotX;
    int layer = def->layer;
    size = mBigRadioBkgdSize;
    size.y *= invScale;
    calcElemPos(box, pos, size, one, alignX, def->pivotY, 0);
    if (mBigRadioBkgdAnimFrame < 1.0f) {
        float k = 1.0f - mBigRadioBkgdAnimFrame;
        k = k * k;
        if (sideways) {
            box.x -= k * (box.x + 30.0f + size.x);
        } else {
            box.y += k * (510.0f - box.y);
        }
    }
    defs[60].getColour(colour);

    {
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].A = 0x80;
        verts[i].R = 0x80;
        verts[i].G = 0x80;
        verts[i].B = 0x80;
        verts[i].Uv.z = 1.0f;
    }
    float widths[3] = {42.0f, size.x - 56.0f, 14.0f};
    float bottom = box.y + size.y;
    t2Vector corner = box;
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer);
    for (int i = 0; i < 3; i++) {
        cTextureElement* texture = mpGenTexElem[20 + i];
        float x1 = corner.x + widths[i];
        verts[0].Position = t4Vector(corner.x, corner.y, 0.0f, 1.0f);
        verts[1].Position = t4Vector(x1, corner.y, 0.0f, 1.0f);
        verts[2].Position = t4Vector(corner.x, bottom, 0.0f, 1.0f);
        verts[3].Position = t4Vector(x1, bottom, 0.0f, 1.0f);
        verts[0].Uv.x = texture->mLeft;
        verts[0].Uv.y = texture->mTop;
        verts[1].Uv.x = texture->mRight;
        verts[1].Uv.y = texture->mTop;
        verts[2].Uv.x = texture->mLeft;
        verts[2].Uv.y = texture->mBottom;
        verts[3].Uv.x = texture->mRight;
        verts[3].Uv.y = texture->mBottom;
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
        corner.x = x1;
    }
    }

    t2Vector noShadow(0.0f, 0.0f);
    mpHUDFont->setScale(scale);
    Unknown428->setScale(scale * 0.7500171661f);
    mpHUDFont->setShadowOffset(noShadow);
    Unknown428->setShadowOffset(noShadow);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer + 2);
    box.y += 14.00235653f;
    for (int i = 0; i < mBigRadioTextLinesNum; i++) {
        cFont* font = Unknown428;
        if (i > mBigRadioTextLineSongIndexMax) {
            colour = D_004C86E8;
        } else if (i == 0) {
            font = mpHUDFont;
            colour = D_004C86A8;
        } else {
            colour = D_004C86C8;
        }
        colour.A *= mBigRadioTextAnimFrame;
        font->setColor(colour);
        if (alignX < 0) {
            font->text(box.x + 20.0f, box.y, mBigRadioText[i].text);
        } else if (alignX > 0) {
            font->text(box.x - 20.0f - mBigRadioText[i].width, box.y, mBigRadioText[i].text);
        } else {
            font->text(box.x + (size.x - mBigRadioText[i].width) * 0.5f, box.y, mBigRadioText[i].text);
        }
        box.y += mBigRadioText[i].height * invScale;
    }
    t2Vector shadow(2.0f, 2.0f);
    mpHUDFont->setShadowOffset(shadow);
    Unknown428->setShadowOffset(shadow);
}
#endif
