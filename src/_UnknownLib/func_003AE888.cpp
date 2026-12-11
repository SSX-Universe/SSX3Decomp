#include "common.h"
#include "movie/movieplayer.h"
#include "realtimer.h"

// Unnamed (src/_UnknownLib/SetAudioPitch): sets the audio stream's speed (PSP PspAudioPlayer::SetSpeed).
void SetAudioPitch(void* audio, unsigned int speed);

INCLUDE_ASM("_UnknownLib/func_003AE888", SetSpeed__Q24RCMP11Ps2AvPlayerUi);
#ifdef SKIP_ASM
// Caps the speed at 0x4000, hands it to the audio stream and the clock (retail has AV_MS_TIMER::Update inline here, but
// it is a call in GetFirstFrame, so it can't be an inline in the header; it is expanded by hand instead; the
// out-of-line copy is in _UnknownLib/Update).
int RCMP::Ps2AvPlayer::SetSpeed(unsigned int speed)
{
    unsigned int capped;
    if (speed > 0x4000) {
        capped = 0x4000;
    } else {
        capped = speed;
    }
    if (Unknown00 != 0) {
        SetAudioPitch(Unknown00, capped);
    }
    AV_MS_TIMER* timer = Unknown5C;
    unsigned int now = TIMER_gettick();
    if (timer->Unknown10 == 0x1000) {
        timer->Unknown8 += static_cast<unsigned int>(now - timer->Unknown0);
    } else {
        timer->Unknown8 += (static_cast<unsigned long>(timer->Unknown10) * (now - timer->Unknown0)) >> 12;
    }
    timer->Unknown10 = capped;
    timer->Unknown0 = now;
    return 0;
}
#endif
