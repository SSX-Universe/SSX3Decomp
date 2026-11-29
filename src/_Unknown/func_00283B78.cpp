#include "common.h"
#include "scripter/ssxscriptengine.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_Unknown/func_00283B78", PauseVideo__10cVidEngineb);
#ifdef SKIP_ASM
// Pauses nest.
void cVidEngine::PauseVideo(bool pause)
{
    if (mpPlayer != 0 && mIsPlaying != 0) {
        if (pause) {
            mNumPause++;
        } else if (mNumPause != 0) {
            mNumPause--;
        }
    }
}
#endif
