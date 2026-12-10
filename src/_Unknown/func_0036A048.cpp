#include "common.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"

INCLUDE_ASM("_Unknown/func_0036A048", func_0036A048__12cGraphicsManRC8t4MatrixRC5tARGBi);
#ifdef SKIP_ASM
// The vector times the matrix (a VU0 multiply: the four rows scaled by x, y, z and w and summed).
static inline t4Vector MultiplyMatrix(const t4Matrix* m, const t4Vector& v)
{
    t4Vector r;
    __asm__("lqc2         $vf8, %1
"
            "lqc2         $vf4, 0x0(%2)
"
            "lqc2         $vf5, 0x10(%2)
"
            "lqc2         $vf6, 0x20(%2)
"
            "lqc2         $vf7, 0x30(%2)
"
            "vmulax.xyzw  ACC, $vf4, $vf8x
"
            "vmadday.xyzw ACC, $vf5, $vf8y
"
            "vmaddaz.xyzw ACC, $vf6, $vf8z
"
            "vmaddw.xyzw  $vf12, $vf7, $vf8w
"
            "sqc2         $vf12, %0
"
            : "=m"(r)
            : "m"(v), "r"(m)
            : "memory");
    return r;
}

// Draws a cubic as a strip of count points through RenderLineStrip: point i is (t^3, t^2, t, 1) times the matrix at
// t = i / (count - 1), all with texture coordinates (0, 0, 1) and the colour scaled by 128 (devvy: RenderSpline).
void cGraphicsMan::func_0036A048(const t4Matrix& matrix, const tARGB& colour, int count)
{
    float step = 1.0f / ((float)count - 1.0f);
    int red = (int)(colour.R * 128.0f);
    int green = (int)(colour.G * 128.0f);
    int blue = (int)(colour.B * 128.0f);
    int alpha = (int)(colour.A * 128.0f);
    float t = 0.0f;
    t4Vector pos;
    tBxVertex verts[20];
    for (int i = 0; i < count; i++) {
        float t2 = t * t;
        pos = MultiplyMatrix(&matrix, t4Vector(t * t2, t2, t, 1.0f));
        verts[i].u = 0.0f;
        verts[i].v = 0.0f;
        verts[i].one = 1.0f;
        verts[i].r = red;
        verts[i].g = green;
        verts[i].b = blue;
        verts[i].a = alpha;
        verts[i].p = pos;
        t += step;
    }
    RenderLineStrip(count, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
