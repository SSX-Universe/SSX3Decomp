#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_001F1338", renderQuad__13cOVStateHUD1PRC8t2VectorN21RC5tARGB);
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
