#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"
#include "realtimer.h"

// What the player's audio stream object (Unknown00) holds at 0xC: the stream handle.
struct tUnknownMovieAudio {
    /* 0x0 */ char Unknown0[0xC];
    /* 0xC */ int Stream;
};

INCLUDE_ASM("_UnknownLib/func_003AE9A0", func_003AE9A0__FPQ24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
// The playback time of the movie in ms (unnamed; the PSP calls it SyncedAudioTime), kept in step with the audio: it
// is the timer's elapsed time less the start time. When the audio stream is ahead of the last position seen, the
// difference feeds a filtered drift; once that passes 264 the start time moves by an eighth of it.
unsigned int func_003AE9A0(RCMP::PspAvPlayer* player)
{
    SNDREQUESTSTATUS request;
    tUnknownStreamStatus stream;
    RCMP::AV_MS_TIMER* timer = player->Unknown5C;
    timer->Update();
    unsigned int elapsed = (unsigned int)(timer->Unknown8 * 1000) / TIMER_getfrequency();
    int result = elapsed - player->Unknown4C;
    if (player->Unknown54 != 0) {
        SNDSYS_entercritical();
        SNDSTRM_status(static_cast<tUnknownMovieAudio*>(player->Unknown00)->Stream, &stream);
        SNDSTRM_requeststatus(stream.CurrentRequest, &request);
        SNDSYS_leavecritical();
        int audioTime = request.currenttime - SNDPROFILE_outputlatency();
        if (player->Unknown50 < audioTime) {
            player->Unknown50 = audioTime;
            int drift = player->Unknown58 - player->Unknown58 / 8 + (audioTime - result);
            player->Unknown58 = drift;
            int magnitude = -drift;
            if (magnitude < drift) {
                magnitude = drift;
            }
            if (magnitude > 264) {
                player->Unknown58 = 0;
                player->Unknown4C -= drift / 8;
                result = elapsed - player->Unknown4C;
            }
        }
    }
    return result;
}
#endif
