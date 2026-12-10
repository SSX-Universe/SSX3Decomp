#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038E200", func_0038E200__9c2DRenderP18tUnknownMenuVertexPCf);
#ifdef SKIP_ASM
// Sets the four vertex positions of a quad from rect {x, y, w, h} with the corners turned a quarter turn (vertex 0
// bottom left, 1 top left, 2 bottom right, 3 top right), and draws it (devvy: c2DRender::drawRotRect(verts, rect)).
void c2DRender::func_0038E200(tUnknownMenuVertex* verts, const float* rect)
{
    verts[1].Position = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    verts[3].Position = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    verts[0].Position = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    verts[2].Position = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    D_004A5B80->UnknownVirtual71(4, verts, 0);
}
#endif
