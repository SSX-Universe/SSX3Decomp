#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "ui/uiengine.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_001F1190", renderBitmap__13cOVStateHUD1PP15cTextureElementRC8t2VectorN22RC5tARGB);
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
