#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_001F22E8", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCUsiPC8t2VectorT6PC5tARGBP5tRectii);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderText(cFont* font, const tHUDDef* defs, int idx, const unsigned short* str, int reflect,
                               const t2Vector* scaleMul, const t2Vector* posOff, const tARGB* color, tRect* rect,
                               int alignX, int alignY)
{
    t2Vector one(1.0f, 1.0f);
    t2Vector pos;
    t2Vector scale;
    tRect extent;
    t2Vector at;
    const tHUDDef* def = &defs[idx];
    def->getPos(pos);
    def->getScale(scale);
    if (scaleMul != 0) {
        scale.x *= scaleMul->x;
        scale.y *= scaleMul->y;
    }
    font->setScale(scale);
    font->textExtent(str, &extent, false);
    int ax = (alignX == 127) ? def->pivotX : alignX;
    int ay = (alignY == 127) ? defs[idx].pivotY : alignY;
    calcElemPos(at, pos, t2Vector(extent.W, extent.H), one, ax, ay, reflect);
    if (posOff != 0) {
        at.x += posOff->x;
        at.y += posOff->y;
    }
    if (rect != 0) {
        rect->X = at.x;
        rect->Y = at.y;
        rect->W = extent.W;
        rect->H = extent.H;
    }
    tARGB colour;
    if (color == 0) {
        defs[idx].getColour(colour);
    } else {
        colour = *color;
    }
    tARGB shadow(colour.A, 0.0f, 0.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[idx].layer);
    font->setColor(colour);
    font->ShadowColor = shadow;
    font->text(at.x, at.y, str);
    font->ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    font->setScale(one);
}
#endif
