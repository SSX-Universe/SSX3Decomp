#include "common.h"
#include "scripter/ssxscriptengine.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("scripter/videngine", __10cVidEngine);
#ifdef SKIP_ASM
cVidEngine::cVidEngine()
{
    mpPlayer = 0;
    mIsPlaying = 0;
    mFrameUpdated = false;
    mNumPause = 0;
    mSavedDisplayMode = 0;
    mRestoreCutSceneMode = 0;
}
#endif

INCLUDE_ASM("scripter/videngine", _$_10cVidEngine);
#ifdef SKIP_ASM
cVidEngine::~cVidEngine()
{
    ResetVideoEngine();
}
#endif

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
        mFrameUpdated = true;
    }
}
#endif

INCLUDE_ASM("scripter/videngine", RenderVideo__10cVidEngine);
#ifdef SKIP_ASM
// Keeps the movie paused while no new frame has been decoded, and draws it.
void cVidEngine::RenderVideo()
{
    if (mpPlayer && mIsPlaying) {
        if (mFrameUpdated) {
            if (mpPlayer->isAsyncPaused()) {
                mpPlayer->asyncResume();
            }
        } else {
            if (!mpPlayer->isAsyncPaused()) {
                mpPlayer->asyncPause();
            }
        }
        mpPlayer->asyncRender(!mFrameUpdated);
        mFrameUpdated = false;
    }
}
#endif

