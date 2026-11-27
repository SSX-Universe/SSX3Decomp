#include "common.h"
#include "visualfx/transitionman.h"
#include "bx/appman.h"
#include "render/graphicsman.h"
#include "scripter/ssxscriptengine.h"

extern void* D_004A3B1C;

INCLUDE_ASM("visualfx/transitionman", __14cTransitionManii);
#ifdef SKIP_ASM
cTransitionMan::cTransitionMan(const int id, int viewIndex)
    : cObjNode(id),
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
        D_004A5B80->RemoveScreenGrabTexture(mScreenGrabHandle);
        mRequestingDelete = false;
    }
    script->DeInitScriptObject();
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransition__14cTransitionMan20eTransitionInitiatorP14cTransitionObjT2fffbPf);
#ifdef SKIP_ASM
// 97.34%: how the screen grab handle is addressed (see docs/problematic_functions.md).
// Ends any playing transition and starts a new one. When it needs a screen grab and no grab texture can be
// made, the transitions are deleted and nothing starts.
bool cTransitionMan::StartTransition(eTransitionInitiator initiator, cTransitionObj* transitionIn,
                                     cTransitionObj* transitionOut, float inTime, float holdTime, float outTime,
                                     bool screenGrab, float* pTimePercentage)
{
    if (mbPlayingTransition) {
        EndTransition();
    }
    mCurrentInitiator = initiator;
    mExternalTimePercentage = pTimePercentage;
    if (screenGrab) {
        if (mRequestingDelete) {
            mRequestingDelete = false;
        }
        if (!mScreenGrabHandle.initialized()) {
            D_004A5B80->CreateScreenGrabTexture(mScreenGrabHandle, 256, 256);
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
    mUsingScreenGrab = screenGrab;
    if (screenGrab) {
        mRequestingScreenGrab = true;
    }
    return true;
}
#endif

INCLUDE_ASM("visualfx/transitionman", func_002E44C8);

INCLUDE_ASM("visualfx/transitionman", StartTransitionOut__14cTransitionMan20eTransitionInitiatorP14cTransitionObjf);
#ifdef SKIP_ASM
// Gives a playing transition its way out, or starts one that only has a way out.
bool cTransitionMan::StartTransitionOut(eTransitionInitiator initiator, cTransitionObj* transition, float time)
{
    if (!mbPlayingTransition) {
        return StartTransition(initiator, 0, transition, 0.0f, 0.0f, time, false, 0);
    }
    mTransitionOut = transition;
    mfOutTime = time;
    return true;
}
#endif

INCLUDE_ASM("visualfx/transitionman", StartTransitionScreenGrab__14cTransitionMan20eTransitionInitiatorP14cTransitionObjfPf);
#ifdef SKIP_ASM
// Fades out to a grab of the screen over the given time.
void cTransitionMan::StartTransitionScreenGrab(eTransitionInitiator initiator, cTransitionObj* transition, float time, float* pTimePercentage)
{
    StartTransition(initiator, 0, transition, 0.0f, 0.0f, time, true, pTimePercentage);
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
            mRequestDeleteFrame = D_004A5B80->getCurrentFrameCount();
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
void cTransitionMan::PauseTransition(bool pause)
{
    if (!mbPlayingTransition) {
        mNumPause = 0;
    } else if (pause) {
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
    float timeLeft = mfInTime + mfHoldTime + mfOutTime - mfCurrentTime;
    if (timeLeft < 0.0f) {
        return 0.0f;
    }
    return timeLeft;
}
#endif

INCLUDE_ASM("visualfx/transitionman", update__14cTransitionMan);
#ifdef SKIP_ASM
// Deletes an old screen grab once it is a few frames old, and advances the playing transition: by the script
// driving it, by the caller's percentage, or by one tick.
void cTransitionMan::update()
{
    cGraphicsMan* graphicsMan = D_004A5B80;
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

INCLUDE_ASM("visualfx/transitionman", OnStartObjectUse__14cTransitionMani);
#ifdef SKIP_ASM
// Starts the transition the script asked for.
void cTransitionMan::OnStartObjectUse(int playerId)
{
    cScriptObjTransition::OnStartObjectUse(playerId);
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
void cTransitionMan::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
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
    return D_004A3B1C;
}
#endif

INCLUDE_ASM("visualfx/transitionman", func_002E4D30);

INCLUDE_ASM("visualfx/transitionman", __14cTransitionObj);
#ifdef SKIP_ASM
cTransitionObj::cTransitionObj()
{
}
#endif

