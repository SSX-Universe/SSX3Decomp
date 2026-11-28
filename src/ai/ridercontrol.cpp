#include "common.h"
#include "ai/rider.h"
#include "replay/replay.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ridermetrix.h"
#include "ai/riderhandler.h"
#include "be/beintcharacter.h"
#include "be/be.h"

INCLUDE_ASM("ai/ridercontrol", isChangeFakieGround__6cRider);

INCLUDE_ASM("ai/ridercontrol", isChangeFakieAir__6cRider);

INCLUDE_ASM("ai/ridercontrol", doChangeFakie__6cRider);

INCLUDE_ASM("ai/ridercontrol", doRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", undoRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", snapAxisIncrement__6cRiderRfT1ff);

INCLUDE_ASM("ai/ridercontrol", getStartGateKneeOffset__6cRider);
#ifdef SKIP_ASM
// How far the rider crouches at the start gate, from the character's scale.
float cRider::getStartGateKneeOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * -90.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", getStartGateHorizOffset__6cRider);
#ifdef SKIP_ASM
float cRider::getStartGateHorizOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", checkForReaction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForProximityAction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForReset__6cRiderb10eAutoReset);
#ifdef SKIP_ASM
// Starts a reset (forced, or for an automatic reason); false when there is nothing to do.
bool cRider::checkForReset(bool force, eAutoReset reason)
{
    if (force || reason != eAR_None) {
        SpeedBoostSec = 0.0f;
        TrickBoostSec = 0.0f;
        if (reason == eAR_ResetSurface || reason == eAR_Scripted) {
            RiderMetrix->evAutoResetSurface();
        }
        RiderHandler->setIsAutoReset(reason != eAR_None);
        setControlState(CS_Reset);
        setMotionState(MS_Static);
        cAudioInterface::bxAudio()->PlayerResetEvent(this);
        SSXApp->getGame()->getReplay()->eventReset(AIIndex);
        return true;
    }
    return false;
}
#endif

