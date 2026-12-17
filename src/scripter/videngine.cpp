#include "common.h"
#include "scripter/ssxscriptengine.h"
#include "movie/movieplayer.h"
#include "bx/memman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "render/graphicsman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "visualfx/cutscenetransitionman.h"

INCLUDE_RODATA("scripter/videngine", D_00481FC8);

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
#ifdef SKIP_ASM
// Closes the movie. If it was playing, undoes what PlayVideo did.
void cVidEngine::ResetVideoEngine()
{
    if (mpPlayer != 0) {
        delete mpPlayer;
        if (mIsPlaying != 0) {
            cPauseState::pop();
            cAudioInterface::bxAudio()->ResumeSFX();
            cGraphicsMan::TheGraphicsMan->SetTVDisplayFormat(static_cast<GMDisplayFormat>(mSavedDisplayMode));
            if (mRestoreCutSceneMode != 0) {
                mRestoreCutSceneMode = 0;
                SSXApp->getGame()->getCutSceneTransitionman()->ForceToCutSceneMode();
            }
        }
    }
    mpPlayer = 0;
    mIsPlaying = 0;
    mFrameUpdated = false;
    mNumPause = 0;
}
#endif

INCLUDE_ASM("scripter/videngine", ReadyVideo__10cVidEnginePCc);
#ifdef SKIP_ASM
// Opens a movie for playback; false if one is already open or it can't be played.
bool cVidEngine::ReadyVideo(const char* pVideoFileName)
{
    if (mpPlayer) {
        return false;
    }
    mpPlayer = new ("VidEnginePlayer", 0x100, 0) cMoviePlayer;
    tMoviePlayOptions options;
    options.SetDefaults();
    options.sVideoFileName = pVideoFileName;
    options.bFullScreen = false;
    options.bSoundOn = true;
    options.bPreLoad = false;
    options.iMemType = 0x100;
    options.iDrawLayer = GM_DRAWLAYER_GAME;
    if (!mpPlayer->init(options)) {
        delete mpPlayer;
        mpPlayer = 0;
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("scripter/videngine", PlayVideo__10cVidEngine);
#ifdef SKIP_ASM
// Starts the movie: pauses the game and the sound effects and puts the screen in its regular format, saving
// what ResetVideoEngine puts back.
bool cVidEngine::PlayVideo()
{
    if (mpPlayer == 0) {
        return false;
    }
    if (mIsPlaying != 0) {
        return true;
    }
    mpPlayer->asyncPlay();
    mIsPlaying = 1;
    cPauseState::push(kPauseState_NIS);
    cCutSceneTransitionMan* transition = SSXApp->getGame()->getCutSceneTransitionman();
    mRestoreCutSceneMode = 0;
    if (transition->mCurrentState != cCutSceneTransitionMan::kRegularMode
        && transition->mCurrentState != cCutSceneTransitionMan::kTransitionToRegularMode) {
        mRestoreCutSceneMode = 1;
    }
    transition->ForceToRegularMode();
    mSavedDisplayMode = cGraphicsMan::TheGraphicsMan->GetTVDisplayFormat().mDisplayFormat;
    cGraphicsMan::TheGraphicsMan->SetTVDisplayFormat(GM_FULLSCREEN);
    cAudioInterface::bxAudio()->PauseSFX();
    return true;
}
#endif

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

INCLUDE_ASM("scripter/videngine", PauseVideo__10cVidEngineb);
#ifdef SKIP_ASM
// Pauses nest.
void cVidEngine::PauseVideo(bool doPause)
{
    if (mpPlayer != 0 && mIsPlaying != 0) {
        if (doPause) {
            mNumPause++;
        } else if (mNumPause != 0) {
            mNumPause--;
        }
    }
}
#endif

INCLUDE_ASM("scripter/videngine", IsVideoOnLastFrame__10cVidEngine);
#ifdef SKIP_ASM
bool cVidEngine::IsVideoOnLastFrame()
{
    if (mpPlayer == 0 || mIsPlaying == 0) {
        return false;
    }
    return mpPlayer->mbMovieFinished;
}
#endif

INCLUDE_ASM("scripter/videngine", func_00283BE0__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00283BE0(const char* format, ...)
{
    return format;
}
#endif
