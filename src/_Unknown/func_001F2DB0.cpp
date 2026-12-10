#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_001F2DB0", renderMultiText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCUsiP5tRect);
#ifdef SKIP_ASM
// Moves v back by half of size (pivot 0) or all of it (pivot above 0).
static inline float alignPos(float v, int pivot, float size)
{
    if (pivot == 0) {
        v -= size * 0.5f;
    } else if (pivot > 0) {
        v -= size;
    }
    return v;
}

// The unsigned short (wide text) overload of the one above, except that the wrap width is always element 29's.
// Draws str wrapped to element idx's width (up to five lines of 50 characters, cut with the fefont font at the
// element's scale), stacked from the element's place by its pivots; bit 0 of reflect mirrors x about 640 and,
// without bit 1, flips the x pivot. rect, when given, gets the leftmost x, the top, the widest line and the
// height. PSP name and signature.
void cOVStateHUD1P::renderMultiText(cFont* font, const tHUDDef* defs, int idx, const unsigned short* str, int reflect,
                                    tRect* rect)
{
    t2Vector size;
    t2Vector pos;
    t2Vector scale;
    unsigned short lines[5][50];
    tARGB colour;
    t2Vector one;
    int count = 0;
    defs[29].getSize(size, 0);
    const tHUDDef* def = &defs[idx];
    def->getPos(pos);
    def->getScale(scale);
    Unknown428->setScale(scale);
    const unsigned short* rest = str;
    while (rest != 0) {
        rest = Unknown428->textSmartLimit(Unknown428->Scale.x, rest, size.x, lines[count], 50);
        count++;
    }
    defs[idx].getColour(colour);
    font->setColor(colour);
    float lines_f = count;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[idx].layer);
    float lineHeight = font->MaxCharHeight * font->BaseScale.y * scale.y;
    float height = lineHeight * lines_f;
    float y = alignPos(pos.y, defs[idx].pivotY, height);
    if (rect != 0) {
        rect->X = 65536.0f;
        rect->Y = y;
        rect->W = 0.0f;
        rect->H = height;
    }
    int i = 0;
    if (count > 0) {
        do {
            unsigned short* line = lines[i];
            float width = font->textExtent(font->Scale.x, font->Scale.y, line, 0, false);
            float x = pos.x;
            int alignX = defs[idx].pivotX;
            if (reflect & 1) {
                x = 640.0f - x;
                if (!(reflect & 2)) {
                    alignX = -alignX;
                }
            }
            if (alignX == 0) {
                x -= width * 0.5f;
            } else if (alignX > 0) {
                x -= width;
            }
            font->text(x, y, line);
            if (rect != 0) {
                if (x < rect->X) {
                    rect->X = x;
                }
                if (rect->W < width) {
                    rect->W = width;
                }
            }
            y += lineHeight;
        } while (++i < count);
    }
    one.x = 1.0f;
    one.y = 1.0f;
    font->setScale(one);
}
#endif
