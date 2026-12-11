#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/ps2scratchpad.h"
#include "render/bxps2tex.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_003904A0", QueueScreenTintPass__15cPS2GraphicsManiPPUlPPc);
#ifdef SKIP_ASM
// Queues the screen tint pass of the view on the scratchpad ring (devvy: queueScreenTintPass): nothing when the tint
// is off or still at its neutral setting (colour 1, 1, 1 and fill 0, 0, 0), refreshing the view's setting from the
// statics first when OverrideWP is set.
void cPS2GraphicsMan::QueueScreenTintPass(int index, unsigned long** chain, char** upload)
{
    if (cScreenTint::Enable() == 0) {
        return;
    }
    if (cScreenTint::OverrideWP() != 0) {
        SaveScreenTint(index);
    }
    tUnknownScreenTintState* state = &Unknown6CA4[index];
    if (state->ColourR == 1.0f && state->ColourG == 1.0f && state->ColourB == 1.0f && state->FillR == 0.0f &&
        state->FillG == 0.0f && state->FillB == 0.0f) {
        return;
    }
    tUnknownScratchpadRing* ring = SPRMan;
    char* packet = ring->GetBuffer(*upload, -1, 0);
    DrawScreenTintPass(index, &packet);
    *upload = ring->FlushTo(packet, 4);
    mpTexMan->appendUploadPacket(*chain);
}
#endif
