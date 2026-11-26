#include "common.h"
#include "scripter/ssxscriptengine.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("scripter/videngine", __10cVidEngine);

INCLUDE_ASM("scripter/videngine", func_002837C8);

INCLUDE_ASM("scripter/videngine", ResetVideoEngine__10cVidEngine);

INCLUDE_ASM("scripter/videngine", ReadyVideo__10cVidEnginePCc);

INCLUDE_ASM("scripter/videngine", PlayVideo__10cVidEngine);

INCLUDE_ASM("scripter/videngine", UpdateVideo__10cVidEngine);
#ifdef SKIP_ASM
// Steps the playing video unless it is paused.
void cVidEngine::UpdateVideo()
{
    if (mpPlayer != 0 && mIsPlaying != 0 && mNumPause == 0) {
        mpPlayer->asyncUpdate();
        mFrameUpdated = 1;
    }
}
#endif

INCLUDE_ASM("scripter/videngine", RenderVideo__10cVidEngine);

