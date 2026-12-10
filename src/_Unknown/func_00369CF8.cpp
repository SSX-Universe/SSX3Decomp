#include "common.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_00369CF8", RenderIndexedTriList__12cGraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector);
#ifdef SKIP_ASM
// A component read through a reference (the PSP's t2vect::x() and y() return float&; no PS2 source name).
static inline const float& component(const float& value)
{
    return value;
}

// Draws an indexed triangle list one triangle at a time as a three-vertex strip. Each vertex is the indexed position
// moved by offset, with the indexed colour halved and the indexed texture coordinates (0, 0 without uvs).
void cGraphicsMan::RenderIndexedTriList(int numTriangles, int numVertices, const unsigned char* triangles,
                                        const t3Vector* positions, const t2Vector* uvs, const tARGB* colours,
                                        const t3Vector& offset)
{
    tUnknownMenuVertex verts[3];
    verts[2].Uv.z = 1.0f;
    verts[1].Uv.z = 1.0f;
    verts[0].Uv.z = 1.0f;
    if (uvs) {
        for (int i = 0; i < numTriangles; i++) {
            for (int j = 0; j < 3; j++) {
                int index = triangles[j];
                verts[j].Position = t4Vector(positions[index] + offset, 1.0f);
                verts[j].A = static_cast<int>(colours[index].A * 0.5f);
                verts[j].R = static_cast<int>(colours[index].R * 0.5f);
                verts[j].G = static_cast<int>(colours[index].G * 0.5f);
                verts[j].B = static_cast<int>(colours[index].B * 0.5f);
                verts[j].Uv.x = component(uvs[index].x);
                verts[j].Uv.y = component(uvs[index].y);
            }
            triangles += 3;
            UnknownVirtual71(3, verts, 0);
        }
    } else {
        for (int i = 0; i < numTriangles; i++) {
            for (int j = 0; j < 3; j++) {
                int index = triangles[j];
                verts[j].Position = t4Vector(positions[index] + offset, 1.0f);
                verts[j].A = static_cast<int>(colours[index].A * 0.5f);
                verts[j].R = static_cast<int>(colours[index].R * 0.5f);
                verts[j].G = static_cast<int>(colours[index].G * 0.5f);
                verts[j].B = static_cast<int>(colours[index].B * 0.5f);
                verts[j].Uv.z = 1.0f;
                verts[j].Uv.x = 0.0f;
                verts[j].Uv.y = 0.0f;
            }
            triangles += 3;
            UnknownVirtual71(3, verts, 0);
        }
    }
}
#endif
