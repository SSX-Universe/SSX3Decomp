#include "common.h"
#include "ai/rider.h"
#include "ai/riderhandler.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cRider_setupBoostWarp", setupBoostWarp__6cRiderbT1);
#ifdef SKIP_ASM
// Starts a boost warp sized by how full the boost bar is (with the turbo sound), or turns it off. While a boost
// mode is on and no speed boost runs, a low uber state drains the bar a little.
void cRider::setupBoostWarp(bool unknown1, bool unknown2)
{
    if (unknown2) {
        RiderHandler->setCheatInput(0);
    }
    if (unknown1 && BoostPowerBar > 0.0f) {
        if (BoostWarp == 0.0f) {
            float full = 1.0f;
            float low = 0.25f;
            if (BoostPowerBar > 0.6666667f) {
                BoostWarp = full;
            } else if (BoostPowerBar > 0.33333334f) {
                BoostWarp = (full + low) * 0.5f;
            } else {
                BoostWarp = low;
            }
            cAudioInterface::bxAudio()->TurboOn(this, unknown2);
        }
        if (SpeedBoostSec == 0.0f && mBoostMode != 0 && UberState < 10) {
            BoostPowerBar -= 0.0015067994f;
        }
    } else {
        if (unknown1 && unknown2) {
            cAudioInterface::bxAudio()->TurboDeny(this);
        }
        if (BoostWarp > 0.0f) {
            cAudioInterface::bxAudio()->TurboOff(this);
        }
        BoostWarp = 0.0f;
    }
}
#endif
