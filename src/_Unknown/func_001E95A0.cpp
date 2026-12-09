#include "common.h"
#include "fe/textpictline.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_001E95A0", drawTextPictLine__FP13tTextPictLineG8t2VectorRC8t2VectorRC5tARGBii);
#ifdef SKIP_ASM
void drawTextPictLine(tTextPictLine* line, t2Vector pos, const t2Vector& scale, const tARGB& colour, int alignX,
                      int alignY)
{
    if (line->numElems) {
        tARGB saved = line->pFont->ShadowColor;
        tARGB shadow = saved;
        shadow.A = shadow.A * colour.A;
        t2Vector fontScale(line->fontScaleBase.x * scale.x, line->fontScaleBase.y * scale.y);
        line->pFont->setScale(fontScale);
        line->pFont->Color = colour;
        line->pFont->ShadowColor = shadow;
        if (alignX == 0) {
            pos.x -= scale.x * line->width * 0.5f;
        } else if (alignX > 0) {
            pos.x -= scale.x * line->width;
        }
        if (alignY == 0) {
            pos.y -= scale.y * line->height * 0.5f;
        } else if (alignY > 0) {
            pos.y -= scale.y * line->height;
        }
        float midY = pos.y + scale.y * line->height * 0.5f;
        float fontY = line->fontOffsetY * scale.y;
        tUnknownMenuVertex verts[4];
        for (int i = 0; i < 4; i++) {
            verts[i].A = static_cast<int>(colour.A * 128.0f);
            verts[i].R = static_cast<int>(colour.R * 128.0f);
            verts[i].G = static_cast<int>(colour.G * 128.0f);
            verts[i].B = static_cast<int>(colour.B * 128.0f);
            verts[i].Uv.z = 1.0f;
        }
        tTextPictElemSpec* elem = line->elems;
        for (int i = 0; i < line->numElems; i++, elem++) {
            if ((i ^ 1) & 1) {
                if (*elem->text) {
                    line->pFont->text(pos.x, pos.y + fontY, elem->text);
                    pos.x += scale.x * elem->width;
                }
            } else {
                const tUnknownTextPict* pict = elem->pict;
                t2Vector size(pict->width * scale.x, pict->height * scale.y);
                float top = midY - size.y * 0.5f;
                float bottom = top + size.y;
                verts[0].Uv.x = pict->uv0.x;
                verts[0].Uv.y = pict->uv0.y;
                verts[1].Uv.x = pict->uv1.x;
                verts[1].Uv.y = pict->uv0.y;
                verts[2].Uv.x = pict->uv0.x;
                verts[2].Uv.y = pict->uv1.y;
                verts[3].Uv.x = pict->uv1.x;
                verts[3].Uv.y = pict->uv1.y;
                verts[0].Position = t4Vector(pos.x, top, 0.0f, 1.0f);
                verts[1].Position = t4Vector(pos.x + size.x, top, 0.0f, 1.0f);
                verts[2].Position = t4Vector(pos.x, bottom, 0.0f, 1.0f);
                verts[3].Position = t4Vector(pos.x + size.x, bottom, 0.0f, 1.0f);
                cGraphicsMan::TheGraphicsMan->CurrentDrawState()->m_textureState.m_texid[0] = pict->texId;
                cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
                pos.x += size.x;
            }
        }
        line->pFont->ShadowColor = saved;
        line->pFont->setScale(t2Vector(1.0f, 1.0f));
    }
}
#endif
