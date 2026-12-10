#include "common.h"
#include "visualfx/boardtrailfx.h"
#include "render/graphicsman.h"

// One trail's strip, as the graphics manager draws it (PSP layout, size 0x14).
struct BoardTrailInfoT {
    /* 0x00 */ tUnknownBoardTrailVertex** verts;
    /* 0x04 */ int startIndex;
    /* 0x08 */ int stripLength;
    /* 0x0C */ float alphaMultiplier;
    /* 0x10 */ float alphaDelta;
};

INCLUDE_ASM("_Unknown/func_002EA538", renderBoardTrails__FPP13cBoardTrailFXi);
#ifdef SKIP_ASM
// Draws the board trails of several riders in one batch: for each trail with enough samples it builds a strip (the
// vertex rings, where the ring starts, how many segments and the fade step); at most 16 strips go to
// RenderMultipleBoardTrails.
void renderBoardTrails(cBoardTrailFX** trails, int count)
{
    BoardTrailInfoT strips[16];
    int numStrips = 0;
    cGraphicsMan* graphics = cGraphicsMan::getGraphicsMan();

    graphics->PushDrawState();
    if (count > 0) {
        do {
            cBoardTrailFX* trail = *trails;
            int length = trail->BufLen;
            if (length < 2) {
                continue;
            }
            int ringBase = length - 57;
            int start = trail->BufHead - ringBase;
            int segments = length - 2;
            int excess = length - 50;
            if (excess > 0) {
                segments -= excess;
                start += excess;
            }
            if (segments < 2) {
                continue;
            }
            int index = start % 54;
            float fade = 1.0f / static_cast<float>(cBoardTrail::m_NumFadeSegments);
            if (numStrips < 16) {
                strips[numStrips].verts = trail->BufVerts;
                strips[numStrips].startIndex = index;
                strips[numStrips].stripLength = segments;
                strips[numStrips].alphaMultiplier = 0.0f;
                strips[numStrips].alphaDelta = fade;
                numStrips++;
            }
        } while (trails++, --count > 0);
    }
    cGraphicsMan::getGraphicsMan()->RenderMultipleBoardTrails(strips, numStrips);
    cGraphicsMan::getGraphicsMan()->PopDrawState();
}
#endif
