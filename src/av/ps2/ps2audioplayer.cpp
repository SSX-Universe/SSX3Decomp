#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

INCLUDE_ASM("av/ps2/ps2audioplayer", IsAudioFinished__Q24RCMP14Ps2AudioPlayer);
#ifdef SKIP_ASM
// Whether the stream's current request has no time left to play (0 if the status can't be read).
bool RCMP::Ps2AudioPlayer::IsAudioFinished()
{
    SNDREQUESTSTATUS request;
    SNDSTREAMSTATUS status;

    SNDSYS_entercritical();
    if (SNDSTRM_status(Stream, &status) >= 0 && SNDSTRM_requeststatus(status.CurrentRequest, &request) >= 0) {
        SNDSYS_leavecritical();
        return request.timetoend == 0;
    }
    SNDSYS_leavecritical();
    return false;
}
#endif
