#include "common.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "visualfx/transitions.h"

INCLUDE_ASM("_Unknown/func_002EBF48", InitVertex__FR9tBxVertexffRC5tARGB);
#ifdef SKIP_ASM
void InitVertex(tBxVertex& vertex, float x, float y, const tARGB& colour)
{
    if (D_004A5B80->m_currentDrawState->m_textureState.m_texid[0] != -1) {
        vertex.r = static_cast<int>(colour.R * 128.0f);
        vertex.g = static_cast<int>(colour.G * 128.0f);
        vertex.b = static_cast<int>(colour.B * 128.0f);
        vertex.a = static_cast<int>(colour.A * 128.0f);
    } else {
        vertex.r = static_cast<int>(colour.R * 255.0f);
        vertex.g = static_cast<int>(colour.G * 255.0f);
        vertex.b = static_cast<int>(colour.B * 255.0f);
        vertex.a = static_cast<int>(colour.A * 128.0f);
    }
    vertex.one = 1.0f;
    vertex.p = t4Vector(x, y, 0.0f, 1.0f);
    vertex.u = gUStart + gUWidth * (1.0f / 640.0f) * x;
    vertex.v = gVStart + gVHeight * (1.0f / 480.0f) * y;
}
#endif
