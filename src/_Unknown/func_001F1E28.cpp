#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_001F1E28", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiifPCciPC8t2VectorT8PC5tARGBP5tRectii);
#ifdef SKIP_ASM
// Draws text between two HUD elements (PSP name and signature): blend 0 is element idx1 and 1 element idx2, with
// the position, the scale and (without a colour) the colour interpolated; the end colour fades out. 127 for alignX
// or alignY takes the element pivots. The layer is element 26s.
void cOVStateHUD1P::renderText(cFont* font, const tHUDDef* defs, int idx1, int idx2, float blend, const char* str,
                               int reflect, const t2Vector* scaleMul, const t2Vector* posOff, const tARGB* color,
                               tRect* rect, int alignX, int alignY)
{
    t2Vector scale;
    tRect extent;
    t2Vector pos1;
    t2Vector esc1;
    t2Vector pos2;
    t2Vector esc2;
    t2Vector out1;
    t2Vector out2;
    t2Vector size1;
    t2Vector size2;
    t2Vector resEsc;
    t2Vector resPos;
    t2Vector dEsc;
    scale.x = 1.0f;
    scale.y = 1.0f;
    font->Scale.x = font->BaseScale.x;
    font->Scale.y = font->BaseScale.y;
    font->textExtent(font->Scale.x, font->Scale.y, str, &extent, false);
    const tHUDDef* startDef = &defs[idx1];
    startDef->getPos(pos1);
    startDef->getScale(esc1);
    if (scaleMul != 0) {
        esc1.x *= scaleMul->x;
        esc1.y *= scaleMul->y;
    }
    const tHUDDef* endDef = &defs[idx2];
    endDef->getPos(pos2);
    endDef->getScale(esc2);
    if (scaleMul != 0) {
        esc2.x *= scaleMul->x;
        esc2.y *= scaleMul->y;
    }
    size1.x = extent.W * esc1.x;
    size1.y = extent.H * esc1.y;
    size2.x = extent.W * esc2.x;
    size2.y = extent.H * esc2.y;
    int ax1 = (alignX == 127) ? startDef->pivotX : (signed char)alignX;
    int ay1 = (alignY == 127) ? defs[idx1].pivotY : (signed char)alignY;
    int ax2 = (alignX == 127) ? defs[idx2].pivotX : (signed char)alignX;
    int ay2 = (alignY == 127) ? defs[idx2].pivotY : (signed char)alignY;
    calcElemPos(out1, pos1, size1, scale, ax1, ay1, reflect);
    calcElemPos(out2, pos2, size2, scale, ax2, ay2, reflect);
    dEsc.x = esc2.x - esc1.x;
    dEsc.y = esc2.y - esc1.y;
    {
        t2Vector dOutT;
        t2Vector dOut;
        dOut.x = out2.x - out1.x;
        dOut.y = out2.y - out1.y;
        dOutT.x = dOut.x * blend;
        dOutT.y = dOut.y * blend;
        resPos.x = dOutT.x + out1.x;
        resPos.y = dOutT.y + out1.y;
        resEsc.x = dEsc.x * blend + esc1.x;
        resEsc.y = dEsc.y * blend + esc1.y;
    }
    if (posOff != 0) {
        resPos.x = resPos.x + posOff->x;
        resPos.y = resPos.y + posOff->y;
    }
    if (rect != 0) {
        rect->X = resPos.x;
        rect->Y = resPos.y;
        rect->W = extent.W * resEsc.x;
        rect->H = extent.H * resEsc.y;
    }
    tARGB col;
    if (color == 0) {
        t4Vector startColour;
        t4Vector endColour;
        defs[idx1].getColour(startColour);
        defs[idx2].getColour(endColour);
        endColour.w = 0.0f;
        t4Vector blended = (endColour - startColour) * blend + startColour;
        col = tARGB(blended.w, blended.x, blended.y, blended.z);
    } else {
        col = *color;
        col.A = col.A * (1.0f - blend);
    }
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[26].layer);
    font->Color = col;
    float baseScaleX = font->BaseScale.x;
    float blendScaleX = resEsc.x;
    float blendScaleY = resEsc.y;
    float baseScaleY = font->BaseScale.y;
    font->Scale.y = baseScaleY * blendScaleY;
    font->Scale.x = baseScaleX * blendScaleX;
    font->text(resPos.x, resPos.y, str);
    font->Scale.x = font->BaseScale.x * scale.x;
    font->Scale.y = font->BaseScale.y * scale.y;
}
#endif
