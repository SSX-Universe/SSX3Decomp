#include "common.h"
#include "visualfx/transitionman.h"
#include "bx/appman.h"
#include "render/graphicsman.h"
#include "scripter/ssxscriptengine.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "worldpainter/worldpainterman.h"
#include "eamath.h"

// .sdata
void* gTransitionObjPool = 0;

// Sets up the screen UVs the transitions draw with.
void FigureOutTransitionUVs();

extern void* gTransitionObjPool;

char cTransitionObj::mBuffer[4][100];
bool cTransitionObj::mbBufferUsed[4];

INCLUDE_ASM("visualfx/transitionman", __14cTransitionManii);
#ifdef SKIP_ASM
cTransitionMan::cTransitionMan(const int bucket, int viewIndex)
    : cObjNode(bucket),
      mNumPause(0),
      mbPlayingTransition(false),
      mTransitionIn(0),
      mTransitionOut(0),
      mUsingScreenGrab(false),
      mRequestingScreenGrab(false)
{
    mExternalTimePercentage = 0;
    mViewIndex = viewIndex;
    mCurrentInitiator = eTransitionInitiator_Invalid;
    mRequestingDelete = false;
    mRequestDeleteFrame = 0;
    cTransitionObj::InitializeBuffers();
    InitScriptObject();
}
#endif

INCLUDE_ASM("visualfx/transitionman", _$_14cTransitionMan);
#ifdef SKIP_ASM
cTransitionMan::~cTransitionMan()
{
    EndTransition();
    cScriptObject* script = this; // retail holds the script object base across the grab removal
    if (mRequestingDelete) {
        GrMan->RemoveScreenGrabTexture(mScreenGrabHandle);
        mRequestingDelete = false;
    }
    script->DeInitScriptObject();
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransition__14cTransitionMan20eTransitionInitiatorP14cTransitionObjT2fffbPf);
#ifdef SKIP_ASM
// Ends any playing transition and starts a new one. When it needs a screen grab and no grab texture can be
// made, the transitions are deleted and nothing starts.
bool cTransitionMan::StartTransition(eTransitionInitiator initiator, cTransitionObj* transitionIn,
                                     cTransitionObj* transitionOut, float inTime, float holdTime, float outTime,
                                     bool useScreenGrab, float* externalTimePercentage)
{
    if (mbPlayingTransition) {
        EndTransition();
    }
    mCurrentInitiator = initiator;
    mExternalTimePercentage = externalTimePercentage;
    if (useScreenGrab) {
        if (mRequestingDelete) {
            mRequestingDelete = false;
        }
        if (!mScreenGrabHandle.initialized()) {
            GrMan->CreateScreenGrabTexture(mScreenGrabHandle, 256, 256);
            if (!mScreenGrabHandle.initialized()) {
                delete transitionIn;
                delete transitionOut;
                return false;
            }
        }
    }
    mTransitionIn = transitionIn;
    mTransitionOut = transitionOut;
    mfInTime = inTime;
    mfHoldTime = holdTime;
    mfOutTime = outTime;
    mbPlayingTransition = true;
    mfCurrentTime = 0.0f;
    mUsingScreenGrab = useScreenGrab;
    if (useScreenGrab) {
        mRequestingScreenGrab = true;
    }
    return true;
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransitionIn__14cTransitionMan20eTransitionInitiatorP14cTransitionObjff);
#ifdef SKIP_ASM
// Starts a transition that only has a way in.
bool cTransitionMan::StartTransitionIn(eTransitionInitiator initiator, cTransitionObj* transition, float inTime,
                                       float holdTime)
{
    return StartTransition(initiator, transition, 0, inTime, holdTime, 0.0f, false, 0);
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransitionOut__14cTransitionMan20eTransitionInitiatorP14cTransitionObjf);
#ifdef SKIP_ASM
// Gives a playing transition its way out, or starts one that only has a way out.
bool cTransitionMan::StartTransitionOut(eTransitionInitiator initiator, cTransitionObj* transition, float outTime)
{
    if (!mbPlayingTransition) {
        return StartTransition(initiator, 0, transition, 0.0f, 0.0f, outTime, false, 0);
    }
    mTransitionOut = transition;
    mfOutTime = outTime;
    return true;
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransitionScreenGrab__14cTransitionMan20eTransitionInitiatorP14cTransitionObjfPf);
#ifdef SKIP_ASM
// Fades out to a grab of the screen over the given time.
void cTransitionMan::StartTransitionScreenGrab(eTransitionInitiator initiator, cTransitionObj* transition, float transitionTime, float* externalTimePercentage)
{
    StartTransition(initiator, 0, transition, 0.0f, 0.0f, transitionTime, true, externalTimePercentage);
}
#endif

INCLUDE_ASM("visualfx/transitionman", EndTransition__14cTransitionMan);
#ifdef SKIP_ASM
// Frees the transitions and, if the screen was grabbed, asks for the grab to be deleted.
void cTransitionMan::EndTransition()
{
    if (mbPlayingTransition) {
        mbPlayingTransition = false;
        mNumPause = 0;
        delete mTransitionIn;
        mTransitionIn = 0;
        delete mTransitionOut;
        mTransitionOut = 0;
        mExternalTimePercentage = 0;
        if (mScreenGrabHandle.initialized()) {
            mRequestingDelete = true;
            mRequestDeleteFrame = GrMan->getCurrentFrameCount();
            mRequestingScreenGrab = false;
            mUsingScreenGrab = false;
        }
        mCurrentInitiator = eTransitionInitiator_Invalid;
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", PauseTransition__14cTransitionManb);
#ifdef SKIP_ASM
// Pauses nest; there is nothing to pause when no transition is playing.
void cTransitionMan::PauseTransition(bool doPause)
{
    if (!mbPlayingTransition) {
        mNumPause = 0;
    } else if (doPause) {
        mNumPause++;
    } else if (mNumPause) {
        mNumPause--;
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", GetTransitionTimeLeft__14cTransitionMan);
#ifdef SKIP_ASM
// Seconds until the playing transition ends, 0 if none is playing.
float cTransitionMan::GetTransitionTimeLeft()
{
    if (!mbPlayingTransition) {
        return 0.0f;
    }
    float fTimeLeft = mfInTime + mfHoldTime + mfOutTime - mfCurrentTime;
    if (fTimeLeft < 0.0f) {
        return 0.0f;
    }
    return fTimeLeft;
}
#endif

INCLUDE_ASM("visualfx/transitionman", update__14cTransitionMan);
#ifdef SKIP_ASM
// Deletes an old screen grab once it is a few frames old, and advances the playing transition: by the script
// driving it, by the caller's percentage, or by one tick.
void cTransitionMan::update()
{
    cGraphicsMan* graphicsMan = GrMan;
    if (mRequestingDelete) {
        if (graphicsMan->getCurrentFrameCount() - mRequestDeleteFrame >= 3) {
            graphicsMan->RemoveScreenGrabTexture(mScreenGrabHandle);
            mRequestingDelete = false;
        }
    }
    if (mbPlayingTransition && !mNumPause) {
        if (IsInUse()) {
            mfCurrentTime = GetTransitionInfo()->currTime;
        } else if (mExternalTimePercentage) {
            mfCurrentTime = *mExternalTimePercentage * (mfInTime + mfHoldTime + mfOutTime);
        } else {
            mfCurrentTime += 1.0f / cAppMan::getAppMan()->getTimerHz();
        }
        if (mfInTime + mfHoldTime + mfOutTime <= mfCurrentTime) {
            EndTransition();
        }
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", render__14cTransitionMan);
#ifdef SKIP_ASM
// Grabs the screen once the way in is over, then draws the playing transition as a full-screen overlay.
void cTransitionMan::render()
{
    if (mViewIndex != SSXApp->Game->ViewMan->getCurrentViewNum()) {
        return;
    }
    FigureOutTransitionUVs();
    cGraphicsMan* graphicsMan = GrMan;
    if (!mbPlayingTransition) {
        return;
    }
    float time = mfCurrentTime;
    if (mRequestingScreenGrab && mfInTime + mfHoldTime <= time) {
        graphicsMan->TakeScreenGrab(mScreenGrabHandle);
        mRequestingScreenGrab = false;
    }
    float alpha;
    cTransitionObj* transition;
    if (!mTransitionIn) {
        alpha = 1.0f - (time - mfHoldTime) / mfOutTime;
        transition = mTransitionOut;
    } else if (time < mfInTime || !mTransitionOut) {
        alpha = time / mfInTime;
        transition = mTransitionIn;
    } else if (time < mfInTime + mfHoldTime) {
        alpha = 1.0f;
        transition = mTransitionIn;
    } else {
        alpha = 1.0f - (time - (mfInTime + mfHoldTime)) / mfOutTime;
        transition = mTransitionOut;
    }
    alpha = bracket(0.0f, alpha, 1.0f);
    if (0.93f <= alpha) {
        cWorldPainterMan::reset();
    }
    graphicsMan->PushDrawState();
    graphicsMan->PushViewport();
    graphicsMan->PushView();
    graphicsMan->IdentityView();
    graphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
    graphicsMan->SetDrawLayer(GM_DRAWLAYER_TRAIL);
    graphicsMan->SetDepthMask(GM_ZMASK_ON);
    graphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    graphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    graphicsMan->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
    graphicsMan->SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    if (mUsingScreenGrab) {
        graphicsMan->SetTexture(mScreenGrabHandle.mTextureId, 0);
    } else {
        graphicsMan->SetTexture(-1, 0);
    }
    if (!(mUsingScreenGrab && mRequestingScreenGrab)) {
        transition->Draw(alpha);
    }
    graphicsMan->PopView();
    graphicsMan->PopViewport();
    graphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("visualfx/transitionman", OnStartObjectUse__14cTransitionMani);
#ifdef SKIP_ASM
// Starts the transition the script asked for.
void cTransitionMan::OnStartObjectUse(int playerID)
{
    cScriptObjTransition::OnStartObjectUse(playerID);
    tScriptObjTransitionInfo* info = GetTransitionInfo();
    if (mInfo.transition != keScriptTransition_CrossFade) {
        StartTransition(eTransitionInitiator_NIS,
                        ScriptEngine->MakeTransitionObject(mInfo.transition, mInfo.transitionColour),
                        ScriptEngine->MakeTransitionObject(mInfo.transition, mInfo.transitionColour),
                        mInfo.outTime, mInfo.holdTime, mInfo.inTime, false, 0);
    } else {
        StartTransitionScreenGrab(eTransitionInitiator_NIS,
                                  ScriptEngine->MakeTransitionObject(mInfo.transition, mInfo.transitionColour),
                                  mInfo.outTime, 0);
    }
    mfCurrentTime = info->currTime;
}
#endif

INCLUDE_ASM("visualfx/transitionman", OnEndObjectUse__14cTransitionMani);
#ifdef SKIP_ASM
void cTransitionMan::OnEndObjectUse(int playerID)
{
    cScriptObject::OnEndObjectUse(playerID);
    EndTransition();
}
#endif

INCLUDE_ASM("visualfx/transitionman", IsTransitionPending__14cTransitionMan);
#ifdef SKIP_ASM
bool cTransitionMan::IsTransitionPending()
{
    return mUsingScreenGrab && mRequestingScreenGrab;
}
#endif

INCLUDE_ASM("visualfx/transitionman", InitializeBuffers__14cTransitionObj);
#ifdef SKIP_ASM
void cTransitionObj::InitializeBuffers()
{
    for (int i = 0; i < 4; i++) {
        mbBufferUsed[i] = false;
    }
}
#endif

INCLUDE_RODATA("visualfx/transitionman", D_00488100);

INCLUDE_RODATA("visualfx/transitionman", D_00488158);

INCLUDE_ASM("visualfx/transitionman", __nw__14cTransitionObjUi);
#ifdef SKIP_ASM
// Hands out the first free buffer. With none free, retail returns an unnamed small-data word.
void* cTransitionObj::operator new(unsigned int size)
{
    for (int i = 0; i < 4; i++) {
        if (!mbBufferUsed[i]) {
            mbBufferUsed[i] = true;
            return mBuffer[i];
        }
    }
    return gTransitionObjPool;
}
#endif

INCLUDE_ASM("visualfx/transitionman", __dl__14cTransitionObjPv);
#ifdef SKIP_ASM
// Gives a buffer back.
void cTransitionObj::operator delete(void* memory)
{
    if (memory) {
        for (int i = 0; i < 4; i++) {
            if (mBuffer[i] == memory) {
                mbBufferUsed[i] = false;
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", __14cTransitionObj);
#ifdef SKIP_ASM
cTransitionObj::cTransitionObj()
{
}
#endif

INCLUDE_RODATA("visualfx/transitionman", _vt$18cAttachedEmitterFX);

INCLUDE_RODATA("visualfx/transitionman", _vt$23cAttachedDynamicEmitter);

INCLUDE_RODATA("visualfx/transitionman", _vt$14cSplashManager);

INCLUDE_RODATA("visualfx/transitionman", _vt$14cSplashToggles);

INCLUDE_RODATA("visualfx/transitionman", _vt$18cPS2FogParticleMan);

INCLUDE_RODATA("visualfx/transitionman", _vt$15cFogParticleMan);

INCLUDE_RODATA("visualfx/transitionman", _vt$17cPowerUpFXToggles);

INCLUDE_RODATA("visualfx/transitionman", D_00488360);

INCLUDE_RODATA("visualfx/transitionman", D_004883A8);

INCLUDE_RODATA("visualfx/transitionman", D_00488458);

INCLUDE_RODATA("visualfx/transitionman", D_004884A0);

INCLUDE_RODATA("visualfx/transitionman", D_00488550);

INCLUDE_RODATA("visualfx/transitionman", D_00488598);

INCLUDE_RODATA("visualfx/transitionman", _vt$10cAvalanche);

INCLUDE_RODATA("visualfx/transitionman", _vt$13cVisualEffect);

INCLUDE_RODATA("visualfx/transitionman", _vt$10cLensFxMan);

INCLUDE_RODATA("visualfx/transitionman", D_004886E0);

INCLUDE_RODATA("visualfx/transitionman", D_00488728);

INCLUDE_RODATA("visualfx/transitionman", D_004887D8);

INCLUDE_RODATA("visualfx/transitionman", D_00488820);

INCLUDE_RODATA("visualfx/transitionman", D_004888D0);

INCLUDE_RODATA("visualfx/transitionman", D_00488918);

INCLUDE_RODATA("visualfx/transitionman", D_004889C8);

INCLUDE_RODATA("visualfx/transitionman", D_00488A10);

INCLUDE_RODATA("visualfx/transitionman", D_00488AC0);

INCLUDE_RODATA("visualfx/transitionman", D_00488B08);

