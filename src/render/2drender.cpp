#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderRC8t2VectorT1RC5tARGBf);
#ifdef SKIP_ASM
// A quad of four copies of one vertex: the colour scaled to 0-255 (alpha to 0-128), the corners and UVs per copy.
void c2DRender::drawRect(const t2Vector& min, const t2Vector& max, const tARGB& colour, float z)
{
    tUnknownMenuVertex vertices[4];
    vertices[0].Uv.z = 1.0f;
    vertices[0].R = (int)(colour.R * 255.0f);
    vertices[0].G = (int)(colour.G * 255.0f);
    vertices[0].B = (int)(colour.B * 255.0f);
    vertices[0].A = (int)(colour.A * 128.0f);
    vertices[0].Position = t4Vector(min, z, 1.0f);
    vertices[3] = vertices[0];
    vertices[2] = vertices[0];
    vertices[1] = vertices[0];
    vertices[3].Position.x = max.x;
    vertices[1].Position.x = max.x;
    vertices[3].Position.y = max.y;
    vertices[2].Position.y = max.y;
    float u0 = 0.0f;
    float u1 = 1.0f;
    vertices[0].Uv.y = u0;
    vertices[0].Uv.x = u0;
    vertices[1].Uv.x = u1;
    vertices[1].Uv.y = u0;
    vertices[2].Uv.x = u0;
    vertices[2].Uv.y = u1;
    vertices[3].Uv.x = u1;
    vertices[3].Uv.y = u1;
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
}
#endif

