#include "common.h"
#include "scripter/ssxscriptengine.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_Unknown/func_00283BB8", IsVideoOnLastFrame__10cVidEngine);
#ifdef SKIP_ASM
bool cVidEngine::IsVideoOnLastFrame()
{
    if (mpPlayer == 0 || mIsPlaying == 0) {
        return false;
    }
    return mpPlayer->mbMovieFinished;
}
#endif
