#include "common.h"
#include "ai/control/wipeoutcontrol.h"
#include "ai/rideranim.h"
#include "ai/ai.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/control/wipeoutcontrol", gainFocus__15cWipeoutControl13eControlState);

INCLUDE_ASM("ai/control/wipeoutcontrol", update__15cWipeoutControlRC11tWipeoutCmd);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012CD20);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D160);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D4E8);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012D848);

INCLUDE_ASM("ai/control/wipeoutcontrol", updateStuck__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::updateStuck()
{
    bool done = RecoverPercent >= 1.0f || isPastFinishLine();
    if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body) || done) {
        flagEventWipeoutRecover(done);
        checkForReset(false, eAR_Stuck);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DA88);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DCB0);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DD98);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DE80);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012DF48);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012E010);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012E468);

INCLUDE_ASM("ai/control/wipeoutcontrol", func_0012E528);

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__15cWipeoutControl13eControlState);
#ifdef SKIP_ASM
void cWipeoutControl::loseFocus(eControlState next)
{
    if (AITick() % 2 == 0) {
        if (isHuman()) {
            flagEventReaction(kREACT_Neg, 0.0f);
        }
        cAudioInterface::bxAudio()->func_002A02D8(this);
    }
}
#endif

