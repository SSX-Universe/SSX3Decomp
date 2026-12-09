#include "common.h"
#include "be/be.h"
#include "camera/cameraalgorithms.h"
#include "be/beintoption.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "filesys.h"
#include <string.h>
#include "eamath.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "ui/uistate.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "visualfx/cutscenetransitionman.h"
#include "visualfx/transitionman.h"
#include "visualfx/transitions.h"
#include "scripter/scriptobjgs.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptobjtransition.h"
#include "realmem.h"
#include <stdio.h>
#include "asyncfile.h"
#include "inseq/scriptplayermain.h"
#include "main/sectionman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/computer.h"
#include "ai/player.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "main/bxloadindicator.h"
#include "scripter/scriptentity.h"
#include "inseq/inseq.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/instancenode.h"
#include "intersect/bxnash.h"
#include "visualfx/renderstateman.h"

#ifdef SKIP_ASM
extern tVideoDB D_004823DC[];
extern tVideoDB D_0048247C[];
#endif

// One step of a start sequence (no source name).
struct tUnknownNISSequenceStep {
    /* 0x0 */ eSSXScriptCategory category;
    /* 0x4 */ int viewIndex;
};
extern const tUnknownNISSequenceStep D_00481E48[];
extern const tUnknownNISSequenceStep D_00481E68[];
extern const tUnknownNISSequenceStep D_00481E80[]; // the network game's start sequence

// One start sequence per game path.
const tUnknownNISSequenceStep* D_00445488[4] = {D_00481E48, D_00481E68, D_00481E68, 0};
// A table of 256 ints that no decompiled code reads.
int D_00445498[256] = {
    0x23, 0x25, 0x26, 0x28, 0x29, 0x29, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x31, 0x32, 0x33,
    0x33, 0x34, 0x35, 0x37, 0x39, 0x39, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F, 0x3F, 0x42, 0x43, 0x45, 0x47,
    0x48, 0x48, 0x49, 0x49, 0x4A, 0x4B, 0x4B, 0x4B, 0x4C, 0x4C, 0x4C, 0x4E, 0x4E, 0x4E, 0x4F, 0x4F,
    0x4F, 0x4F, 0x50, 0x50, 0x50, 0x51, 0x51, 0x51, 0x51, 0x51, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52,
    0x53, 0x53, 0x53, 0x53, 0x53, 0x53, 0x53, 0x53, 0x53, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52,
    0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x53, 0x53, 0x53, 0x53, 0x53, 0x53, 0x54, 0x53, 0x54,
    0x54, 0x54, 0x54, 0x54, 0x55, 0x55, 0x56, 0x56, 0x57, 0x59, 0x59, 0x5B, 0x5C, 0x5D, 0x5E, 0x61,
    0x62, 0x64, 0x65, 0x67, 0x69, 0x6B, 0x6E, 0x70, 0x73, 0x75, 0x78, 0x7A, 0x7B, 0x7C, 0x7F, 0x7F,
    0, 1, 3, 5, 7, 9, 0xD, 0xF, 0x10, 0x10, 0x12, 0x14, 0x15, 0x16, 0x17, 0x18,
    0x18, 0x19, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x19, 0x19, 0x18, 0x18, 0x17, 0x17, 0x16, 0x16,
    0x15, 0x14, 0x14, 0x13, 0x12, 0x11, 0x11, 0x10, 0xF, 0xE, 0xD, 0xC, 0xB, 0xA, 0xA, 0xA,
    9, 9, 8, 8, 8, 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 5,
    4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

extern char D_00481AB8[];
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3490[] = " ";
#endif
const char* kpScriptMasterTableFilename = D_00481AB8 + 0x50;
const char* kpScriptMasterTableDebugFilename = D_00481AB8 + 0x88;
const char* kScriptMainDataBankFilename = D_00481AB8 + 0xC0;

INCLUDE_ASM("scripter/ssxscriptengine", __8tNISList);
#ifdef SKIP_ASM
tNISList::tNISList()
{
    mList.Reset();
    mState = 0;
    mPausedOnNextScriptLoading = 0;
    mDoSkip = 0;
    mInScriptTransition = false;
    mIsStartTransition = false;
    mTransitionWaitFrames = 0;
    mNextPendingScriptIndex = -1;
    mNumScriptsToSkipInProgress = 0;
    mNumPause = 0;
    mpNISEngine = 0;
    mIsCutSceneHandler = true;
    mPlayOnReady = 0;
    mViewIndex = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", _$_8tNISList);
#ifdef SKIP_ASM
tNISList::~tNISList()
{
    Reset(true);
    mpNISEngine = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddByVideoCategory__8tNISListii);
#ifdef SKIP_ASM
int tNISList::AddByVideoCategory(int category, int controlBits)
{
    if (mList.IsFull()) {
        return 0;
    }
    tNISListEntry entry;
    entry.category = category;
    entry.scriptIndex = -1;
    entry.controlBits = controlBits;
    entry.scriptHandle = -1;
    entry.aiCharIndexMain = -1;
    entry.aiCharIndexSupport0 = -1;
    entry.aiCharIndexSupport1 = -1;
    mList.AddToTail(entry);
    if (mState != 0 && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == 3) {
            if (mpNISEngine->GetRequestPlayerByReqHandle(mList[0].scriptHandle)->IsStopping()) {
                WaitOnPendingNextScript();
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddByScriptCategory__8tNISList18eSSXScriptCategoryibiii);
#ifdef SKIP_ASM
// With selectNow the script is picked from the category at once; otherwise it is picked when it's set up.
int tNISList::AddByScriptCategory(eSSXScriptCategory category, int controlBits, bool selectNow, int arg0, int arg1,
                                  int arg2)
{
    if (mList.IsFull()) {
        return 0;
    }
    tNISListEntry entry;
    entry.category = category;
    entry.scriptIndex = -1;
    entry.controlBits = controlBits;
    entry.scriptHandle = -1;
    entry.aiCharIndexMain = arg0;
    entry.aiCharIndexSupport0 = arg1;
    entry.aiCharIndexSupport1 = arg2;
    if (selectNow) {
        int scriptIndex = mpNISEngine->SelectScriptFromCategory(category, arg0, arg1, arg2);
        if (scriptIndex < 0) {
            return 0;
        }
        entry.scriptIndex = scriptIndex;
    }
    mList.AddToTail(entry);
    if (mState != 0 && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == 3) {
            bool ending;
            if (!IsVideo(&mList[0])) {
                ending = mpNISEngine->GetRequestPlayerByReqHandle(mList[0].scriptHandle)->IsStopping();
            } else {
                ending = mpNISEngine->IsVideoOnLastFrame();
            }
            if (ending) {
                WaitOnPendingNextScript();
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddByScriptIndex__8tNISListiiiii);
#ifdef SKIP_ASM
int tNISList::AddByScriptIndex(int scriptIndex, int arg0, int arg1, int arg2, int arg3)
{
    if (mList.IsFull()) {
        return 0;
    }
    tNISListEntry entry;
    entry.category = 28;
    entry.controlBits = arg0;
    entry.scriptIndex = scriptIndex;
    entry.aiCharIndexMain = arg1;
    entry.aiCharIndexSupport0 = arg2;
    entry.aiCharIndexSupport1 = arg3;
    entry.scriptHandle = -1;
    mList.AddToTail(entry);
    if (mState != 0 && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == 3) {
            bool ending;
            if (!IsVideo(&mList[0])) {
                ending = mpNISEngine->GetRequestPlayerByReqHandle(mList[0].scriptHandle)->IsStopping();
            } else {
                ending = mpNISEngine->IsVideoOnLastFrame();
            }
            if (ending) {
                WaitOnPendingNextScript();
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", TransferFromNISList__8tNISListP8tNISList);
#ifdef SKIP_ASM
// Appends the other list's entries to this one and resets the other list; false if it is playing.
int tNISList::TransferFromNISList(tNISList* from)
{
    int count = mList.GetNumEntries();
    if (from->mState == 3) {
        return 0;
    }
    if (from->mList.GetNumEntries() != 0) {
        tNISListEntry entry;
        while (from->mList.RemoveFromHead(&entry)) {
            mList.AddToTail(entry);
        }
        from->Reset(true);
        if (mState != 0 && mNextPendingScriptIndex < 0) {
            mNextPendingScriptIndex = SetupNextScript(count, false);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ReadyList__8tNISListQ28tNISList12ePlayOnReady);
#ifdef SKIP_ASM
// Gets an idle list ready to play: sets up the first script to run and drops the entries before it, then
// waits for it to load (state 1) or marks the list ready (state 2). Returns the list state.
int tNISList::ReadyList(ePlayOnReady playOnReady)
{
    if (mState == 1) {
        CheckOnLoading();
    }
    if (mState != 0) {
        return mState;
    }
    mPlayOnReady = playOnReady;
    if (mList.GetNumEntries() == 0) {
        return 0;
    }
    int next = SetupNextScript(0, false);
    if (next < 0) {
        Reset(true);
        return mState;
    }
    RemoveFromHead(next);
    tNISListEntry* entry = &mList[0];
    if (!IsVideo(entry)) {
        if (mpNISEngine->GetRequestState(entry->scriptHandle) == 1) {
            mState = 1;
        } else {
            mState = 2;
        }
    } else {
        if (entry->scriptHandle < 0) {
            mState = 1;
        } else {
            mState = 2;
        }
    }
    mNextPendingScriptIndex = SetupNextScript(next + 1, false);
    return mState;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Play__8tNISListbT1);
#ifdef SKIP_ASM
// Starts the head entry of a ready list and tells the HUD (event 0). A script on the cut-scene list starts the
// cut scene behind its header's start transition (held paused until the transition is in); a video forces
// cut-scene mode. forceUpdate runs the started script or video once straight away. Returns the list state.
int tNISList::Play(bool startWithTransitionIn, bool forceUpdate)
{
    if (mState == 1) {
        CheckOnLoading();
    }
    if (mState != 2) {
        return mState;
    }
    tNISListEntry* entry = &mList[0];
    mState = 3;
    cUIState* hud = SSXApp->Game->UI->mStateStack.findState(GetHashValue32("hud"));
    if (hud != 0) {
        hud->handleEvent(0, 0);
    }
    if (!IsVideo(entry)) {
        mpNISEngine->PlayRequestScript(mViewIndex, entry->scriptHandle, false, (entry->controlBits >> 3) & 1);
        if (mIsCutSceneHandler) {
            cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
            if (transition->IsTransitionActive()) {
                transition->EndTransition();
            }
            int fadeToFrames = 0;
            int holdFrames = 0;
            float cutSceneTime = 0.0f;
            tSSXScriptHeader* header = GetSSXScriptHeader(mpNISEngine->GetRequestPlayerByReqHandle(entry->scriptHandle));
            if (startWithTransitionIn) {
                fadeToFrames = header->startFadeToTransitionFrames;
                holdFrames = header->startHoldTransitionFrames;
            }
            mTransitionWaitFrames = 0;
            if (fadeToFrames + holdFrames + header->startFadeFromTransitionFrames > 0) {
                if (header->startTransitionType != 7) {
                    cTransitionObj* transitionIn =
                        mpNISEngine->MakeTransitionObject(header->startTransitionType, header->startTransitionColour);
                    if (transitionIn != 0) {
                        cTransitionObj* transitionOut =
                            mpNISEngine->MakeTransitionObject(header->startTransitionType, header->startTransitionColour);
                        float fadeToTime = fadeToFrames * (1.0f / 60.0f);
                        transition->StartTransition(eTransitionInitiator_NIS, transitionIn, transitionOut, fadeToTime,
                                                    holdFrames * (1.0f / 60.0f),
                                                    header->startFadeFromTransitionFrames * (1.0f / 60.0f), false, 0);
                        cutSceneTime = fadeToTime;
                        mTransitionWaitFrames = fadeToFrames + holdFrames;
                    }
                } else if (fadeToFrames != 0) {
                    cTransitionObj* screenGrab = ScriptEngine->MakeTransitionObject(7, header->startTransitionColour);
                    float fadeToTime = fadeToFrames * (1.0f / 60.0f);
                    transition->StartTransitionScreenGrab(eTransitionInitiator_NIS, screenGrab, fadeToTime, 0);
                    cutSceneTime = fadeToTime;
                }
                if (mTransitionWaitFrames > 0) {
                    forceUpdate = false;
                    mpNISEngine->PauseScript(entry->scriptHandle);
                    mIsStartTransition = true;
                    mInScriptTransition = true;
                }
            }
            if (cutSceneTime <= 0.0f) {
                cutSceneTime = 0.5f;
            }
            SSXApp->Game->CutSceneTransitionMan->StartCutScene(cutSceneTime);
        }
        if (forceUpdate) {
            mpNISEngine->ForcePlayUpdate(entry->scriptHandle);
        }
    } else {
        if (mIsCutSceneHandler) {
            SSXApp->Game->CutSceneTransitionMan->ForceToCutSceneMode();
        }
        mpNISEngine->PlayVideo();
        if (forceUpdate) {
            mpNISEngine->UpdateVideo();
        }
    }
    return mState;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Pause__8tNISListb);
#ifdef SKIP_ASM
void tNISList::Pause(bool pauseList)
{
    DoPause(pauseList, false);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SkipForward__8tNISListib);
#ifdef SKIP_ASM
// Skips count scripts (at least up to the pending one). A list that isn't playing drops them and readies itself
// again; a playing one replaces a pending script that is now skipped and moves on to the next (with a transition
// when asked). Skipping past the end resets the list. Returns the list state.
int tNISList::SkipForward(int count, bool skip)
{
    int target = count + mNumScriptsToSkipInProgress;
    if (target == mNumScriptsToSkipInProgress) {
        return mState;
    }
    if (target < mNextPendingScriptIndex) {
        target = mNextPendingScriptIndex;
    }
    int numEntries = mList.GetNumEntries();
    if (mState != 3) {
        mNumScriptsToSkipInProgress = 0;
        if (target < numEntries) {
            RemoveFromHead(target);
            int state = mState;
            mNextPendingScriptIndex = -1;
            mState = 0;
            if (state != 0) {
                ReadyList(static_cast<ePlayOnReady>(mPlayOnReady));
            }
            return mState;
        }
    } else {
        mNumScriptsToSkipInProgress = target;
        if (mNextPendingScriptIndex > 0 && mNextPendingScriptIndex < target) {
            tNISListEntry* entry = &mList[mNextPendingScriptIndex];
            if (!IsVideo(entry)) {
                mpNISEngine->ReleaseRequest(entry->scriptHandle);
            } else if (entry->scriptHandle != 0) {
                mpNISEngine->ResetVideoEngine();
            }
            entry->scriptHandle = -1;
            mNextPendingScriptIndex = -1;
            if (mPausedOnNextScriptLoading) {
                DoPause(false, true);
            }
            mNextPendingScriptIndex = SetupNextScript(target, false);
        }
        if (mPausedOnNextScriptLoading) {
            return mState;
        }
        if (skip && DoTransitionToNext()) {
            return mState;
        }
        if (mNextPendingScriptIndex >= 0) {
            PlayNextScriptOnAvailable();
            return mState;
        }
    }
    Reset(true);
    return mState;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Reset__8tNISListb);
#ifdef SKIP_ASM
// Stops the list: unpauses it, leaves cut-scene mode if this list handles cut scenes (ending the view's
// transition too when asked), tells the HUD (event 1), and empties the list.
void tNISList::Reset(bool resetList)
{
    if (mPausedOnNextScriptLoading) {
        DoPause(false, true);
    }
    if (mNumPause != 0) {
        mNumPause = 1;
        DoPause(false, false);
    }
    if (mIsCutSceneHandler && mState == 3) {
        cCutSceneTransitionMan* cutScene = SSXApp->Game->CutSceneTransitionMan;
        if (resetList) {
            cutScene->ForceToRegularMode();
            if (mInScriptTransition) {
                SSXApp->Game->getTransitionMan(0)->EndTransition();
            }
        }
        cUIState* hud = SSXApp->Game->UI->mStateStack.findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(1, 0);
        }
    }
    RemoveFromHead(5);
    mNextPendingScriptIndex = -1;
    mState = 0;
    mDoSkip = 0;
    mInScriptTransition = false;
    mTransitionWaitFrames = 0;
    mIsStartTransition = false;
    mNumScriptsToSkipInProgress = 0;
    mNumPause = 0;
    mPlayOnReady = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptCategory__8tNISListi);
#ifdef SKIP_ASM
// The category of a queued sequence, or 28 (none) when there is no such entry or it isn't a script.
int tNISList::GetScriptCategory(int index)
{
    if (index < mList.GetNumEntries() && mList[index].category < 28) {
        return mList[index].category;
    }
    return 28;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetVideoCategory__8tNISListi);
#ifdef SKIP_ASM
// Video categories come after the script ones; 32 (none) when there is no such entry or it isn't a video.
int tNISList::GetVideoCategory(int index)
{
    if (index < mList.GetNumEntries()) {
        if (mList[index].category < 29) {
            return 32;
        }
        return mList[index].category;
    }
    return 32;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptIndex__8tNISListi);
#ifdef SKIP_ASM
// A queued script's index, from the entry or from its request; -1 for videos and unknown entries.
int tNISList::GetScriptIndex(int index)
{
    if (index >= mList.GetNumEntries()) {
        return -1;
    }
    tNISListEntry* entry = &mList[index];
    if (IsVideo(entry)) {
        return -1;
    }
    int scriptIndex = entry->scriptIndex;
    if (scriptIndex < 0) {
        int handle = entry->scriptHandle;
        scriptIndex = -1;
        if (handle >= 0) {
            scriptIndex = mpNISEngine->GetRequestScriptIndex(handle);
        }
    }
    return scriptIndex;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptPlayer__8tNISListi);
#ifdef SKIP_ASM
// The player running a queued script, or 0 (videos have none).
cScriptPlayerMain* tNISList::GetScriptPlayer(int index)
{
    if (index < mList.GetNumEntries()) {
        tNISListEntry* entry = &mList[index];
        if (IsVideo(entry)) {
            return 0;
        }
        if (entry->scriptHandle < 0) {
            return 0;
        }
        return mpNISEngine->GetRequestPlayerByReqHandle(entry->scriptHandle);
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetState__8tNISList);
#ifdef SKIP_ASM
int tNISList::GetState()
{
    if (mState == 1) {
        CheckOnLoading();
    }
    return mState;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetPlayState__8tNISList);
#ifdef SKIP_ASM
// The list's play state: 0 not playing, 1 playing, 2 holding on a held entry, 3 paused, and 4/5 when the
// current script is finishing (4 if a next script is pending, 5 if not).
int tNISList::GetPlayState()
{
    if (mState != 3) {
        return 0;
    }
    if (mNumPause != 0) {
        return 3;
    }
    if (mDoSkip == 0) {
        if (mList[0].controlBits & 8) {
            if (!mInScriptTransition || mTransitionWaitFrames - 1 > 0) {
                return 2;
            }
        } else if (!mpNISEngine->IsRequestPlaybackEnding(mList[0].scriptHandle)) {
            return 1;
        }
    }
    int noScript = -1;
    return mNextPendingScriptIndex <= noScript ? 5 : 4;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetLength__8tNISList);
#ifdef SKIP_ASM
int tNISList::GetLength()
{
    return mList.GetNumEntries();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Update__8tNISList);
#ifdef SKIP_ASM
void tNISList::Update()
{
    if (mState == 1) {
        CheckOnLoading();
        return;
    }
    if (mState == 2) {
        if (mPlayOnReady != kePlayOnReady_No) {
            Play(mPlayOnReady == kePlayOnReady_YesWithTransitionIn, false);
            mPlayOnReady = kePlayOnReady_No;
        }
    }
    if (mState != 3 || mNumPause != 0) {
        return;
    }
    if (mInScriptTransition) {
        tNISListEntry* entry = &mList[0];
        cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
        if (mTransitionWaitFrames != 0) {
            if (--mTransitionWaitFrames == 0) {
                if (!mIsStartTransition) {
                    PlayNextScriptOnAvailable();
                    return;
                }
                if (!IsVideo(entry)) {
                    mpNISEngine->ResumeScript(entry->scriptHandle);
                } else {
                    mpNISEngine->PlayVideo();
                }
            }
        }
        if (!transition->IsTransitionActive() && mTransitionWaitFrames == 0) {
            mIsStartTransition = false;
            mInScriptTransition = false;
        }
    }
    if (mPausedOnNextScriptLoading) {
        tNISListEntry* entry = &mList[mNextPendingScriptIndex];
        bool ready;
        if (!IsVideo(entry)) {
            ready = mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == 2;
        } else {
            ready = entry->scriptHandle >= 0;
        }
        if (ready) {
            DoPause(false, true);
            PlayNextScript();
        }
        return;
    }
    if (mDoSkip != 0) {
        if (--mDoSkip == 0) {
            if (mInScriptTransition) {
                SSXApp->Game->getTransitionMan(0)->EndTransition();
                mIsStartTransition = false;
                mInScriptTransition = false;
                mTransitionWaitFrames = 0;
            }
            PlayNextScriptOnAvailable();
            return;
        }
    }
    tNISListEntry* entry = &mList[0];
    bool done = false;
    if (!IsVideo(entry)) {
        if (mpNISEngine->GetRequestState(entry->scriptHandle) == 2 ||
            mpNISEngine->IsRequestPlaybackEnding(entry->scriptHandle)) {
            done = true;
        }
    } else if (mpNISEngine->IsVideoOnLastFrame()) {
        DoTransitionToNext();
        done = true;
    }
    if (done) {
        PlayNextScriptOnAvailable();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DoSkip__8tNISList);
#ifdef SKIP_ASM
// Skips the playing script if its entry allows it (control bit 0): sets up the next script and drops the
// request or video that was pending for it.
void tNISList::DoSkip()
{
    if (mState != 3 || mDoSkip != 0) {
        return;
    }
    if (!(mList[0].controlBits & 1)) {
        return;
    }
    mDoSkip = 1;
    if (mNextPendingScriptIndex < 0) {
        SetupNextScript(1, true);
        return;
    }
    int next = SetupNextScript(mNextPendingScriptIndex, true);
    if (next != mNextPendingScriptIndex) {
        tNISListEntry* entry = &mList[mNextPendingScriptIndex];
        if (!IsVideo(entry)) {
            mpNISEngine->ReleaseRequest(entry->scriptHandle);
            entry->scriptHandle = -1;
        } else if (entry->scriptHandle >= 0) {
            mpNISEngine->ResetVideoEngine();
        }
        mNextPendingScriptIndex = next;
    }
    if (next >= 0) {
        PlayNextScriptOnAvailable();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsSkipAllowed__8tNISList);
#ifdef SKIP_ASM
// Only a playing sequence that allows it (bit 0 of its control bits), and not while waiting for the next one.
bool tNISList::IsSkipAllowed()
{
    if (mState != 3) {
        return false;
    }
    int allowed = 0;
    if (mList[0].controlBits & 1) {
        allowed = !mPausedOnNextScriptLoading;
    }
    return allowed;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPauseMenuAllowed__8tNISList);
#ifdef SKIP_ASM
// Only a playing sequence can forbid the pause menu (bit 2 of its control bits).
bool tNISList::IsPauseMenuAllowed()
{
    if (mState != 3) {
        return true;
    }
    return (mList[0].controlBits >> 2) & 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00277100__8tNISList);
#ifdef SKIP_ASM
bool tNISList::func_00277100()
{
    if (mState == 1) {
        return false;
    }
    if (mNextPendingScriptIndex < 0) {
        return true;
    }
    tNISListEntry* entry = &mList[mNextPendingScriptIndex];
    if (IsVideo(entry)) {
        return entry->scriptHandle >= 0;
    }
    return mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == 2;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsListFull__8tNISList);
#ifdef SKIP_ASM
bool tNISList::IsListFull()
{
    return mList.IsFull();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPlayingScriptOwner__8tNISListP17cScriptPlayerMain);
#ifdef SKIP_ASM
// Whether player runs the script now playing at the head of the list.
bool tNISList::IsPlayingScriptOwner(cScriptPlayerMain* player)
{
    if (mState != 3) {
        return false;
    }
    tNISListEntry* entry = &mList[0];
    if (IsVideo(entry)) {
        return false;
    }
    return player == ScriptEngine->GetRequestPlayerByReqHandle(entry->scriptHandle);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00277248__8tNISList);
#ifdef SKIP_ASM
// Whether a video is playing at the head of the list.
int tNISList::func_00277248()
{
    return mState == 3 ? IsVideo(&mList[0]) : 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPausedPendingNextScript__8tNISList);
#ifdef SKIP_ASM
bool tNISList::IsPausedPendingNextScript()
{
    bool paused = false;
    if (mState == 3) {
        paused = mPausedOnNextScriptLoading != 0;
    }
    return paused;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsInTransition__8tNISList);
#ifdef SKIP_ASM
bool tNISList::IsInTransition()
{
    return mInScriptTransition;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptPlay__8tNISListiP17cScriptPlayerMain);
#ifdef SKIP_ASM
// A transport script (one whose header says so) switches to the custom transport irradiance.
void tNISList::OnScriptPlay(int requestHandle, cScriptPlayerMain* player)
{
    if (IsPlayingScriptOwner(player)) {
        tSSXScriptHeader* header = GetSSXScriptHeader(player);
        const char* irradiance = "TRANSP";
        if (header->isTransport) {
            cRenderStateMan::setCustomIrradiance(irradiance);
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptUpdate__8tNISListiP17cScriptPlayerMainff);
#ifdef SKIP_ASM
// A cut-scene list starts the transition to the next sequence when the script's end fade begins.
void tNISList::OnScriptUpdate(int requestHandle, cScriptPlayerMain* player, float currFrame, float frameDelta)
{
    if (IsPlayingScriptOwner(player) && mIsCutSceneHandler && !player->IsLoopingScript()) {
        tSSXScriptHeader* header = GetSSXScriptHeader(player);
        int updatesLeft = player->GetNumUpdatesToEndLeft();
        if (header->endFadeToTransitionFrames >= updatesLeft + 1) {
            DoTransitionToNext();
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptStopping__8tNISListiP17cScriptPlayerMain);
#ifdef SKIP_ASM
void tNISList::OnScriptStopping(int requestHandle, cScriptPlayerMain* player)
{
    if (IsPlayingScriptOwner(player)) {
        if (mTransitionWaitFrames != 0) {
            mpNISEngine->PauseScript(requestHandle);
        }
        WaitOnPendingNextScript();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptStop__8tNISListiP17cScriptPlayerMain);
#ifdef SKIP_ASM
// A transport script going away clears the custom irradiance again.
void tNISList::OnScriptStop(int requestHandle, cScriptPlayerMain* player)
{
    if (IsPlayingScriptOwner(player)) {
        if (GetSSXScriptHeader(player)->isTransport) {
            cRenderStateMan::setCustomIrradiance(0);
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SetupNextScript__8tNISListib);
#ifdef SKIP_ASM
// Requests the first script (or readies the video) from index on that can be set up; returns its index or -1.
int tNISList::SetupNextScript(int index, bool skip)
{
    int i;
    int count = mList.GetNumEntries();
    for (i = index; i < count; i++) {
        tNISListEntry* entry = &mList[i];
        if (skip && (entry->controlBits & 2)) {
            continue;
        }
        if (entry->scriptHandle >= 0) {
            return i;
        }
        if (!IsVideo(entry)) {
            if (entry->scriptIndex >= 0) {
                entry->scriptHandle = mpNISEngine->RequestScriptByIndex(
                    entry->scriptIndex, entry->aiCharIndexMain, entry->aiCharIndexSupport0,
                    entry->aiCharIndexSupport1);
            } else {
                entry->scriptHandle = mpNISEngine->RequestScriptByCategory(
                    static_cast<eSSXScriptCategory>(entry->category), entry->aiCharIndexMain,
                    entry->aiCharIndexSupport0, entry->aiCharIndexSupport1);
            }
            if (entry->scriptHandle >= 0) {
                return i;
            }
        } else {
            if (mpNISEngine->mpPlayer == 0) {
                const tVideoDB* video = GetVideoDBRecord(entry);
                if (mpNISEngine->ReadyVideo(video->pFileName)) {
                    entry->scriptHandle = 0;
                }
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", RemoveFromHead__8tNISListi);
#ifdef SKIP_ASM
// Drops up to count entries from the head: releases each one's script request, or for a playing video sends its
// music event (the end event if the video reached its last frame, else the skip event) and resets the video.
void tNISList::RemoveFromHead(int count)
{
    while (count != 0) {
        if (mList.IsEmpty()) {
            return;
        }
        tNISListEntry entry = mList[0];
        if (entry.scriptHandle >= 0) {
            if (!IsVideo(&entry)) {
                mpNISEngine->ReleaseRequest(entry.scriptHandle);
            } else {
                if (mpNISEngine->mIsPlaying) {
                    const tVideoDB* video = GetVideoDBRecord(&entry);
                    int musicEvent;
                    if (mpNISEngine->IsVideoOnLastFrame()) {
                        musicEvent = video->musicEventEnd;
                    } else {
                        musicEvent = video->musicEventSkip;
                    }
                    if (musicEvent >= 0) {
                        cAudioInterface::bxAudio()->GetMusicSys()->unknownSlot4(musicEvent);
                    }
                }
                mpNISEngine->ResetVideoEngine();
            }
        }
        mList.RemoveFromHead(0);
        count--;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", WaitOnPendingNextScript__8tNISList);
#ifdef SKIP_ASM
// Pauses the list while the next queued script is still loading (request state 1).
void tNISList::WaitOnPendingNextScript()
{
    int next = mNextPendingScriptIndex;
    if (next >= 0) {
        tNISListEntry* entry = &mList[next];
        bool loading;
        if (!IsVideo(entry)) {
            loading = mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == 1;
        } else {
            loading = entry->scriptHandle < 0;
        }
        if (loading) {
            DoPause(true, true);
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", CheckOnLoading__8tNISList);
#ifdef SKIP_ASM
// While loading: a video is ready at once, a script once its request reaches state 2.
void tNISList::CheckOnLoading()
{
    if (mState == 1) {
        tNISListEntry* entry = &mList[0];
        if (!IsVideo(entry)) {
            int requestState = mpNISEngine->GetRequestState(entry->scriptHandle);
            if (requestState == 2) {
                mState = requestState;
            }
        } else {
            mState = 2;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayNextScriptOnAvailable__8tNISList);
#ifdef SKIP_ASM
void tNISList::PlayNextScriptOnAvailable()
{
    WaitOnPendingNextScript();
    if (!mPausedOnNextScriptLoading) {
        PlayNextScript();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayNextScript__8tNISList);
#ifdef SKIP_ASM
// Moves on to the next script in the list, or, when there is none, resets the list and ends the cut scene
// (over the rest of the view's transition if one is running, else over half a second).
void tNISList::PlayNextScript()
{
    if (mNextPendingScriptIndex > 0) {
        mDoSkip = 0;
        RemoveFromHead(mNextPendingScriptIndex);
        mNumScriptsToSkipInProgress = 0;
        mNextPendingScriptIndex = -1;
        tNISListEntry* entry = &mList[0];
        if (!IsVideo(entry)) {
            mpNISEngine->PlayRequestScript(mViewIndex, entry->scriptHandle, false, (entry->controlBits >> 3) & 1);
            mpNISEngine->ForcePlayUpdate(entry->scriptHandle);
        } else {
            mpNISEngine->PlayVideo();
        }
        if (mInScriptTransition) {
            mIsStartTransition = true;
        }
        mNextPendingScriptIndex = SetupNextScript(1, false);
    } else {
        bool inScriptTransition = mInScriptTransition;
        Reset(false);
        if (mIsCutSceneHandler) {
            cCutSceneTransitionMan* cutScene = SSXApp->Game->CutSceneTransitionMan;
            cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
            if (inScriptTransition && transition->IsTransitionActive()) {
                cutScene->EndCutScene(transition->GetTransitionTimeLeft());
            } else {
                cutScene->EndCutScene(0.5f);
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DoTransitionToNext__8tNISList);
#ifdef SKIP_ASM
// Starts the transition out of the playing entry: a script's comes from its header (frames at 60 Hz), a
// video's from its record. Returns whether a transition to the next entry is now running.
bool tNISList::DoTransitionToNext()
{
    if (mInScriptTransition) {
        if (mIsStartTransition) {
            SSXApp->Game->getTransitionMan(0)->EndTransition();
            return false;
        }
        return true;
    }
    tNISListEntry* entry = &mList[0];
    if (!IsVideo(entry)) {
        tSSXScriptHeader* header = GetSSXScriptHeader(ScriptEngine->GetRequestPlayerByReqHandle(entry->scriptHandle));
        cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
        if (transition->IsTransitionActive()) {
            transition->EndTransition();
        }
        if (header->endFadeToTransitionFrames + header->endHoldTransitionFrames + header->endFadeFromTransitionFrames > 0) {
            if (header->endTransitionType != 7) {
                cTransitionObj* transitionIn =
                    mpNISEngine->MakeTransitionObject(header->endTransitionType, header->endTransitionColour);
                if (transitionIn == 0) {
                    return false;
                }
                cTransitionObj* transitionOut =
                    mpNISEngine->MakeTransitionObject(header->endTransitionType, header->endTransitionColour);
                transition->StartTransition(eTransitionInitiator_NIS, transitionIn, transitionOut,
                                            header->endFadeToTransitionFrames * (1.0f / 60.0f),
                                            header->endHoldTransitionFrames * (1.0f / 60.0f),
                                            header->endFadeFromTransitionFrames * (1.0f / 60.0f), false, 0);
                mTransitionWaitFrames = header->endFadeToTransitionFrames + header->endHoldTransitionFrames;
            } else {
                transition->StartTransitionScreenGrab(eTransitionInitiator_NIS,
                                                      ScriptEngine->MakeTransitionObject(7, header->endTransitionColour),
                                                      header->endFadeToTransitionFrames * (1.0f / 60.0f), 0);
                mTransitionWaitFrames = 0;
            }
            if (mTransitionWaitFrames > 0) {
                mIsStartTransition = false;
                mInScriptTransition = true;
            }
        }
    } else {
        const tVideoDB* video = GetVideoDBRecord(entry);
        cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
        if (transition->IsTransitionActive()) {
            transition->EndTransition();
        }
        if (video->transitionOutTime > 0.0f) {
            if (video->transitionOut != 7) {
                transition->StartTransitionOut(eTransitionInitiator_NIS,
                                               mpNISEngine->MakeTransitionObject(video->transitionOut, video->transitionColour),
                                               video->transitionOutTime);
                mTransitionWaitFrames = 0;
            } else {
                transition->StartTransitionScreenGrab(eTransitionInitiator_NIS,
                                                      ScriptEngine->MakeTransitionObject(7, video->transitionColour),
                                                      video->transitionOutTime, 0);
                mTransitionWaitFrames = 0;
            }
        }
    }
    return mInScriptTransition;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DoPause__8tNISListbT1);
#ifdef SKIP_ASM
// Pauses or resumes the playing entry (and the cut scene's transitions). Pauses nest, except the one for a
// next script that is still loading, which is a flag of its own.
void tNISList::DoPause(bool pauseList, bool isPauseOnLoading)
{
    if (mState != 3) {
        return;
    }
    if (!isPauseOnLoading) {
        int numPause = mNumPause;
        if (pauseList) {
            mNumPause = numPause + 1;
            if (numPause != 0) {
                return;
            }
        } else {
            if (numPause <= 0) {
                return;
            }
            if (--mNumPause != 0) {
                return;
            }
        }
        if (mPausedOnNextScriptLoading) {
            return;
        }
    } else {
        if (mPausedOnNextScriptLoading == pauseList) {
            return;
        }
        mPausedOnNextScriptLoading = pauseList;
        if (mNumPause != 0) {
            return;
        }
    }
    if (pauseList) {
        tNISListEntry* entry = &mList[0];
        if (!IsVideo(entry)) {
            int state = mpNISEngine->GetRequestState(entry->scriptHandle);
            if (state >= 3 && state <= 5) {
                mpNISEngine->PauseScript(entry->scriptHandle);
            }
        } else {
            mpNISEngine->PauseVideo(true);
        }
        if (mIsCutSceneHandler) {
            SSXApp->Game->CutSceneTransitionMan->Pause(true);
            cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
            if (transition->IsTransitionActive()) {
                transition->PauseTransition(true);
            }
        }
    } else {
        tNISListEntry* entry = &mList[0];
        if (!IsVideo(entry)) {
            if (mpNISEngine->GetRequestState(entry->scriptHandle) == 5) {
                mpNISEngine->ResumeScript(entry->scriptHandle);
            }
        } else {
            mpNISEngine->PauseVideo(false);
        }
        if (mIsCutSceneHandler) {
            SSXApp->Game->CutSceneTransitionMan->Pause(false);
            cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
            if (transition->IsTransitionActive()) {
                transition->PauseTransition(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsVideo__8tNISListP13tNISListEntry);
#ifdef SKIP_ASM
// Categories from 29 on are videos.
bool tNISList::IsVideo(tNISListEntry* entry)
{
    return entry->category >= 29;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetVideoDBRecord__8tNISListP13tNISListEntry);
#ifdef SKIP_ASM
// The video table record for the entry's category; there is one table for widescreen mode 2 and one for others.
const tVideoDB* tNISList::GetVideoDBRecord(tNISListEntry* entry)
{
    tBEOptionDB options =
        static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))->getOptions();
    return options.iUseWidescreen == 2 ? &D_004823DC[entry->category] : &D_0048247C[entry->category];
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Clear__18tSSXScriptBankInfo);
#ifdef SKIP_ASM
void tSSXScriptBankInfo::Clear()
{
    dataBankHandle = 0;
    dataIdentifier = -1;
    asyncHandle = 0;
    dynamicMem = false;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", __16cSSXScriptEngine);
#ifdef SKIP_ASM
cSSXScriptEngine::cSSXScriptEngine()
    : cDataManager(0, 0x100), mAnimationBankManager(0, 10, 0xF0), mSoundBankManager(0, 10, 0x11)
{
    mpMasterTableHeader = 0;
    mpMasterTable = 0;
    mpMasterTableDebug = 0;
    mFilterTableAsyncHandle = 0;
    mpFilterTableHeader = 0;
    mpCategoryFilterTable = 0;
    mpSetupInfoHeap = 0;
    mpSetupInfoUnused = 0;
    ScriptEngine = this;
    mAttachingBank = 10;
    mPlayingNISList = keNISList_Num;
    mpNISLists = 0;
    mNumFramesNoSkip = 0;
    mNumAsyncs = 0;
    mpIdleLists = 0;
    int i;
    for (i = 0; i < 50; i++) {
        mpAnchorTableDB[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        mScriptDataBanks[i].Clear();
    }
    for (i = 0; i < 2; i++) {
        mObjectCameraManager[i].SetViewIndex(i);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", _$_16cSSXScriptEngine);
#ifdef SKIP_ASM
cSSXScriptEngine::~cSSXScriptEngine()
{
    if (mpMasterTableHeader != 0) {
        DeInitOnce();
    }
    ScriptEngine = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", InitOnce__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Loads the master script table and, when there is one, its debug names, then sets up the base engine.
void cSSXScriptEngine::InitOnce()
{
    mpMasterTableHeader = static_cast<tSSXHiveScriptMasterTableHeader*>(FILE_loadz(kpScriptMasterTableFilename, 0));
    mpMasterTable = &mpMasterTableHeader->masterTableStart;
    mpMasterTableDebug = static_cast<char*>(FILE_loadz(kpScriptMasterTableDebugFilename, 0));
    if (mpMasterTableDebug) {
        for (int i = 0; i < mpMasterTableHeader->numScripts; i++) {
            mpMasterTable[i].debugNamePtr = reinterpret_cast<int>(mpMasterTableDebug) + mpMasterTable[i].debugNamePtr;
        }
    } else {
        for (int i = 0; i < mpMasterTableHeader->numScripts; i++) {
            mpMasterTable[i].debugNamePtr = 0;
        }
    }
    mNumFramesNoSkip = 0;
    mNumAsyncs = 0;
    SetupBXEngine(mpMasterTableHeader->numScripts, 10, 0x4000);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DeInitOnce__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::DeInitOnce()
{
    PurgeBXEngine();
    MEM_free(mpMasterTableHeader);
    if (mpMasterTableDebug) {
        MEM_free(const_cast<char*>(mpMasterTableDebug));
    }
    mpMasterTableHeader = 0;
    mpMasterTable = 0;
    mpMasterTableDebug = 0;
    mNumFramesNoSkip = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Load__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Builds the free list of script setup infos, loads the main script bank, starts the script objects and creates
// the NIS lists (cut-scene handlers) and the idle lists (one per view).
void cSSXScriptEngine::Load()
{
    mpSetupInfoHeap = new ("SetupInfoHeap", 0, 0) tSSXScriptSetupInfoLinked[10];
    for (int i = 0; i < 10; i++) {
        mpSetupInfoHeap[i].mainCharAIIndex = -1;
        mpSetupInfoHeap[i].supportChar0AIIndex = -1;
        mpSetupInfoHeap[i].supportChar1AIIndex = -1;
        mpSetupInfoHeap[i].viewIndex = -1;
        mpSetupInfoHeap[i].pNext = &mpSetupInfoHeap[i + 1];
    }
    mpSetupInfoHeap[9].pNext = 0;
    mpSetupInfoUnused = mpSetupInfoHeap;
    SyncLoadScriptBank(0, kScriptMainDataBankFilename, 0, -1, 0, 0);
    for (int i = 0; i < 2; i++) {
        mObjectCameraManager[i].InitScriptObject();
    }
    int i;
    mObjectGameState.InitScriptObject();
    mObjectEvent.InitScriptObject();
    mpNISLists = new ("NISLists", 0, 0) tNISList[2];
    for (i = 0; i < 2; i++) {
        mpNISLists[i].mpNISEngine = this;
    }
    mpIdleLists = new ("IdleLists", 0, 0) tNISList[2];
    for (i = 0; i < 2; i++) {
        mpIdleLists[i].mpNISEngine = this;
        mpIdleLists[i].mIsCutSceneHandler = false;
        mpIdleLists[i].mViewIndex = i;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Purge__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Undoes Load: ends every script, releases the requests, the script objects, the track and the script banks,
// detaches all data, stops the video and frees the lists.
void cSSXScriptEngine::Purge()
{
    ForceEndScriptsAll();
    ReleaseRequestAll();
    for (int i = 0; i < 2; i++) {
        mObjectCameraManager[i].DeInitScriptObject();
    }
    mObjectGameState.DeInitScriptObject();
    mObjectEvent.DeInitScriptObject();
    PurgeTrack();
    for (int bank = 0; bank < 10; bank++) {
        PurgeScriptBank(bank);
    }
    DetachAll();
    ResetVideoEngine();
    delete[] mpNISLists;
    delete[] mpSetupInfoHeap;
    delete[] mpIdleLists;
    cRenderStateMan::setInNIS(false);
    ClearNISPlayListState();
    mpNISLists = 0;
    mpSetupInfoHeap = 0;
    mpSetupInfoUnused = 0;
    mpIdleLists = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Init__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::Init()
{
    mNumFramesNoSkip = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DeInit__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::DeInit()
{
    mNumFramesNoSkip = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Update__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Updates the NIS and idle lists, the script engine, the video and the script objects. While a NIS list plays,
// any player's NIS skip button skips (if allowed), and the HUD's load indicator shows while the next script
// loads.
void cSSXScriptEngine::Update()
{
    for (int i = 0; i < 2; i++) {
        mpNISLists[i].Update();
    }
    for (int i = 0; i < 2; i++) {
        mpIdleLists[i].Update();
    }
    cBXScriptEngine::Update();
    UpdateVideo();
    for (int i = 0; i < 2; i++) {
        mObjectCameraManager[i].Update();
    }
    mObjectEvent.Update();
    if (mPlayingNISList != keNISList_Num) {
        tNISList* list = &mpNISLists[mPlayingNISList];
        if (list->IsSkipAllowed()) {
            cAI* ai = SSXApp->Game->AI;
            int numPlayers = ai->NumberOfPlayersAllocated;
            for (int player = 0; player < numPlayers; player++) {
                cInput* input = ai->Players[player]->Input;
                if (input->Pad->getNumButtons() != 0 && mNumFramesNoSkip == 0 && input->getState(kIS_NISSkip)) {
                    list->DoSkip();
                    goto skipped;
                }
            }
        }
    skipped:
        if (list->GetState() != 3) {
            ClearNISPlayListState();
        }
        if (SSXApp->Game->UI->mStateStack.findState(GetHashValue32("hud")) != 0) {
            if (list->IsPausedPendingNextScript()) {
                SSXApp->Game->LoadIndicator->Show(cBXLoadIndicator::keLoadIndicator_NIS);
            } else {
                SSXApp->Game->LoadIndicator->Hide(cBXLoadIndicator::keLoadIndicator_NIS);
            }
        }
    }
    if (mNumFramesNoSkip > 0) {
        mNumFramesNoSkip--;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", UpdateLoad__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Finishes the asynchronous loads that are done: the track's filter table, then each script bank.
void cSSXScriptEngine::UpdateLoad()
{
    if (mNumAsyncs) {
        if (mFilterTableAsyncHandle && ASYNCFILE_getstatus(mFilterTableAsyncHandle)) {
            ProcessAsyncLoadTrackTableComplete(mFilterTableAsyncHandle);
        }
        for (int i = 0; i < 10; i++) {
            int asyncHandle = mScriptDataBanks[i].asyncHandle;
            if (asyncHandle && ASYNCFILE_getstatus(asyncHandle)) {
                ProcessAsyncLoadScriptBankComplete(asyncHandle);
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Render__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::Render()
{
    RenderVideo();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", Restart__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::Restart()
{
    ResetNISListAll();
    ResetIdleListAll();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AttachAnchorDataTable__16cSSXScriptEngineiPCc);
#ifdef SKIP_ASM
void cSSXScriptEngine::AttachAnchorDataTable(int worldSectionID, const char* pData)
{
    int section = SSXApp->getGame()->SectionMan->getBESectionIDFromWorldSectionID(worldSectionID);
    mpAnchorTableDB[section] = (tResourceID*)pData;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DetachAnchorDataTable__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::DetachAnchorDataTable(int worldSectionID)
{
    int section = SSXApp->getGame()->SectionMan->getBESectionIDFromWorldSectionID(worldSectionID);
    mpAnchorTableDB[section] = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ForceEndScriptsAll__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::ForceEndScriptsAll()
{
    ResetNISListAll();
    ResetIdleListAll();
    StopScriptAll();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ForcePlayUpdate__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// After the base update, each view's camera manager is updated if the player uses its object.
bool cSSXScriptEngine::ForcePlayUpdate(int requestHandle)
{
    bool updated = cBXScriptEngine::ForcePlayUpdate(requestHandle);
    if (updated) {
        for (int i = 0; i < 2; i++) {
            cScriptObjCameraManager* manager = &mObjectCameraManager[i];
            int objID = manager->mObjID;
            if (IsObjInUseByPlayer(objID, GetRequestPlayerByReqHandle(requestHandle)->mID)) {
                manager->Update();
            }
        }
    }
    return updated;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AsyncLoadTrack__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Starts loading the new race location's script filter table and its script bank (bank 1).
void cSSXScriptEngine::AsyncLoadTrack()
{
    cBXString location(
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getLocation()->fileName);
    cBXString fileName = "data/scripts/scdat.big|data/scripts/scfilter" + location + ".dat";
    mFilterTableAsyncHandle = ASYNCFILE_load(fileName, 0);
    if (mFilterTableAsyncHandle != 0) {
        mNumAsyncs++;
    }
    fileName = "data/scripts/scdat.big|data/scripts/scdat_" + location + ".big";
    AsyncLoadScriptBank(1, fileName, 0, -1, 0, 0);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PurgeTrack__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Drops the track's script data: a pending filter-table load, the track bank and the filter table.
void cSSXScriptEngine::PurgeTrack()
{
    if (mFilterTableAsyncHandle != 0) {
        ASYNCFILE_cancel(mFilterTableAsyncHandle);
        ASYNCFILE_release(mFilterTableAsyncHandle, 0, 0);
        mNumAsyncs--;
    }
    PurgeScriptBank(1);
    if (mpFilterTableHeader != 0) {
        MEM_free(mpFilterTableHeader);
    }
    mFilterTableAsyncHandle = 0;
    mpFilterTableHeader = 0;
    mpCategoryFilterTable = 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsLoadTrackComplete__16cSSXScriptEngine);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsLoadTrackComplete()
{
    UpdateLoad();
    return mFilterTableAsyncHandle == 0 && !IsBankLoading(1);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPauseMenuAllowed__16cSSXScriptEngine);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsPauseMenuAllowed()
{
    if (mPlayingNISList == keNISList_Num)
    {
        return true;
    }
    return mpNISLists[mPlayingNISList].IsPauseMenuAllowed();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", DisallowNISListSkip__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::DisallowNISListSkip(int numFrames)
{
    mNumFramesNoSkip = numFrames;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00278DF0__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// Sets both main lists' view.
void cSSXScriptEngine::func_00278DF0(int viewIndex)
{
    for (int i = 0; i < 2; i++) {
        mpNISLists[i].mViewIndex = viewIndex;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00278E20__16cSSXScriptEngine8eNISListii);
#ifdef SKIP_ASM
int cSSXScriptEngine::func_00278E20(eNISList list, int category, int controlBits)
{
    return mpNISLists[list].AddByVideoCategory(category, controlBits);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptCategory__16cSSXScriptEngine8eNISList18eSSXScriptCategoryibiii);
#ifdef SKIP_ASM
void cSSXScriptEngine::AddToNISListByScriptCategory(eNISList list, eSSXScriptCategory category, int viewIndex, bool flag, int arg0, int arg1, int arg2)
{
    mpNISLists[list].AddByScriptCategory(category, viewIndex, flag, arg0, arg1, arg2);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptIndex__16cSSXScriptEngine8eNISListiiiii);
#ifdef SKIP_ASM
void cSSXScriptEngine::AddToNISListByScriptIndex(eNISList list, int scriptIndex, int arg0, int arg1, int arg2, int arg3)
{
    mpNISLists[list].AddByScriptIndex(scriptIndex, arg0, arg1, arg2, arg3);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptHashID__16cSSXScriptEngine8eNISListUiiiii);
#ifdef SKIP_ASM
// Adds the script with this hash, if the master table has it.
void cSSXScriptEngine::AddToNISListByScriptHashID(eNISList list, unsigned int hashID, int arg0, int arg1, int arg2, int arg3)
{
    for (int i = 0; i < mpMasterTableHeader->numScripts; i++) {
        if (mpMasterTable[i].hashID == hashID) {
            AddToNISListByScriptIndex(list, i, arg0, arg1, arg2, arg3);
            return;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ReadyNISList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
void cSSXScriptEngine::ReadyNISList(eNISList list)
{
    mpNISLists[list].ReadyList(tNISList::kePlayOnReady_No);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayNISList__16cSSXScriptEngine8eNISListbT2);
#ifdef SKIP_ASM
// Starts a list. Unless it reports state 3 (playing), no list counts as playing afterwards.
int cSSXScriptEngine::PlayNISList(eNISList list, bool arg0, bool arg1)
{
    mPlayingNISList = list;
    cRenderStateMan::setInNIS(true);
    int state = mpNISLists[list].Play(arg0, arg1);
    if (state != 3) {
        mPlayingNISList = keNISList_Num;
        cRenderStateMan::setInNIS(false);
    }
    return state;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00278FF8__16cSSXScriptEngine8eNISListT1);
#ifdef SKIP_ASM
// Moves one list's entries into another.
int cSSXScriptEngine::func_00278FF8(eNISList to, eNISList from)
{
    if (to == from) {
        return 1;
    } else {
        return mpNISLists[to].TransferFromNISList(&mpNISLists[from]);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PauseNISList__16cSSXScriptEngine8eNISListb);
#ifdef SKIP_ASM
void cSSXScriptEngine::PauseNISList(eNISList list, bool pauseList)
{
    mpNISLists[list].Pause(pauseList);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SkipNISListScripts__16cSSXScriptEngine8eNISListib);
#ifdef SKIP_ASM
void cSSXScriptEngine::SkipNISListScripts(eNISList list, int count, bool skip)
{
    mpNISLists[list].SkipForward(count, skip);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ResetNISList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
void cSSXScriptEngine::ResetNISList(eNISList list)
{
    mpNISLists[list].Reset(true);
    if (mPlayingNISList == list) {
        ClearNISPlayListState();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ResetNISListAll__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::ResetNISListAll()
{
    for (int i = 0; i < 2; i++) {
        ResetNISList((eNISList)i);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListScriptCategory__16cSSXScriptEngine8eNISListi);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListScriptCategory(eNISList list, int index)
{
    return mpNISLists[list].GetScriptCategory(index);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListVideoCategory__16cSSXScriptEngine8eNISListi);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListVideoCategory(eNISList list, int index)
{
    return mpNISLists[list].GetVideoCategory(index);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListScriptIndex__16cSSXScriptEngine8eNISListi);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListScriptIndex(eNISList list, int index)
{
    return mpNISLists[list].GetScriptIndex(index);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListState__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListState(eNISList list)
{
    UpdateLoad();
    return mpNISLists[list].GetState();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListPlayState__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListPlayState(eNISList list)
{
    return mpNISLists[list].GetPlayState();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListLength__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListLength(eNISList list)
{
    return mpNISLists[list].GetLength();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00279270__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
bool cSSXScriptEngine::func_00279270(eNISList list)
{
    return mpNISLists[list].func_00277100();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsActiveNISInTransition__16cSSXScriptEngine);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsActiveNISInTransition()
{
    if (mPlayingNISList == keNISList_Num) {
        return false;
    }
    return mpNISLists[mPlayingNISList].IsInTransition();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsActiveNISSkippable__16cSSXScriptEngine);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsActiveNISSkippable()
{
    if (mPlayingNISList == keNISList_Num) {
        return true;
    }
    bool skippable = false;
    if (mNumFramesNoSkip == 0 && mpNISLists[mPlayingNISList].IsSkipAllowed()) {
        skippable = mpNISLists[mPlayingNISList].GetPlayState() != 3;
    }
    return skippable;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPlayingNISListPlayer__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsPlayingNISListPlayer(cScriptPlayerMain* pPlayer)
{
    if (mPlayingNISList == keNISList_Num) {
        return false;
    }
    return mpNISLists[mPlayingNISList].IsPlayingScriptOwner(pPlayer);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_002793B8__16cSSXScriptEngine8eNISList18eSSXScriptCategorybiii);
#ifdef SKIP_ASM
// The idle lists' version of AddToNISListByScriptCategory.
int cSSXScriptEngine::func_002793B8(eNISList list, eSSXScriptCategory category, bool flag, int arg0, int arg1,
                                    int arg2)
{
    return mpIdleLists[list].AddByScriptCategory(category, flag ? 8 : 0, false, arg0, arg1, arg2);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_002793F8__16cSSXScriptEngine8eNISListb);
#ifdef SKIP_ASM
int cSSXScriptEngine::func_002793F8(eNISList list, bool noTransition)
{
    return mpIdleLists[list].ReadyList(noTransition ? tNISList::kePlayOnReady_YesWithNoTransition
                                                    : tNISList::kePlayOnReady_No);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00279428__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::func_00279428(eNISList list)
{
    return mpIdleLists[list].Play(false, false);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_00279458__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
void cSSXScriptEngine::func_00279458(eNISList list)
{
    mpIdleLists[list].Reset(true);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ResetIdleListAll__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::ResetIdleListAll()
{
    for (int i = 0; i < 2; i++) {
        mpIdleLists[i].Reset(true);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_002794E0__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::func_002794E0(eNISList list)
{
    UpdateLoad();
    return mpIdleLists[list].GetState();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", RequestScriptByCategory__16cSSXScriptEngine18eSSXScriptCategoryiii);
#ifdef SKIP_ASM
// Requests a script picked from the category, set up for the main and support characters. Returns the request
// handle, or a negative value on failure (-1 when no script fits).
int cSSXScriptEngine::RequestScriptByCategory(eSSXScriptCategory category, int mainCharAIIndex,
                                              int supportChar0AIIndex, int supportChar1AIIndex)
{
    const tSSXHiveScriptFilter* filter =
        GetScriptFromCategory(category, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
    if (filter == 0) {
        return -1;
    }
    tSSXScriptSetupInfo* info = AllocScriptSetupInfo();
    info->mainCharAIIndex = mainCharAIIndex;
    info->supportChar0AIIndex = supportChar0AIIndex;
    info->supportChar1AIIndex = supportChar1AIIndex;
    int handle = RequestAnimationScript(filter->scriptIndex, info);
    if (handle < 0) {
        ReleaseScriptSetupInfo(info);
    }
    return handle;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", RequestScriptByIndex__16cSSXScriptEngineiiii);
#ifdef SKIP_ASM
// Requests one script, set up for the given characters (an AI index out of range becomes -1).
int cSSXScriptEngine::RequestScriptByIndex(int scriptIndex, int mainCharAIIndex, int supportChar0AIIndex,
                                           int supportChar1AIIndex)
{
    int numRiders = SSXApp->Game->AI->NumberOfRidersAllocated;
    if (mainCharAIIndex < 0 || mainCharAIIndex >= numRiders) {
        mainCharAIIndex = -1;
    }
    if (supportChar0AIIndex < 0 || supportChar0AIIndex >= numRiders) {
        supportChar0AIIndex = -1;
    }
    if (supportChar1AIIndex < 0 || supportChar1AIIndex >= numRiders) {
        supportChar1AIIndex = -1;
    }
    tSSXScriptSetupInfo* info = AllocScriptSetupInfo();
    info->mainCharAIIndex = mainCharAIIndex;
    info->supportChar0AIIndex = supportChar0AIIndex;
    info->supportChar1AIIndex = supportChar1AIIndex;
    int handle = RequestAnimationScript(scriptIndex, info);
    if (handle < 0) {
        ReleaseScriptSetupInfo(info);
    }
    return handle;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_002796B8__16cSSXScriptEngineUiiii);
#ifdef SKIP_ASM
// Requests the script with this hash; -1 if the master table lacks it.
int cSSXScriptEngine::func_002796B8(unsigned int hashID, int mainCharAIIndex, int supportChar0AIIndex,
                                    int supportChar1AIIndex)
{
    for (int i = 0; i < mpMasterTableHeader->numScripts; i++) {
        if (mpMasterTable[i].hashID == hashID) {
            return RequestScriptByIndex(i, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayRequestScript__16cSSXScriptEngineiibT3);
#ifdef SKIP_ASM
// Plays a requested script for a view: the view goes into the script's setup info first.
int cSSXScriptEngine::PlayRequestScript(int viewIndex, int requestHandle, bool autoRecycle, bool loop)
{
    cScriptPlayerMain* player = GetRequestPlayerByReqHandle(requestHandle);
    GetScriptSetupInfo(player)->viewIndex = viewIndex;
    return PlayScript(requestHandle, autoRecycle, loop);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SelectScriptFromCategory__16cSSXScriptEngine18eSSXScriptCategoryiii);
#ifdef SKIP_ASM
int cSSXScriptEngine::SelectScriptFromCategory(eSSXScriptCategory category, int arg0, int arg1, int arg2)
{
    const tSSXHiveScriptFilter* filter = GetScriptFromCategory(category, arg0, arg1, arg2);
    if (filter == 0) {
        return -1;
    }
    return filter->scriptIndex;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnDataUnavailable__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// Script data that isn't loaded is streamed in from its own bank file.
bool cSSXScriptEngine::OnDataUnavailable(int scriptDataIndex)
{
    char fileName[128];
    sprintf(fileName, "%s%08d.big", "data/scripts/scdat.big|data/scripts/", scriptDataIndex);
    AsyncLoadScriptBank(GetNextAvailableAsyncBankID(), fileName, 0x100, scriptDataIndex, 0, 0);
    return true;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnPendingDataCancelled__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnPendingDataCancelled(int dataIdentifier)
{
    CancelAsyncLoadScriptBank(GetBankNumberByDataIdentifier(dataIdentifier, 2), dataIdentifier);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptDataReleased__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnScriptDataReleased(int dataIdentifier)
{
    int bank = GetBankNumberByDataIdentifier(dataIdentifier, 2);
    if (bank >= 0)
    {
        PurgeScriptBank(bank);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnAttachData__16cSSXScriptEnginePCcPviRPvT4);
#ifdef SKIP_ASM
// Registers attached data by the first three letters of its name: a script (type 0), an animation bank (1)
// or a sound bank (2). The first user value is the type, the second the bank slot.
void cSSXScriptEngine::OnAttachData(const char* name, void* data, int size, void*& userData1, void*& userData2)
{
    if (strncmp("scr", name, 3) == 0) {
        tSSXScriptHeader* header = const_cast<tSSXScriptHeader*>(GetSSXScriptHeader(static_cast<char*>(data)));
        header->bankNum = mAttachingBank;
        userData1 = 0;
        AttachScript(data, header->scriptIndex);
    } else if (strncmp("anm", name, 3) == 0) {
        userData1 = reinterpret_cast<void*>(1);
        userData2 = reinterpret_cast<void*>(mAttachingBank);
        mAnimationBankManager.LinkBank(mAttachingBank, static_cast<char*>(data));
    } else if (strncmp("snd", name, 3) == 0) {
        userData1 = reinterpret_cast<void*>(2);
        userData2 = reinterpret_cast<void*>(mAttachingBank);
        mSoundBankManager.LinkBank(mAttachingBank, static_cast<char*>(data), size);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnDetachData__16cSSXScriptEnginePviT1T1);
#ifdef SKIP_ASM
// Releases attached data: a script (0), an animation bank (1) or a sound bank (2). The two user values OnAttachData
// handed out carry the type and the bank ID.
void cSSXScriptEngine::OnDetachData(void* pData, int size, void* dataType, void* dataID)
{
    switch (reinterpret_cast<int>(dataType)) {
    case 0:
        DetachScript(GetSSXScriptHeader(static_cast<char*>(pData))->scriptIndex);
        break;
    case 1:
        mAnimationBankManager.UnlinkBank(reinterpret_cast<int>(dataID));
        break;
    case 2:
        mSoundBankManager.UnlinkBank(reinterpret_cast<int>(dataID));
        break;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnStartScript__16cSSXScriptEngineP17cScriptPlayerMainiPv);
#ifdef SKIP_ASM
// Picks a random variation for each entity of a starting script. An actor entity only takes variations whose
// character mask fits the character playing its role, and that character is then used up.
void cSSXScriptEngine::OnStartScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData)
{
    int* chars = static_cast<int*>(pUserData);
    int roleBits[21];
    BuildCharacterBitRoleArray(roleBits, chars[0], chars[1], chars[2]);
    int allRoleBits = 0;
    for (int role = 0; role < 21; role++) {
        allRoleBits |= roleBits[role];
    }
    for (int i = 0; i < pPlayer->GetNumEntities(); i++) {
        cScriptPlayerEntity* entity = pPlayer->GetEntity(i);
        if (entity->GetType() == 5) {
            int numVariations = entity->GetNumVariations();
            if (numVariations < 2) {
                continue;
            }
            int candidates[32];
            int numCandidates = 0;
            for (int variation = 0; variation < numVariations; variation++) {
                tSSXHeaderActor* header = GetSSXActorHeader(entity, variation);
                int role = kRoleToFilterEnumMappingTable[header->role];
                if (role >= 0) {
                    if (header->character == 0 || (header->character & roleBits[role]) != 0) {
                        candidates[numCandidates++] = variation;
                    }
                } else if (header->character == 0 || (header->character & allRoleBits) != 0) {
                    candidates[numCandidates++] = variation;
                }
            }
            if (numCandidates > 0) {
                entity->SetEntityVariation(candidates[BXrand() % numCandidates]);
                int role = kRoleToFilterEnumMappingTable[GetSSXActorHeader(entity)->role];
                if (role >= 0) {
                    allRoleBits &= ~roleBits[role];
                    roleBits[role] = 0;
                }
            }
        } else {
            int numVariations = entity->GetNumVariations();
            if (numVariations >= 2) {
                entity->SetEntityVariation(BXrand() % numVariations);
            }
        }
    }
    mpMasterTable[scriptIndex].numTimesPlayed++;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnReleaseRequest__16cSSXScriptEngineiPv);
#ifdef SKIP_ASM
// A script request is done with its setup info.
void cSSXScriptEngine::OnReleaseRequest(int requestHandle, void* pData)
{
    ReleaseScriptSetupInfo(static_cast<tSSXScriptSetupInfo*>(pData));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddObject__16cSSXScriptEngineP13cScriptObject);
#ifdef SKIP_ASM
// Adds the object to the database, and hands camera and transition objects to their view's camera manager.
// The object types have no source names: 1 is a camera, 2 a transition.
int cSSXScriptEngine::AddObject(cScriptObject* pObject)
{
    int result = cScriptDatabaseObject::AddObject(pObject);
    if (pObject->GetObjectType() == 1) {
        cScriptObjCamera* camera = static_cast<cScriptObjCamera*>(pObject);
        mObjectCameraManager[camera->GetViewIndex()].AddCameraObject(camera);
    } else if (pObject->GetObjectType() == 2) {
        cScriptObjTransition* transition = static_cast<cScriptObjTransition*>(pObject);
        mObjectCameraManager[transition->GetViewIndex()].SetTransitionObject(transition);
    }
    return result;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", RemoveObject__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// Takes cameras and transitions off their view's camera manager, then removes the object from the database.
bool cSSXScriptEngine::RemoveObject(int objID)
{
    cScriptObject* pObject = GetObject(objID);
    if (pObject->GetObjectType() == 1) {
        cScriptObjCamera* camera = static_cast<cScriptObjCamera*>(pObject);
        mObjectCameraManager[camera->GetViewIndex()].RemoveCameraObject(camera);
    } else if (pObject->GetObjectType() == 2) {
        cScriptObjTransition* transition = static_cast<cScriptObjTransition*>(pObject);
        mObjectCameraManager[transition->GetViewIndex()].SetTransitionObject(0);
    }
    return cScriptDatabaseObject::RemoveObject(objID);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsObjInUseByPlayer__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// Cameras and transitions know their own player; other objects use the database's rule.
bool cSSXScriptEngine::IsObjInUseByPlayer(int objID, int playerID)
{
    cScriptObject* object = GetObject(objID);
    if (object->mObjType == 1) {
        return static_cast<cScriptObjCamera*>(object)->IsInUseByPlayer(playerID);
    } else if (object->mObjType == 2) {
        return static_cast<cScriptObjTransition*>(object)->IsInUseByPlayer(playerID);
    }
    return cScriptDatabaseObject::IsObjInUseByPlayer(objID, playerID);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetAnimationBankInfo__16cSSXScriptEnginei);
#ifdef SKIP_ASM
tScriptAnimBankInfo* cSSXScriptEngine::GetAnimationBankInfo(int bankID)
{
    return mAnimationBankManager.GetBankInfo(bankID);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSoundBankInfo__16cSSXScriptEnginei);
#ifdef SKIP_ASM
tScriptSoundBankInfo* cSSXScriptEngine::GetSoundBankInfo(int userID)
{
    return mSoundBankManager.GetBankInfo(userID);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSubjectRider__16cSSXScriptEngineiP17cScriptPlayerMain);
#ifdef SKIP_ASM
// The rider who plays a script role (the roles of BuildCharacterBitRoleArray), or 0. The computer and actor
// roles run on into each other's lists.
cRider* cSSXScriptEngine::GetSubjectRider(int role, cScriptPlayerMain* player)
{
    switch (role) {
    case 0: {
        int index = GetScriptSetupInfo(player)->mainCharAIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 1: {
        int index = GetScriptSetupInfo(player)->supportChar0AIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 2: {
        int index = GetScriptSetupInfo(player)->supportChar1AIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 3:
    case 4: {
        int i = role - 3;
        cAI* ai = SSXApp->Game->AI;
        if (i < ai->NumberOfPlayersAllocated) {
            return ai->Players[i];
        }
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9: {
        int i = role - 5;
        cAI* ai = SSXApp->Game->AI;
        if (i < ai->NumberOfComputersAllocated + ai->NumberOfActorsAllocated) {
            if (i < ai->NumberOfComputersAllocated) {
                return ai->Computers[i];
            }
            return ai->Actors[i - ai->NumberOfComputersAllocated];
        }
        break;
    }
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        int i = role - 10;
        cAI* ai = SSXApp->Game->AI;
        if (i < ai->NumberOfActorsAllocated + ai->NumberOfComputersAllocated) {
            if (i < ai->NumberOfActorsAllocated) {
                return ai->Actors[i];
            }
            return ai->Computers[i - ai->NumberOfActorsAllocated];
        }
        break;
    }
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20: {
        int i = role - 15;
        cAI* ai = SSXApp->Game->AI;
        if (i < ai->NumberOfRidersAllocated) {
            return ai->Riders[i];
        }
        break;
    }
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetAnchorOrientation__16cSSXScriptEngineiP17cScriptPlayerMainR8t4VectorRfN24);
#ifdef SKIP_ASM
void cSSXScriptEngine::GetAnchorOrientation(int anchor, cScriptPlayerMain* player, t4Vector& pos, float& roll,
                                            float& pitch, float& yaw)
{
    roll = 0.0f;
    pitch = 0.0f;
    yaw = 0.0f;
    pos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    switch (anchor) {
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: {
        cRider* rider = GetSubjectRider(anchor - 40, player);
        if (rider != 0) {
            FillOrientationFromRiderOrientationInfo(rider, pos, roll, pitch, yaw);
        }
        break;
    }
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16: case 17: case 18: {
        cRider* rider = GetSubjectRider(anchor + 2, player);
        if (rider != 0) {
            FillOrientationFromStartPointInfo(rider, pos, roll, pitch, yaw);
        }
        break;
    }
    case 25:
        FillOrientationFromObjectOrientationInfo(1, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        pos.z -= 1000.0f;
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 26:
        FillOrientationFromObjectOrientationInfo(2, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 27:
        FillOrientationFromObjectOrientationInfo(3, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 28:
        FillOrientationFromObjectOrientationInfo(4, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 29:
    {
        eBESectionID section = static_cast<eBESectionID>(50);
        if (GetSSXScriptHeader(player)->isTransport) {
            section = static_cast<eBESectionID>(43);
        }
        FillOrientationFromObjectOrientationInfo(5, pos, roll, pitch, yaw, section, 0);
        break;
    }
    case 30:
    {
        eBESectionID section = static_cast<eBESectionID>(50);
        if (GetSSXScriptHeader(player)->isTransport) {
            section = static_cast<eBESectionID>(43);
        }
        FillOrientationFromObjectOrientationInfo(6, pos, roll, pitch, yaw, section, 0);
        break;
    }
    case 31:
        FillOrientationFromObjectOrientationInfo(9, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 32:
        FillOrientationFromObjectOrientationInfo(10, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        break;
    case 33:
        FillOrientationFromObjectOrientationInfo(11, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        break;
    case 34: case 35: case 36:
        FillOrientationFromObjectOrientationInfo(anchor - 22, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 37: case 38: case 39:
        FillOrientationFromObjectOrientationInfo(anchor - 22, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        break;
    case 19:
        FillOrientationFromObjectOrientationInfo(7, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 20: case 21: case 22: {
        static t3Vector offsets[3] = {
            t3Vector(-20.0f, 0.0f, 340.0f),
            t3Vector(-20.0f, -275.0f, 280.0f),
            t3Vector(-20.0f, 275.0f, 280.0f),
        };
        const t3Vector& base = offsets[anchor - 20];
        t4Vector offset(base.x, base.y, base.z, 0.0f);
        FillOrientationFromObjectOrientationInfo(0, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), &offset);
        break;
    }
    case 23:
        FillOrientationFromObjectOrientationInfo(0, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(pos, hit, normal)) {
                pos.z = hit.z;
            }
        }
        break;
    case 24:
        FillOrientationFromObjectOrientationInfo(8, pos, roll, pitch, yaw, static_cast<eBESectionID>(50), 0);
        break;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", MakeTransitionObject__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// Builds a script transition: a fade (1, or 7 always in white), a wipe left, right, up or down (2-5) or a
// circle (6), in black (colour 0) or white (colour 1). 0 for no transition.
cTransitionObj* cSSXScriptEngine::MakeTransitionObject(int transition, int colour)
{
    tARGB argb;
    switch (colour) {
    case 0:
        argb.set(1.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 1:
        argb.set(1.0f, 1.0f, 1.0f, 1.0f);
        break;
    }
    switch (transition) {
    case 0:
        break;
    case 1:
        return new cFade_TObj(argb);
    case 2:
        return new cWipe_TObj(argb, kHTransitionLeft, kVTransitionNone);
    case 3:
        return new cWipe_TObj(argb, kHTransitionRight, kVTransitionNone);
    case 4:
        return new cWipe_TObj(argb, kHTransitionNone, kVTransitionUp);
    case 5:
        return new cWipe_TObj(argb, kHTransitionNone, kVTransitionDown);
    case 6:
        return new cCircle_TObj(argb);
    case 7:
        return new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    case 8:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptSetupInfo__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
// The setup info is the user data of the request.
tSSXScriptSetupInfo* cSSXScriptEngine::GetScriptSetupInfo(cScriptPlayerMain* pPlayer)
{
    return static_cast<tSSXScriptSetupInfo*>(GetRequestUserData(pPlayer));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetTransportWorldSectionID__16cSSXScriptEngine);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetTransportWorldSectionID()
{
    return SSXApp->getGame()->getSectionMan()->getWorldSectionIDFromBESectionID(kSECTION_TRANSPORT);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnInSeqPlay__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
// Tells the NIS list that is playing, if any, that one of its scripts started. keNISList_Num means no list is
// playing (ClearNISPlayListState sets it).
void cSSXScriptEngine::OnInSeqPlay(cScriptPlayerMain* pPlayer)
{
    cBXScriptEngine::OnInSeqPlay(pPlayer);
    if (mPlayingNISList != keNISList_Num) {
        mpNISLists[mPlayingNISList].OnScriptPlay(GetRequestHandleFromPlayer(pPlayer), pPlayer);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnInSeqUpdate__16cSSXScriptEngineP17cScriptPlayerMainff);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta)
{
    if (mPlayingNISList != keNISList_Num) {
        mpNISLists[mPlayingNISList].OnScriptUpdate(GetRequestHandleFromPlayer(pPlayer), pPlayer, currFrame, frameDelta);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnInSeqPlayStopping__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnInSeqPlayStopping(cScriptPlayerMain* pPlayer)
{
    if (mPlayingNISList != keNISList_Num) {
        mpNISLists[mPlayingNISList].OnScriptStopping(GetRequestHandleFromPlayer(pPlayer), pPlayer);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnInSeqStop__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnInSeqStop(cScriptPlayerMain* pPlayer)
{
    if (mPlayingNISList != keNISList_Num) {
        mpNISLists[mPlayingNISList].OnScriptStop(GetRequestHandleFromPlayer(pPlayer), pPlayer);
    }
    cBXScriptEngine::OnInSeqStop(pPlayer);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayTransportSequence__16cSSXScriptEnginebT1);
#ifdef SKIP_ASM
// Queues and plays the gondola or helicopter transport scenes on the transition list: the leave scene if asked,
// the start of the ride, then its loop (a separate one for split screen).
void cSSXScriptEngine::PlayTransportSequence(bool isGondolaSequence, bool doLeave)
{
    if (isGondolaSequence) {
        if (doLeave) {
            AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportgondolaleave, 1, true,
                                         -1, -1, -1);
        }
        AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportgondolaintransitstart, 0,
                                     false, -1, -1, -1);
        if (SSXApp->getGame()->getAI()->getNumPlayers() == 1) {
            AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportgondolaintransitloop,
                                         8, false, -1, -1, -1);
        } else {
            AddToNISListByScriptCategory(keNISList_AuxTransition,
                                         keSSXScriptCategory_wctransportgondolaintransitloopmp, 8, false, -1, -1, -1);
        }
    } else {
        if (doLeave) {
            AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransporthelileave, 1, true, -1,
                                         -1, -1);
        }
        AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportheliintransitstart, 0,
                                     true, -1, -1, -1);
        cGraphicsMan::TheGraphicsMan->SkipNextPageFlip();
        if (SSXApp->getGame()->getAI()->getNumPlayers() == 1) {
            AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportheliintransitloop, 8,
                                         true, -1, -1, -1);
        } else {
            AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportheliintransitloopmp, 8,
                                         false, -1, -1, -1);
        }
    }
    ReadyNISList(keNISList_AuxTransition);
    PlayNISList(keNISList_AuxTransition, false, true);
    cAudioInterface::bxAudio()->func_0028E8C0(0x14, 1);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", EndTransportSequence__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Skips the rest of a heli or gondola sequence: from the leave script that is three scripts, from the
// in-transit start two, from the loop one.
bool cSSXScriptEngine::EndTransportSequence()
{
    int skip = 0;
    switch (GetNISListScriptCategory(keNISList_AuxTransition, 0)) {
    case keSSXScriptCategory_wctransporthelileave:
    case keSSXScriptCategory_wctransportgondolaleave:
        skip = 3;
        break;
    case keSSXScriptCategory_wctransportheliintransitstart:
    case keSSXScriptCategory_wctransportgondolaintransitstart:
        skip = 2;
        break;
    case keSSXScriptCategory_wctransportheliintransitloop:
    case keSSXScriptCategory_wctransportgondolaintransitloop:
        skip = 1;
        break;
    }
    SkipNISListScripts(keNISList_AuxTransition, skip, true);
    return skip != 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsInTransportSequence__16cSSXScriptEngine);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsInTransportSequence()
{
    if (mPlayingNISList != keNISList_AuxTransition) {
        return false;
    }
    int category = GetNISListScriptCategory(keNISList_AuxTransition, 0);
    return category == keSSXScriptCategory_wctransportgondolaleave || category == keSSXScriptCategory_wctransporthelileave ||
           category == keSSXScriptCategory_wctransportgondolaintransitstart ||
           category == keSSXScriptCategory_wctransportheliintransitstart ||
           category == keSSXScriptCategory_wctransportgondolaintransitloop ||
           category == keSSXScriptCategory_wctransportheliintransitloop;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AppendStartSequence__16cSSXScriptEngine18eNISStartSituation);
#ifdef SKIP_ASM
void cSSXScriptEngine::AppendStartSequence(eNISStartSituation situation)
{
    switch (situation) {
    case 0: {
        cBE::getBE()->getInterface(kInt_Newrace);
        // Pairs of script category and view, ending with a negative category.
        const tUnknownNISSequenceStep* sequence = D_00445488[cBENewRaceInterface::newRace.cGamePath];
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        if (network->getIsNetworkGame()) {
            sequence = D_00481E80;
        }
        if (sequence) {
            for (int i = 0; sequence[i].category >= 0; i++) {
                ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0), sequence[i].category,
                                                           sequence[i].viewIndex, false, -1, -1, -1);
            }
        }
        break;
    }
    case 1:
    case 2:
        ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0),
                                                   keSSXScriptCategory_wcracestartframe, 0, false, -1, -1, -1);
        break;
    case 3:
        ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0), keSSXScriptCategory_wcracestartgate,
                                                   3, false, -1, -1, -1);
        ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0),
                                                   keSSXScriptCategory_wcracestartframe, 0, false, -1, -1, -1);
        break;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AppendEndEventSequence__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Queues the end-of-event scripts in NIS list 0 after the last heat of a one-view event: the podium when a
// human placed in the top three of a career event, then the rival challenge scenes the first time a race,
// slopestyle, big air or time trial event is finished.
void cSSXScriptEngine::AppendEndEventSequence()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode gameMode = race->getGameMode();
    if (gameMode == kGAMEMODE_FREERIDE) {
        return;
    }
    if (!SSXApp->getGameManager()->bIsLastHeat) {
        return;
    }
    if (SSXApp->getGame()->getNumGameView() != 1) {
        return;
    }
    bool podium = false;
    cAI* ai = SSXApp->getGame()->getAI();
    if (race->getGamePath() == 0) {
        for (int i = 0; i < ai->NumberOfPlayersAllocated; i++) {
            if (cGameModeMan::iRanking[ai->Players[i]->getAIIndex()] < 3) {
                podium = true;
                break;
            }
        }
    }
    if (podium) {
        int riders[3];
        int bestPlace = 3;
        for (int place = 0; place < 3; place++) {
            int aiIndex = cGameModeMan::iCharRank[place];
            riders[place] = aiIndex;
            if (aiIndex >= ai->NumberOfRidersAllocated) {
                riders[place] = -1;
            } else if (ai->Riders[riders[place]]->isHuman()) {
                bestPlace = place;
            }
        }
        eSSXScriptCategory categories[4] = {
            keSSXScriptCategory_wcraceendpodiumchampion,
            keSSXScriptCategory_wcraceendpodiumplace2,
            keSSXScriptCategory_wcraceendpodiumplace3,
            keSSXScriptCategory_wcraceendpodiumplacenone,
        };
        eSSXScriptCategory category = categories[bestPlace];
        if (bestPlace == 0) {
            category = keSSXScriptCategory_wcraceendpodiumchampion;
            int cheatCharacter = cBELibrary::getCheatCharacterID(ai->Riders[riders[0]]->getAIIndex());
            if ((cheatCharacter >= 10 && cheatCharacter <= 20) || cheatCharacter == 28) {
                category = keSSXScriptCategory_wcraceendpodiumchampioncheat;
            }
        }
        ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0), category, 1, false, riders[0], riders[1],
                                                   riders[2]);
    }
    if (race->getGamePath() != 0) {
        return;
    }
    if (static_cast<unsigned int>(gameMode) >= kGAMEMODE_FREERIDE) { // retail tests the range unsigned
        return;
    }
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    tBELocationDB location = *race->getLocation();
    bool isRace = gameMode == kGAMEMODE_RACE;
    int rider = player->getHumanRider(false);
    bool played = player->isRivalChallengePlayed(rider, location.segmentID, isRace);
    int cheatCharacter = cBELibrary::getCheatCharacterID(rider);
    if (cheatCharacter >= 10 && cheatCharacter <= 20) {
        return;
    }
    if (player->isRivalEventLocked(rider, static_cast<eBECharacters>(player->getRiderCharID(rider)),
                                   location.segmentID, isRace)) {
        return;
    }
    if (played) {
        return;
    }
    int rivalAIIndex = -1;
    if (ai->NumberOfComputersAllocated > 0) {
        rivalAIIndex = ai->Computers[0]->getAIIndex();
    } else if (ai->NumberOfActorsAllocated > 0) {
        rivalAIIndex = ai->Actors[0]->getAIIndex();
    }
    ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0),
                                               keSSXScriptCategory_wcriderchallengeoneventendintro, 1, false,
                                               rivalAIIndex, -1, -1);
    ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0),
                                               keSSXScriptCategory_wcriderchallengeoneventendmain, 3, false,
                                               rivalAIIndex, -1, -1);
    player->setRivalChallengePlayed(rider, location.segmentID, isRace, true);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptFromCategory__16cSSXScriptEngine18eSSXScriptCategoryiii);
#ifdef SKIP_ASM
// Picks at random among the category's scripts that fit the characters, keeping only those played least often.
const tSSXHiveScriptFilter* cSSXScriptEngine::GetScriptFromCategory(eSSXScriptCategory category, int arg0, int arg1,
                                                                   int arg2)
{
    if (mpFilterTableHeader == 0 || mpCategoryFilterTable[category].numScripts == 0) {
        return 0;
    }
    int roleBits[21];
    BuildCharacterBitRoleArray(roleBits, arg0, arg1, arg2);
    int fewestPlays = 0xFFFF;
    int numFound = 0;
    const tSSXHiveScriptFilter** found = new ("ScriptChoice", 0x100, 0) const tSSXHiveScriptFilter*[100];
    int numScripts = mpCategoryFilterTable[category].numScripts;
    const tSSXHiveScriptFilter* filters =
        reinterpret_cast<const tSSXHiveScriptFilter*>(mpCategoryFilterTable[category].scriptFilterPtr);
    for (int i = 0; i < numScripts; i++) {
        const tSSXHiveScriptFilter* filter = &filters[i];
        int plays = mpMasterTable[filter->scriptIndex].numTimesPlayed;
        if (plays > fewestPlays) {
            continue;
        }
        bool excluded = false;
        for (int role = 0; role < 21; role++) {
            if (filter->charFilters[role] != 0 && (roleBits[role] & filter->charFilters[role]) == 0) {
                excluded = true;
                break;
            }
        }
        if (excluded) {
            continue;
        }
        if (plays < fewestPlays) {
            fewestPlays = plays;
            numFound = 0;
        }
        found[numFound++] = filter;
    }
    const tSSXHiveScriptFilter* choice = numFound != 0 ? found[BXrand() % numFound] : 0;
    if (found != 0) {
        delete[] found;
    }
    return choice;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SyncLoadScriptBank__16cSSXScriptEngineiPCciiPci);
#ifdef SKIP_ASM
// Loads a script bank at once into a free bank slot, into pMem when given.
void cSSXScriptEngine::SyncLoadScriptBank(int bankNum, const char* pFilename, int memFlags, int dataIdentifier,
                                          char* pMem, int memSize)
{
    tSSXScriptBankInfo* bank = &mScriptDataBanks[bankNum];
    if (bank->dataBankHandle != 0) {
        return;
    }
    bank->dataIdentifier = dataIdentifier;
    char* data;
    int size = 0;
    if (pMem != 0) {
        data = 0;
        if (FILE_loadatz(pFilename, pMem, 0)) {
            data = pMem;
        }
    } else {
        data = static_cast<char*>(FILE_loadz(pFilename, memFlags));
        if (data != 0) {
            size = BXFILE_size(pFilename);
        }
    }
    if (data == 0) {
        bank->Clear();
    } else {
        mAttachingBank = bankNum;
        bank->dataBankHandle = AttachData(pFilename, data, size);
        mAttachingBank = 10;
        bank->dynamicMem = true;
        if (pMem != 0) {
            bank->dynamicMem = false;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AsyncLoadScriptBank__16cSSXScriptEngineiPCciiPci);
#ifdef SKIP_ASM
// Starts loading a script bank: into pMem when given, otherwise into memory the file library allocates.
void cSSXScriptEngine::AsyncLoadScriptBank(int bankNum, const char* pFilename, int memFlags, int dataIdentifier, char* pMem, int memSize)
{
    tSSXScriptBankInfo& bank = mScriptDataBanks[bankNum];
    bank.dataIdentifier = dataIdentifier;
    if (pMem) {
        bank.asyncHandle = ASYNCFILE_loadat(pFilename, pMem, memSize);
        bank.dynamicMem = false;
    } else {
        bank.asyncHandle = ASYNCFILE_load(pFilename, memFlags);
        bank.dynamicMem = true;
    }
    if (bank.asyncHandle) {
        mNumAsyncs++;
    }
    if (!bank.asyncHandle) {
        bank.Clear();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PurgeScriptBank__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::PurgeScriptBank(int bank)
{
    tSSXScriptBankInfo& info = mScriptDataBanks[bank];
    if (info.dataBankHandle) {
        void* data = DetachData(info.dataBankHandle);
        if (info.dynamicMem && data) {
            delete[] static_cast<char*>(data);
        }
    } else if (info.asyncHandle) {
        ASYNCFILE_cancel(info.asyncHandle);
        ASYNCFILE_release(info.asyncHandle, 0, 0);
        mNumAsyncs--;
    }
    info.Clear();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", CancelAsyncLoadScriptBank__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// Stops a bank's pending load and frees its slot.
void cSSXScriptEngine::CancelAsyncLoadScriptBank(int bank, int dataIdentifier)
{
    tSSXScriptBankInfo* info = &mScriptDataBanks[bank];
    if (info->asyncHandle != 0) {
        ASYNCFILE_cancel(info->asyncHandle);
        ASYNCFILE_release(info->asyncHandle, 0, 0);
        mNumAsyncs--;
        info->Clear();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNextAvailableAsyncBankID__16cSSXScriptEngine);
#ifdef SKIP_ASM
// Banks 0 and 1 are reserved; returns -1 when all the others are in use.
int cSSXScriptEngine::GetNextAvailableAsyncBankID()
{
    for (int i = 2; i < 10; i++) {
        if (mScriptDataBanks[i].IsAvailable()) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetBankNumberByDataIdentifier__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// The first bank from startBankNum on that is in use and holds dataIdentifier, or -1.
int cSSXScriptEngine::GetBankNumberByDataIdentifier(int dataIdentifier, int startBankNum)
{
    for (int i = startBankNum; i < 10; i++) {
        // IsAvailable() written out: calling it through a bank pointer makes that pointer the loop's base,
        // where retail walks a pointer to dataIdentifier.
        bool available = mScriptDataBanks[i].asyncHandle == 0 && mScriptDataBanks[i].dataBankHandle == 0;
        if (!available && mScriptDataBanks[i].dataIdentifier == dataIdentifier) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ProcessAsyncLoadScriptBankComplete__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// A bank's file has loaded: attaches it, or frees the slot if nothing was read.
void cSSXScriptEngine::ProcessAsyncLoadScriptBankComplete(int asyncHandle)
{
    for (int i = 0; i < 10; i++) {
        tSSXScriptBankInfo* bank = &mScriptDataBanks[i];
        if (bank->asyncHandle == asyncHandle) {
            void* data;
            int size;
            ASYNCFILE_release(asyncHandle, &data, &size);
            mNumAsyncs--;
            if (size == 0) {
                bank->Clear();
            } else {
                char name[0x80];
                sprintf(name, "async%08d", bank->dataIdentifier);
                bank->asyncHandle = 0;
                mAttachingBank = i;
                bank->dataBankHandle = AttachData(name, data, size);
                mAttachingBank = 10;
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ProcessAsyncLoadTrackTableComplete__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// Takes over the loaded filter table and turns each category's offset into a pointer.
void cSSXScriptEngine::ProcessAsyncLoadTrackTableComplete(int asyncHandle)
{
    mFilterTableAsyncHandle = 0;
    void* data;
    int size;
    ASYNCFILE_release(asyncHandle, &data, &size);
    mNumAsyncs--;
    if (size != 0) {
        mpFilterTableHeader = static_cast<tSSXHiveScriptFilterTableHeader*>(data);
        mpCategoryFilterTable = &mpFilterTableHeader->scriptFilterCategoryStart;
        for (int i = 0; i < mpFilterTableHeader->numScriptCategories; i++) {
            if (mpCategoryFilterTable[i].numScripts != 0) {
                mpCategoryFilterTable[i].scriptFilterPtr =
                    reinterpret_cast<int>(data) + mpCategoryFilterTable[i].scriptFilterPtr;
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromStartPointInfo__16cSSXScriptEngineP6cRiderR8t4VectorRfN23);
#ifdef SKIP_ASM
// 97.10%: only the order of the Dir loads before the square root differs (see docs/problematic_functions.md).
void cSSXScriptEngine::FillOrientationFromStartPointInfo(cRider* rider, t4Vector& pos, float& roll, float& pitch,
                                                         float& yaw)
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Default, rider->getAIIndex());
    pos = t4Vector(start->Pos.x, start->Pos.y, start->Pos.z, 1.0f);
    yaw = EA::Math::fATan2(start->Dir.y, start->Dir.x);
    float height = start->Dir.z;
    t2Vector flat(start->Dir);
    pitch = EA::Math::fATan2(height, ~flat);
    roll = 0.0f;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromRiderOrientationInfo__16cSSXScriptEngineP6cRiderR8t4VectorRfN23);
#ifdef SKIP_ASM
void cSSXScriptEngine::FillOrientationFromRiderOrientationInfo(cRider* rider, t4Vector& pos, float& roll, float& pitch,
                                                               float& yaw)
{
    pos = rider->getPosition();
    t4Vector dir = rider->getFront();
    yaw = EA::Math::fATan2(dir.y, dir.x);
    t2Vector flat(dir.x, dir.y);
    pitch = EA::Math::fATan2(dir.z, EA::Math::fSqrt(flat.x * flat.x + flat.y * flat.y));
    roll = 0.0f;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromObjectOrientationInfo__16cSSXScriptEngineiR8t4VectorRfN2312eBESectionIDP8t4Vector);
#ifdef SKIP_ASM
void cSSXScriptEngine::FillOrientationFromObjectOrientationInfo(int anchorIndex, t4Vector& pos, float& roll,
                                                                float& pitch, float& yaw, eBESectionID section,
                                                                t4Vector* offset)
{
    if (section == 50) {
        eBELocationID location =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
        section = D_00482660[location];
    }
    tResourceID* anchorTable = mpAnchorTableDB[section];
    if (anchorTable == 0) {
        return;
    }
    tResourceID id = anchorTable[anchorIndex];
    if (id == tResourceID::Invalid()) {
        return;
    }
    tInstanceRecord* instance = cWorld::m_pTheWorld->getInstanceResource(id);
    pos = t4Vector(instance->m_fmTransform.Unknown00[3][0], instance->m_fmTransform.Unknown00[3][1], instance->m_fmTransform.Unknown00[3][2],
                   1.0f);
    yaw = EA::Math::fATan2(instance->m_fmTransform.Unknown00[0][1], instance->m_fmTransform.Unknown00[0][0]);
    pitch = EA::Math::fASin(instance->m_fmTransform.Unknown00[0][2]);
    roll = 0.0f;
    if (offset != 0) {
        t4Matrix transform = instance->m_fmTransform;
        t4Vector localOffset = *offset;
        localOffset.w = 0.0f;
        localOffset = transform * localOffset;
        pos += localOffset;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AllocScriptSetupInfo__16cSSXScriptEngine);
#ifdef SKIP_ASM
tSSXScriptSetupInfo* cSSXScriptEngine::AllocScriptSetupInfo()
{
    tSSXScriptSetupInfoLinked* info = mpSetupInfoUnused;
    mpSetupInfoUnused = info->pNext;
    info->pNext = 0;
    return info;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ReleaseScriptSetupInfo__16cSSXScriptEngineP19tSSXScriptSetupInfo);
#ifdef SKIP_ASM
void cSSXScriptEngine::ReleaseScriptSetupInfo(tSSXScriptSetupInfo* info)
{
    tSSXScriptSetupInfoLinked* linked = (tSSXScriptSetupInfoLinked*)info;
    linked->pNext = mpSetupInfoUnused;
    linked->mainCharAIIndex = -1;
    linked->supportChar0AIIndex = -1;
    linked->supportChar1AIIndex = -1;
    linked->viewIndex = -1;
    mpSetupInfoUnused = linked;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", BuildCharacterBitRoleArray__16cSSXScriptEnginePiiii);
#ifdef SKIP_ASM
// For each of the 21 script roles, the bit of the character that would play it (0 when nobody does): the
// three given riders, then the players, computer riders, actors and all riders in order.
void cSSXScriptEngine::BuildCharacterBitRoleArray(int* roleBits, int arg0, int arg1, int arg2)
{
    cAI* ai = SSXApp->Game->AI;
    int numPlayers = ai->NumberOfPlayersAllocated;
    int numComputers = ai->NumberOfComputersAllocated;
    for (int role = 0; role < 21; role++) {
        roleBits[role] = 0;
        switch (role) {
        case 0:
            if (arg0 < 0) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Riders[arg0]->getIdentity()];
            break;
        case 1:
            if (arg1 < 0) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Riders[arg1]->getIdentity()];
            break;
        case 2:
            if (arg2 < 0) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Riders[arg2]->getIdentity()];
            break;
        case 3:
        case 4:
            if (role - 3 >= numPlayers) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Players[role - 3]->getIdentity()];
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (role - 5 >= numComputers) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Computers[role - 5]->getIdentity()];
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (role - 10 >= ai->NumberOfActorsAllocated) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Actors[role - 10]->getIdentity()];
            break;
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
            if (role - 15 >= ai->NumberOfRidersAllocated) {
                break;
            }
            roleBits[role] = kCharacterMappingTable[ai->Riders[role - 15]->getIdentity()];
            break;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsBankLoading__16cSSXScriptEnginei);
#ifdef SKIP_ASM
int cSSXScriptEngine::IsBankLoading(int bankNum)
{
    UpdateLoad();
    return mScriptDataBanks[bankNum].asyncHandle != 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ClearNISPlayListState__16cSSXScriptEngine);
#ifdef SKIP_ASM
void cSSXScriptEngine::ClearNISPlayListState()
{
    if (mPlayingNISList != keNISList_Num) {
        mPlayingNISList = keNISList_Num;
        mNumFramesNoSkip = 0;
        cAudioInterface::bxAudio()->func_0028E888();
        cRenderStateMan::setInNIS(false);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", __12cScriptObjGS);
#ifdef SKIP_ASM
// Emitted here, where cSSXScriptEngine's mObjectGameState member is constructed.
cScriptObjGS::cScriptObjGS() : cScriptObject(4)
{
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnEndObjectUse__12cScriptObjGSi);
#ifdef SKIP_ASM
void cScriptObjGS::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsMatchingEntity__12cScriptObjGSP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// Only script entities of type 6 drive the game state.
bool cScriptObjGS::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    return type == 6;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnInSeqKeyEvent__12cScriptObjGSP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
void cScriptObjGS::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int channel, float time, int flags)
{
    tSSXFrameGameStateManager frame;
    GetSSXGameStateManagerFrame(pEntity, &frame);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXScriptHeader__FP17cScriptPlayerMain);
#ifdef SKIP_ASM
tSSXScriptHeader* GetSSXScriptHeader(cScriptPlayerMain* player)
{
    return (tSSXScriptHeader*)player->mpDataHeader;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXScriptHeader__FPCc);
#ifdef SKIP_ASM
const tSSXScriptHeader* GetSSXScriptHeader(const char* pData)
{
    return reinterpret_cast<const tSSXScriptHeader*>(cScriptPlayerMain::GetHeader(pData));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraManualHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraManual* GetSSXCameraManualHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraManual*>(const_cast<char*>(entity->mpHeader));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C0A0__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// The header of one variation, for one of the typed header getters (unnamed).
const char* func_0027C0A0(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C0C0__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C0C0(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraManualFrame__FP19cScriptPlayerEntityP21tSSXFrameCameraManual);
#ifdef SKIP_ASM
void GetSSXCameraManualFrame(cScriptPlayerEntity* entity, tSSXFrameCameraManual* frame)
{
    frame->posX = *static_cast<float*>(entity->GetChannel(0)->GetValue());
    frame->posY = *static_cast<float*>(entity->GetChannel(1)->GetValue());
    frame->posZ = *static_cast<float*>(entity->GetChannel(2)->GetValue());
    frame->targetX = *static_cast<float*>(entity->GetChannel(3)->GetValue());
    frame->targetY = *static_cast<float*>(entity->GetChannel(4)->GetValue());
    frame->targetZ = *static_cast<float*>(entity->GetChannel(5)->GetValue());
    frame->roll = *static_cast<float*>(entity->GetChannel(6)->GetValue());
    frame->fov = *static_cast<float*>(entity->GetChannel(7)->GetValue());
    frame->jitterFocus = *static_cast<float*>(entity->GetChannel(8)->GetValue());
    frame->jitterRoll = *static_cast<float*>(entity->GetChannel(9)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraTargetHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraTarget* GetSSXCameraTargetHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraTarget*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C2B0__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* func_0027C2B0(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C2D0__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C2D0(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraTargetFrame__FP19cScriptPlayerEntityP21tSSXFrameCameraTarget);
#ifdef SKIP_ASM
void GetSSXCameraTargetFrame(cScriptPlayerEntity* entity, tSSXFrameCameraTarget* frame)
{
    frame->targetX = *static_cast<float*>(entity->GetChannel(0)->GetValue());
    frame->targetY = *static_cast<float*>(entity->GetChannel(1)->GetValue());
    frame->targetZ = *static_cast<float*>(entity->GetChannel(2)->GetValue());
    frame->targetDistance = *static_cast<float*>(entity->GetChannel(3)->GetValue());
    frame->pitch = *static_cast<float*>(entity->GetChannel(4)->GetValue());
    frame->heading = *static_cast<float*>(entity->GetChannel(5)->GetValue());
    frame->roll = *static_cast<float*>(entity->GetChannel(6)->GetValue());
    frame->fov = *static_cast<float*>(entity->GetChannel(7)->GetValue());
    frame->jitterFocus = *static_cast<float*>(entity->GetChannel(8)->GetValue());
    frame->jitterRoll = *static_cast<float*>(entity->GetChannel(9)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraSubjectHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraSubject* GetSSXCameraSubjectHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraSubject*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C4C0__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* func_0027C4C0(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C4E0__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C4E0(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraSubjectFrame__FP19cScriptPlayerEntityP22tSSXFrameCameraSubject);
#ifdef SKIP_ASM
void GetSSXCameraSubjectFrame(cScriptPlayerEntity* entity, tSSXFrameCameraSubject* frame)
{
    frame->posX = *static_cast<float*>(entity->GetChannel(0)->GetValue());
    frame->posY = *static_cast<float*>(entity->GetChannel(1)->GetValue());
    frame->posZ = *static_cast<float*>(entity->GetChannel(2)->GetValue());
    frame->targetLeadDistance = *static_cast<float*>(entity->GetChannel(3)->GetValue());
    frame->targetLeadHeight = *static_cast<float*>(entity->GetChannel(4)->GetValue());
    frame->roll = *static_cast<float*>(entity->GetChannel(5)->GetValue());
    frame->fov = *static_cast<float*>(entity->GetChannel(6)->GetValue());
    frame->jitterFocus = *static_cast<float*>(entity->GetChannel(7)->GetValue());
    frame->jitterRoll = *static_cast<float*>(entity->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraAlgorithmicHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
// The camera script header is the start of the entity data.
tSSXHeaderCameraAlgorithmic* GetSSXCameraAlgorithmicHeader(cScriptPlayerEntity* pEntity)
{
    return reinterpret_cast<tSSXHeaderCameraAlgorithmic*>(const_cast<char*>(pEntity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C6A8__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* func_0027C6A8(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C6C8__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C6C8(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraAlgorithmicFrame__FP19cScriptPlayerEntityP26tSSXFrameCameraAlgorithmic);
#ifdef SKIP_ASM
void GetSSXCameraAlgorithmicFrame(cScriptPlayerEntity* entity, tSSXFrameCameraAlgorithmic* frame)
{
    frame->targetLeadDistance = *static_cast<float*>(entity->GetChannel(0)->GetValue());
    frame->targetLeadHeight = *static_cast<float*>(entity->GetChannel(1)->GetValue());
    frame->optimalTargetDistance = *static_cast<float*>(entity->GetChannel(2)->GetValue());
    frame->optimalPitch = *static_cast<float*>(entity->GetChannel(3)->GetValue());
    frame->optimalHeading = *static_cast<float*>(entity->GetChannel(4)->GetValue());
    frame->roll = *static_cast<float*>(entity->GetChannel(5)->GetValue());
    frame->fov = *static_cast<float*>(entity->GetChannel(6)->GetValue());
    frame->jitterFocus = *static_cast<float*>(entity->GetChannel(7)->GetValue());
    frame->jitterRoll = *static_cast<float*>(entity->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraManagerHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraManager* GetSSXCameraManagerHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraManager*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C890__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* func_0027C890(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C8B0__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C8B0(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXCameraManagerFrame__FP19cScriptPlayerEntityP22tSSXFrameCameraManager);
#ifdef SKIP_ASM
// Reads this frame's active cameras from the entity's first channel.
void GetSSXCameraManagerFrame(cScriptPlayerEntity* pEntity, tSSXFrameCameraManager* frame)
{
    frame->numActiveCamera = *static_cast<int*>(pEntity->GetChannel(0)->GetValue());
    frame->pActiveCameraList = static_cast<tActiveCamera*>(pEntity->GetChannel(0)->GetCustom());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXActorHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
const tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* pEntity)
{
    return reinterpret_cast<const tSSXHeaderActor*>(pEntity->GetHeader());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXActorHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* entity, int variation)
{
    return reinterpret_cast<tSSXHeaderActor*>(const_cast<char*>(entity->GetHeader(variation)));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", func_0027C980__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (unnamed).
const char* func_0027C980(const char* data, int entity, int variation)
{
    return func_00274318(func_00274D90(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXActorFrame__FP19cScriptPlayerEntityP14tSSXFrameActor);
#ifdef SKIP_ASM
// Reads this frame's actor data: the animation, sound and speech lists from channels 0-2, the position and
// rotation from channels 3-8.
void GetSSXActorFrame(cScriptPlayerEntity* pEntity, tSSXFrameActor* frame)
{
    frame->numMainAnim = *static_cast<int*>(pEntity->GetChannel(0)->GetValue());
    frame->pMainAnimList = static_cast<tMainAnim*>(pEntity->GetChannel(0)->GetCustom());
    frame->numSound = *static_cast<int*>(pEntity->GetChannel(1)->GetValue());
    frame->pSoundList = static_cast<tSound*>(pEntity->GetChannel(1)->GetCustom());
    frame->numSpeechEvent = *static_cast<int*>(pEntity->GetChannel(2)->GetValue());
    frame->pSpeechEventArray = static_cast<tSpeechEvent*>(pEntity->GetChannel(2)->GetCustom());
    frame->posX = *static_cast<float*>(pEntity->GetChannel(3)->GetValue());
    frame->posY = *static_cast<float*>(pEntity->GetChannel(4)->GetValue());
    frame->posZ = *static_cast<float*>(pEntity->GetChannel(5)->GetValue());
    frame->rotX = *static_cast<float*>(pEntity->GetChannel(6)->GetValue());
    frame->rotY = *static_cast<float*>(pEntity->GetChannel(7)->GetValue());
    frame->rotZ = *static_cast<float*>(pEntity->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXGameStateManagerFrame__FP19cScriptPlayerEntityP25tSSXFrameGameStateManager);
#ifdef SKIP_ASM
// Reads this frame's game states from the entity's first channel.
void GetSSXGameStateManagerFrame(cScriptPlayerEntity* pEntity, tSSXFrameGameStateManager* frame)
{
    frame->numGameState = *static_cast<int*>(pEntity->GetChannel(0)->GetValue());
    frame->pGameStateList = static_cast<tGameState*>(pEntity->GetChannel(0)->GetCustom());
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSSXGameEventFrame__FP19cScriptPlayerEntityP18tSSXFrameGameEvent);
#ifdef SKIP_ASM
// Reads this frame's game events: world script, music and speech events, sounds and enviro states from channels
// 0-4.
void GetSSXGameEventFrame(cScriptPlayerEntity* pEntity, tSSXFrameGameEvent* frame)
{
    frame->numWorldScriptEvent = *static_cast<int*>(pEntity->GetChannel(0)->GetValue());
    frame->pWorldScriptEventArray = static_cast<tWorldScriptEvent*>(pEntity->GetChannel(0)->GetCustom());
    frame->numMusicEvent = *static_cast<int*>(pEntity->GetChannel(1)->GetValue());
    frame->pMusicEventArray = static_cast<tMusicEvent*>(pEntity->GetChannel(1)->GetCustom());
    frame->numSpeechEvent = *static_cast<int*>(pEntity->GetChannel(2)->GetValue());
    frame->pSpeechEventArray = static_cast<tSpeechEvent*>(pEntity->GetChannel(2)->GetCustom());
    frame->numSound = *static_cast<int*>(pEntity->GetChannel(3)->GetValue());
    frame->pSoundList = static_cast<tSound*>(pEntity->GetChannel(3)->GetCustom());
    frame->numEnviroState = *static_cast<int*>(pEntity->GetChannel(4)->GetValue());
    frame->pEnviroStateList = static_cast<tEnviroState*>(pEntity->GetChannel(4)->GetCustom());
}
#endif
