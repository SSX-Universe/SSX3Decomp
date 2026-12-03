#include "common.h"
#include "main/game.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("_Unknown/func_0022C790", renderLightHalos__5cGameRC18FrustumIntersectori);
#ifdef SKIP_ASM
void cGame::renderLightHalos(const FrustumIntersector& frustum, int view)
{
    LensFxMan->mbLocked = 1;
    LensFxMan->Reset(view);
    int count;
    tHaloRecord* const* halos = frustum.gethalorecordsinside(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, kGMClipCodes_Unknown, view);
    }
    halos = frustum.gethalorecordscrossing(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, static_cast<GMClipCodes>(2), view);
    }
    LensFxMan->render(view);
    LensFxMan->mbLocked = 0;
}
#endif
