#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "ui/uiengine.h"
#include "util/menu.h"
#include "render/font.h"
#include "string.h"

INCLUDE_ASM("_Unknown/cOVStateHUD1P", __13cOVStateHUD1PP9cUIEnginei);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P(cUIEngine* engine, int unknown) : cUIState(engine), Unknown3D4(0), Unknown3D8(0)
{
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onCreateScreen__13cOVStateHUD1P);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onUpdate__13cOVStateHUD1P);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", handleEvent__13cOVStateHUD1PiPv);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onRender2D__13cOVStateHUD1P);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", calcElemPos__13cOVStateHUD1PR8t2VectorRC8t2VectorN22iii);
#ifdef SKIP_ASM
// Places an element: works out its left edge and top edge from its position, size, scale and alignment.
void cOVStateHUD1P::calcElemPos(t2Vector& out, const t2Vector& pos, const t2Vector& size, const t2Vector& scale,
                                int alignX, int alignY, int flags)
{
    out.x = calcElemPosX(pos.x, size.x, scale.x, alignX, flags);
    out.y = calcElemPosY(pos.y, size.y, scale.y, alignY);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderBitmap__13cOVStateHUD1PP15cTextureElementRC8t2VectorN22RC5tARGB);
#ifdef SKIP_ASM
// Draws the texture's rectangle of the bank texture as a quad of size times scale at pos, in colour.
void cOVStateHUD1P::renderBitmap(cTextureElement* texture, const t2Vector& pos, const t2Vector& size,
                                 const t2Vector& scale, const tARGB& colour)
{
    if (texture == 0) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].A = static_cast<int>(colour.A * 128.0f);
        verts[i].R = static_cast<int>(colour.R * 128.0f);
        verts[i].G = static_cast<int>(colour.G * 128.0f);
        verts[i].B = static_cast<int>(colour.B * 128.0f);
        verts[i].Uv.z = 1.0f;
    }
    float x1 = pos.x + size.x * scale.x;
    float y1 = pos.y + size.y * scale.y;
    verts[0].Uv.x = texture->mLeft;
    verts[0].Uv.y = texture->mTop;
    verts[1].Uv.x = texture->mRight;
    verts[1].Uv.y = texture->mTop;
    verts[2].Uv.x = texture->mLeft;
    verts[2].Uv.y = texture->mBottom;
    verts[3].Uv.x = texture->mRight;
    verts[3].Uv.y = texture->mBottom;
    verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
    verts[1].Position = t4Vector(x1, pos.y, 0.0f, 1.0f);
    verts[2].Position = t4Vector(pos.x, y1, 0.0f, 1.0f);
    verts[3].Position = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderQuad__13cOVStateHUD1PRC8t2VectorN21RC5tARGB);
#ifdef SKIP_ASM
// Untextured: clears texture stage 0, then draws the four corners of size times scale from pos.
void cOVStateHUD1P::renderQuad(const t2Vector& pos, const t2Vector& size, const t2Vector& scale, const tARGB& colour)
{
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].A = static_cast<int>(colour.A * 128.0f);
        verts[i].R = static_cast<int>(colour.R * 255.0f);
        verts[i].G = static_cast<int>(colour.G * 255.0f);
        verts[i].B = static_cast<int>(colour.B * 255.0f);
        verts[i].Uv.z = 1.0f;
    }
    float x1 = pos.x + size.x * scale.x;
    float y1 = pos.y + size.y * scale.y;
    verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
    verts[1].Position = t4Vector(x1, pos.y, 0.0f, 1.0f);
    verts[2].Position = t4Vector(pos.x, y1, 0.0f, 1.0f);
    verts[3].Position = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderExplodeText__13cOVStateHUD1PPCcfP5cFontff);
#ifdef SKIP_ASM
// Draws text one character at a time, each pushed away from the middle of the string by t times an offset made
// from its position and character code, so the text flies apart as t grows.
void cOVStateHUD1P::renderExplodeText(const char* text, float t, cFont* font, float x, float y)
{
    t2Vector scale = font->getScale();
    int len = strlen(text);
    char ch[2];
    ch[1] = 0;
    for (int i = 0; i < len; i++) {
        ch[0] = text[i];
        bool left = false;
        int dist = i - (len >> 1);
        if (dist == 0) {
            dist++;
        } else if (dist < 0) {
            left = true;
            dist = -dist;
        }
        float dx = (dist * (ch[0] & 0xF) * 4) & 0x7F;
        float dy = -(float)(((dist + dist) * ((ch[0] & 0x7F) >> 1) * 5) & 0x7F);
        if (left) {
            dx = -dx;
        }
        font->text(x + t * dx, y + t * dy, ch);
        const tGlyph* glyph = font->findChar(ch[0]);
        x += (glyph->xoffset + glyph->width) * scale.x;
    }
}
#endif
