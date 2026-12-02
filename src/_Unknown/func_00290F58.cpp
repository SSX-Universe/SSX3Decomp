#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00290F58", SetCurTrickPower__9cSSXAudioP6cRiderf);
#ifdef SKIP_ASM
// Records the trick power of the rider each view follows.
void cSSXAudio::SetCurTrickPower(cRider* rider, float power)
{
    if (GetFocusRider(0) == rider) {
        mCurTrickPower[0] = power;
    } else if (GetNumViews() == 2 && GetFocusRider(1) == rider) {
        mCurTrickPower[1] = power;
    }
}
#endif
