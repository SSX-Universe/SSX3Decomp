#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038ED90", func_0038ED90__9c2DRenderP8t4VectorT1Pf);
#ifdef SKIP_ASM
// Draws a line from start to end in the colour {a, r, g, b} (0 to 1): both vertices get the colour scaled to 0-255
// (alpha to 0-128) and go to the line strip slot with a count of 2 (devvy: c2DRender::drawLine).
void c2DRender::func_0038ED90(t4Vector* start, t4Vector* end, float* colour)
{
    tUnknownMenuVertex verts[2];
    int red = (int)(colour[1] * 255.0f);
    int green = (int)(colour[2] * 255.0f);
    int blue = (int)(colour[3] * 255.0f);
    int alpha = (int)(colour[0] * 128.0f);
    verts[0].Position = *start;
    verts[1].Position = *end;
    verts[1].R = red;
    verts[1].G = green;
    verts[1].B = blue;
    verts[1].A = alpha;
    verts[0].R = red;
    verts[0].G = green;
    verts[0].B = blue;
    verts[0].A = alpha;
    D_004A5B80->RenderLineStrip(2, verts, 0);
}
#endif
