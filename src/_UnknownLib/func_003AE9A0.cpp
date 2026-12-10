#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"
#include "realtimer.h"

INCLUDE_ASM("_UnknownLib/func_003AE9A0", SyncedAudioTime__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
// The playback time of the movie in ms, kept in step with the audio: it
// is the timer's elapsed time less the start time. When the audio stream is ahead of the last position seen, the
// difference feeds a filtered drift; once that passes 264 the start time moves by an eighth of it.
unsigned int RCMP::PspAvPlayer::SyncedAudioTime()
{
    SNDREQUESTSTATUS request;
    tUnknownStreamStatus stream;
    RCMP::AV_MS_TIMER* timer = Unknown5C;
    timer->Update();
    unsigned int elapsed = (unsigned int)(timer->Unknown8 * 1000) / TIMER_getfrequency();
    int result = elapsed - Unknown4C;
    if (Unknown54 != 0) {
        SNDSYS_entercritical();
        SNDSTRM_status(static_cast<PspAudioPlayer*>(Unknown00)->Stream, &stream);
        SNDSTRM_requeststatus(stream.CurrentRequest, &request);
        SNDSYS_leavecritical();
        int audioTime = request.currenttime - SNDPROFILE_outputlatency();
        if (Unknown50 < audioTime) {
            Unknown50 = audioTime;
            int drift = Unknown58 - Unknown58 / 8 + (audioTime - result);
            Unknown58 = drift;
            int magnitude = -drift;
            if (magnitude < drift) {
                magnitude = drift;
            }
            if (magnitude > 264) {
                Unknown58 = 0;
                Unknown4C -= drift / 8;
                result = elapsed - Unknown4C;
            }
        }
    }
    return result;
}
#endif
