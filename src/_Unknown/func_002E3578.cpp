#include "common.h"
#include "visualfx/lensfx.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_002E3578", beginDrawFrame__10cLensFxMan);
#ifdef SKIP_ASM
void cLensFxMan::beginDrawFrame()
{
    cGraphicsMan* gm = cGraphicsMan::TheGraphicsMan;
    gm->PushDrawState();
    gm->SetDefaultDrawState();
    gm->SetDepthMask(1);
    gm->SetAlphaSort(2, 0);
    gm->SetBlendMode(7);
    gm->SetDrawLayer(GM_DRAWLAYER_TRACK_MODELS);
}
#endif
