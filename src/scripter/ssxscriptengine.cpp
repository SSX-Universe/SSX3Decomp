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

// The video scripts' records, one per video category (PSP name kVideoDB), and the same for widescreen.
extern const tVideoDB kVideoDB[3];
extern const tVideoDB kVideoDBWidescreen[3]; // descriptive name

// One step of a start sequence (no source name).
struct tNISSequenceStep {
    /* 0x0 */ eSSXScriptCategory category;
    /* 0x4 */ int viewIndex;
};
extern const tNISSequenceStep kTrackStartSequenceWC[];
extern const tNISSequenceStep kTrackStartSequenceSE[];
extern const tNISSequenceStep kTrackStartSequenceMPNet[]; // the network game's start sequence

// One start sequence per game path.
const tNISSequenceStep* kpFlyInScriptSequenceTable[4] = {kTrackStartSequenceWC, kTrackStartSequenceSE, kTrackStartSequenceSE, 0};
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

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3490[] = " ";
#endif
#ifdef SKIP_ASM
const char* kpScriptMasterTableFilename = "data/scripts/scdat.big|data/scripts/scmaster.dat";
const char* kpScriptMasterTableDebugFilename = "data/scripts/scdat.big|data/scripts/scmasterdbg.dat";
const char* kScriptMainDataBankFilename = "data/scripts/scdat.big|data/scripts/scdat_main.big";
#else
// The asm build has the strings in the .rodata block D_00481AB8 (an INCLUDE_RODATA line in scripter/datamanager,
// where retail has them); literals here would put them in .rodata a second time, at the wrong place.
extern char D_00481AB8[];
const char* kpScriptMasterTableFilename = D_00481AB8 + 0x50;
const char* kpScriptMasterTableDebugFilename = D_00481AB8 + 0x88;
const char* kScriptMainDataBankFilename = D_00481AB8 + 0xC0;
#endif
#ifndef SKIP_ASM
char D_004A34A0[] = "hud";
char D_004A34A8[] = "TRANSP";
#endif
cSSXScriptEngine* cSSXScriptEngine::mpScriptEngine = 0;
#ifndef SKIP_ASM
char D_004A34B8[] = ".dat";
char D_004A34C0[] = ".big";
char D_004A34C8[] = "scr";
char D_004A34D0[] = "anm";
#endif

INCLUDE_ASM("scripter/ssxscriptengine", __8tNISList);
#ifdef SKIP_ASM
tNISList::tNISList()
{
    mList.Reset();
    mState = keNISListState_Idle;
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
    mPlayOnReady = kePlayOnReady_No;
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
    if (mState != keNISListState_Idle && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == keNISListState_Playing) {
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
int tNISList::AddByScriptCategory(eSSXScriptCategory scriptCategory, int scriptControlBits, bool selectScriptNow, int aiCharIndexMain, int aiCharIndexSupport0,
                                  int aiCharIndexSupport1)
{
    if (mList.IsFull()) {
        return 0;
    }
    tNISListEntry listEntry;
    listEntry.category = scriptCategory;
    listEntry.scriptIndex = -1;
    listEntry.controlBits = scriptControlBits;
    listEntry.scriptHandle = -1;
    listEntry.aiCharIndexMain = aiCharIndexMain;
    listEntry.aiCharIndexSupport0 = aiCharIndexSupport0;
    listEntry.aiCharIndexSupport1 = aiCharIndexSupport1;
    if (selectScriptNow) {
        int scriptIndex = mpNISEngine->SelectScriptFromCategory(scriptCategory, aiCharIndexMain, aiCharIndexSupport0, aiCharIndexSupport1);
        if (scriptIndex < 0) {
            return 0;
        }
        listEntry.scriptIndex = scriptIndex;
    }
    mList.AddToTail(listEntry);
    if (mState != keNISListState_Idle && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == keNISListState_Playing) {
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
int tNISList::AddByScriptIndex(int scriptIndex, int scriptControlBits, int aiCharIndexMain, int aiCharIndexSupport0, int aiCharIndexSupport1)
{
    if (mList.IsFull()) {
        return 0;
    }
    tNISListEntry listEntry;
    listEntry.category = 28;
    listEntry.controlBits = scriptControlBits;
    listEntry.scriptIndex = scriptIndex;
    listEntry.aiCharIndexMain = aiCharIndexMain;
    listEntry.aiCharIndexSupport0 = aiCharIndexSupport0;
    listEntry.aiCharIndexSupport1 = aiCharIndexSupport1;
    listEntry.scriptHandle = -1;
    mList.AddToTail(listEntry);
    if (mState != keNISListState_Idle && mNextPendingScriptIndex < 0) {
        mNextPendingScriptIndex = SetupNextScript(mList.GetNumEntries() - 1, false);
        if (mState == keNISListState_Playing) {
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
    if (from->mState == keNISListState_Playing) {
        return 0;
    }
    if (from->mList.GetNumEntries() != 0) {
        tNISListEntry entry;
        while (from->mList.RemoveFromHead(&entry)) {
            mList.AddToTail(entry);
        }
        from->Reset(true);
        if (mState != keNISListState_Idle && mNextPendingScriptIndex < 0) {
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
    if (mState == keNISListState_Loading) {
        CheckOnLoading();
    }
    if (mState != keNISListState_Idle) {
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
        if (mpNISEngine->GetRequestState(entry->scriptHandle) == keScriptRequestState_DataPending) {
            mState = keNISListState_Loading;
        } else {
            mState = keNISListState_Ready;
        }
    } else {
        if (entry->scriptHandle < 0) {
            mState = keNISListState_Loading;
        } else {
            mState = keNISListState_Ready;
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
    if (mState == keNISListState_Loading) {
        CheckOnLoading();
    }
    if (mState != keNISListState_Ready) {
        return mState;
    }
    tNISListEntry* entry = &mList[0];
    mState = keNISListState_Playing;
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
                    cTransitionObj* screenGrab
                        = ScriptEngine->MakeTransitionObject(keScriptTransition_CrossFade, header->startTransitionColour);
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
int tNISList::SkipForward(int numScriptsToSkip, bool doTransition)
{
    int target = numScriptsToSkip + mNumScriptsToSkipInProgress;
    if (target == mNumScriptsToSkipInProgress) {
        return mState;
    }
    if (target < mNextPendingScriptIndex) {
        target = mNextPendingScriptIndex;
    }
    int numEntries = mList.GetNumEntries();
    if (mState != keNISListState_Playing) {
        mNumScriptsToSkipInProgress = 0;
        if (target < numEntries) {
            RemoveFromHead(target);
            int state = mState;
            mNextPendingScriptIndex = -1;
            mState = keNISListState_Idle;
            if (state != keNISListState_Idle) {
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
        if (doTransition && DoTransitionToNext()) {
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
void tNISList::Reset(bool resetTransition)
{
    if (mPausedOnNextScriptLoading) {
        DoPause(false, true);
    }
    if (mNumPause != 0) {
        mNumPause = 1;
        DoPause(false, false);
    }
    if (mIsCutSceneHandler && mState == keNISListState_Playing) {
        cCutSceneTransitionMan* cutScene = SSXApp->Game->CutSceneTransitionMan;
        if (resetTransition) {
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
    mState = keNISListState_Idle;
    mDoSkip = 0;
    mInScriptTransition = false;
    mTransitionWaitFrames = 0;
    mIsStartTransition = false;
    mNumScriptsToSkipInProgress = 0;
    mNumPause = 0;
    mPlayOnReady = kePlayOnReady_No;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptCategory__8tNISListi);
#ifdef SKIP_ASM
// The category of a queued sequence, or 28 (none) when there is no such entry or it isn't a script.
int tNISList::GetScriptCategory(int listIndex)
{
    if (listIndex < mList.GetNumEntries() && mList[listIndex].category < 28) {
        return mList[listIndex].category;
    }
    return 28;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetVideoCategory__8tNISListi);
#ifdef SKIP_ASM
// Video categories come after the script ones; 32 (none) when there is no such entry or it isn't a video.
int tNISList::GetVideoCategory(int listIndex)
{
    if (listIndex < mList.GetNumEntries()) {
        if (mList[listIndex].category < 29) {
            return 32;
        }
        return mList[listIndex].category;
    }
    return 32;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptIndex__8tNISListi);
#ifdef SKIP_ASM
// A queued script's index, from the entry or from its request; -1 for videos and unknown entries.
int tNISList::GetScriptIndex(int listIndex)
{
    if (listIndex >= mList.GetNumEntries()) {
        return -1;
    }
    tNISListEntry* entry = &mList[listIndex];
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
cScriptPlayerMain* tNISList::GetScriptPlayer(int listIndex)
{
    if (listIndex < mList.GetNumEntries()) {
        tNISListEntry* entry = &mList[listIndex];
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
    if (mState == keNISListState_Loading) {
        CheckOnLoading();
    }
    return mState;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetPlayState__8tNISList);
#ifdef SKIP_ASM
// The list's play state (eNISListStatePlay).
int tNISList::GetPlayState()
{
    if (mState != keNISListState_Playing) {
        return keNISListStatePlay_Stopped;
    }
    if (mNumPause != 0) {
        return keNISListStatePlay_Paused;
    }
    if (mDoSkip == 0) {
        if (mList[0].controlBits & 8) {
            if (!mInScriptTransition || mTransitionWaitFrames - 1 > 0) {
                return keNISListStatePlay_PlayLoop;
            }
        } else if (!mpNISEngine->IsRequestPlaybackEnding(mList[0].scriptHandle)) {
            return keNISListStatePlay_PlayOnce;
        }
    }
    int noScript = -1;
    return mNextPendingScriptIndex <= noScript ? keNISListStatePlay_GoingToStop : keNISListStatePlay_GoingToNext;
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
    if (mState == keNISListState_Loading) {
        CheckOnLoading();
        return;
    }
    if (mState == keNISListState_Ready) {
        if (mPlayOnReady != kePlayOnReady_No) {
            Play(mPlayOnReady == kePlayOnReady_YesWithTransitionIn, false);
            mPlayOnReady = kePlayOnReady_No;
        }
    }
    if (mState != keNISListState_Playing || mNumPause != 0) {
        return;
    }
    if (mInScriptTransition) {
        tNISListEntry* topEntry = &mList[0];
        cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
        if (mTransitionWaitFrames != 0) {
            if (--mTransitionWaitFrames == 0) {
                if (!mIsStartTransition) {
                    PlayNextScriptOnAvailable();
                    return;
                }
                if (!IsVideo(topEntry)) {
                    mpNISEngine->ResumeScript(topEntry->scriptHandle);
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
        tNISListEntry* topEntry = &mList[mNextPendingScriptIndex];
        bool ready;
        if (!IsVideo(topEntry)) {
            ready = mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == keScriptRequestState_Ready;
        } else {
            ready = topEntry->scriptHandle >= 0;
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
    tNISListEntry* topEntry = &mList[0];
    bool goToNextScript = false;
    if (!IsVideo(topEntry)) {
        if (mpNISEngine->GetRequestState(topEntry->scriptHandle) == keScriptRequestState_Ready ||
            mpNISEngine->IsRequestPlaybackEnding(topEntry->scriptHandle)) {
            goToNextScript = true;
        }
    } else if (mpNISEngine->IsVideoOnLastFrame()) {
        DoTransitionToNext();
        goToNextScript = true;
    }
    if (goToNextScript) {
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
    if (mState != keNISListState_Playing || mDoSkip != 0) {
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
    if (mState != keNISListState_Playing) {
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
    if (mState != keNISListState_Playing) {
        return true;
    }
    return (mList[0].controlBits >> 2) & 1;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPendingScriptReady__8tNISList);
#ifdef SKIP_ASM
bool tNISList::IsPendingScriptReady()
{
    if (mState == keNISListState_Loading) {
        return false;
    }
    if (mNextPendingScriptIndex < 0) {
        return true;
    }
    tNISListEntry* entry = &mList[mNextPendingScriptIndex];
    if (IsVideo(entry)) {
        return entry->scriptHandle >= 0;
    }
    return mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == keScriptRequestState_Ready;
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
bool tNISList::IsPlayingScriptOwner(cScriptPlayerMain* pPlayer)
{
    if (mState != keNISListState_Playing) {
        return false;
    }
    tNISListEntry* entry = &mList[0];
    if (IsVideo(entry)) {
        return false;
    }
    return pPlayer == ScriptEngine->GetRequestPlayerByReqHandle(entry->scriptHandle);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPlayingVideo__8tNISList);
#ifdef SKIP_ASM
// Whether a video is playing at the head of the list.
int tNISList::IsPlayingVideo()
{
    return mState == keNISListState_Playing ? IsVideo(&mList[0]) : 0;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPausedPendingNextScript__8tNISList);
#ifdef SKIP_ASM
bool tNISList::IsPausedPendingNextScript()
{
    bool paused = false;
    if (mState == keNISListState_Playing) {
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
void tNISList::OnScriptPlay(int requestHandle, cScriptPlayerMain* pPlayer)
{
    if (IsPlayingScriptOwner(pPlayer)) {
        tSSXScriptHeader* header = GetSSXScriptHeader(pPlayer);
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
void tNISList::OnScriptUpdate(int requestHandle, cScriptPlayerMain* pPlayer, float currFrame, float frameDelta)
{
    if (IsPlayingScriptOwner(pPlayer) && mIsCutSceneHandler && !pPlayer->IsLoopingScript()) {
        tSSXScriptHeader* header = GetSSXScriptHeader(pPlayer);
        int updatesLeft = pPlayer->GetNumUpdatesToEndLeft();
        if (header->endFadeToTransitionFrames >= updatesLeft + 1) {
            DoTransitionToNext();
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptStopping__8tNISListiP17cScriptPlayerMain);
#ifdef SKIP_ASM
void tNISList::OnScriptStopping(int requestHandle, cScriptPlayerMain* pPlayer)
{
    if (IsPlayingScriptOwner(pPlayer)) {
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
void tNISList::OnScriptStop(int requestHandle, cScriptPlayerMain* pPlayer)
{
    if (IsPlayingScriptOwner(pPlayer)) {
        if (GetSSXScriptHeader(pPlayer)->isTransport) {
            cRenderStateMan::setCustomIrradiance(0);
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SetupNextScript__8tNISListib);
#ifdef SKIP_ASM
// Requests the first script (or readies the video) from index on that can be set up; returns its index or -1.
int tNISList::SetupNextScript(int startSearchIndex, bool ignoreSkipInheritScripts)
{
    int i;
    int count = mList.GetNumEntries();
    for (i = startSearchIndex; i < count; i++) {
        tNISListEntry* entry = &mList[i];
        if (ignoreSkipInheritScripts && (entry->controlBits & 2)) {
            continue;
        }
        if (entry->scriptHandle >= 0) {
            return i;
        }
        if (!IsVideo(entry)) {
            cSSXScriptEngine* engine = mpNISEngine;
            if (entry->scriptIndex >= 0) {
                entry->scriptHandle = engine->RequestScriptByIndex(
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
void tNISList::RemoveFromHead(int numToRemove)
{
    while (numToRemove != 0) {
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
                        cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_EventIfChanged(musicEvent);
                    }
                }
                mpNISEngine->ResetVideoEngine();
            }
        }
        mList.RemoveFromHead(0);
        numToRemove--;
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
            loading = mpNISEngine->GetRequestState(mList[mNextPendingScriptIndex].scriptHandle) == keScriptRequestState_DataPending;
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
    if (mState == keNISListState_Loading) {
        tNISListEntry* entry = &mList[0];
        if (!IsVideo(entry)) {
            int requestState = mpNISEngine->GetRequestState(entry->scriptHandle);
            if (requestState == 2) {
                mState = requestState;
            }
        } else {
            mState = keNISListState_Ready;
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
    tNISListEntry* topEntry = &mList[0];
    if (!IsVideo(topEntry)) {
        tSSXScriptHeader* header = GetSSXScriptHeader(ScriptEngine->GetRequestPlayerByReqHandle(topEntry->scriptHandle));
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
                transition->StartTransitionScreenGrab(
                    eTransitionInitiator_NIS,
                    ScriptEngine->MakeTransitionObject(keScriptTransition_CrossFade, header->endTransitionColour),
                    header->endFadeToTransitionFrames * (1.0f / 60.0f), 0);
                mTransitionWaitFrames = 0;
            }
            if (mTransitionWaitFrames > 0) {
                mIsStartTransition = false;
                mInScriptTransition = true;
            }
        }
    } else {
        const tVideoDB* pVideoDBEntry = GetVideoDBRecord(topEntry);
        cTransitionMan* transition = SSXApp->Game->getTransitionMan(0);
        if (transition->IsTransitionActive()) {
            transition->EndTransition();
        }
        if (pVideoDBEntry->transitionOutTime > 0.0f) {
            if (pVideoDBEntry->transitionOut != keScriptTransition_CrossFade) {
                transition->StartTransitionOut(
                    eTransitionInitiator_NIS,
                    mpNISEngine->MakeTransitionObject(pVideoDBEntry->transitionOut, pVideoDBEntry->transitionColour),
                    pVideoDBEntry->transitionOutTime);
                mTransitionWaitFrames = 0;
            } else {
                transition->StartTransitionScreenGrab(
                    eTransitionInitiator_NIS,
                    ScriptEngine->MakeTransitionObject(keScriptTransition_CrossFade, pVideoDBEntry->transitionColour),
                    pVideoDBEntry->transitionOutTime, 0);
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
    if (mState != keNISListState_Playing) {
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
            if (state >= keScriptRequestState_PlayPending && state <= keScriptRequestState_Paused) {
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
            if (mpNISEngine->GetRequestState(entry->scriptHandle) == keScriptRequestState_Paused) {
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
bool tNISList::IsVideo(tNISListEntry* pEntry)
{
    return pEntry->category >= 29;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetVideoDBRecord__8tNISListP13tNISListEntry);
#ifdef SKIP_ASM
// The video table record for the entry's category; there is one table for widescreen mode 2 and one for others.
const tVideoDB* tNISList::GetVideoDBRecord(tNISListEntry* pEntry)
{
    tBEOptionDB options =
        static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))->getOptions();
    return options.iUseWidescreen == 2 ? &kVideoDB[pEntry->category - (keSSXScriptCategory_Num + 1)]
                                       : &kVideoDBWidescreen[pEntry->category - (keSSXScriptCategory_Num + 1)];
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
    mpScriptEngine = this;
    mCurrAttachingBankNum = 10;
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
    mpScriptEngine = 0;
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
// Skips the NIS when any player presses skip (structural helper, no PSP counterpart).
static inline void skipIfPressed(cSSXScriptEngine* engine, tNISList* list)
{
    cAI* ai = SSXApp->Game->AI;
    int numPlayers = ai->NumberOfPlayersAllocated;
    for (int player = 0; player < numPlayers; player++) {
        cInput* input = ai->Players[player]->Input;
        if (input->Pad->getNumButtons() != 0 && engine->mNumFramesNoSkip == 0 && input->getState(kIS_NISSkip)) {
            list->DoSkip();
            return;
        }
    }
}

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
            skipIfPressed(this, list);
        }
        if (list->GetState() != keNISListState_Playing) {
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

INCLUDE_ASM("scripter/ssxscriptengine", SetNISListViewIndex__16cSSXScriptEnginei);
#ifdef SKIP_ASM
// Sets both main lists' view.
void cSSXScriptEngine::SetNISListViewIndex(int viewIndex)
{
    for (int i = 0; i < 2; i++) {
        mpNISLists[i].mViewIndex = viewIndex;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByVideoCategory__16cSSXScriptEngine8eNISListii);
#ifdef SKIP_ASM
int cSSXScriptEngine::AddToNISListByVideoCategory(eNISList list, int category, int controlBits)
{
    return mpNISLists[list].AddByVideoCategory(category, controlBits);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptCategory__16cSSXScriptEngine8eNISList18eSSXScriptCategoryibiii);
#ifdef SKIP_ASM
void cSSXScriptEngine::AddToNISListByScriptCategory(eNISList nisList, eSSXScriptCategory scriptCategory, int scriptControlBits, bool selectScriptNow, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex)
{
    mpNISLists[nisList].AddByScriptCategory(scriptCategory, scriptControlBits, selectScriptNow, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptIndex__16cSSXScriptEngine8eNISListiiiii);
#ifdef SKIP_ASM
void cSSXScriptEngine::AddToNISListByScriptIndex(eNISList nisList, int scriptIndex, int scriptControlBits, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex)
{
    mpNISLists[nisList].AddByScriptIndex(scriptIndex, scriptControlBits, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToNISListByScriptHashID__16cSSXScriptEngine8eNISListUiiiii);
#ifdef SKIP_ASM
// Adds the script with this hash, if the master table has it.
void cSSXScriptEngine::AddToNISListByScriptHashID(eNISList nisList, unsigned int scriptHashID, int scriptControlBits, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex)
{
    for (int i = 0; i < mpMasterTableHeader->numScripts; i++) {
        if (mpMasterTable[i].hashID == scriptHashID) {
            AddToNISListByScriptIndex(nisList, i, scriptControlBits, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
            return;
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ReadyNISList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::ReadyNISList(eNISList nisList)
{
    return mpNISLists[nisList].ReadyList(tNISList::kePlayOnReady_No);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayNISList__16cSSXScriptEngine8eNISListbT2);
#ifdef SKIP_ASM
// Starts a list. Unless it reports state 3 (playing), no list counts as playing afterwards.
int cSSXScriptEngine::PlayNISList(eNISList nisList, bool startWithTransitionIn, bool forceUpdate)
{
    mPlayingNISList = nisList;
    cRenderStateMan::setInNIS(true);
    int state = mpNISLists[nisList].Play(startWithTransitionIn, forceUpdate);
    if (state != keNISListState_Playing) {
        mPlayingNISList = keNISList_Num;
        cRenderStateMan::setInNIS(false);
    }
    return state;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", TransferNISList__16cSSXScriptEngine8eNISListT1);
#ifdef SKIP_ASM
// Moves one list's entries into another.
int cSSXScriptEngine::TransferNISList(eNISList to, eNISList from)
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
void cSSXScriptEngine::PauseNISList(eNISList nisList, bool isPaused)
{
    mpNISLists[nisList].Pause(isPaused);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", SkipNISListScripts__16cSSXScriptEngine8eNISListib);
#ifdef SKIP_ASM
void cSSXScriptEngine::SkipNISListScripts(eNISList nisList, int numScriptsToSkip, bool doTransition)
{
    mpNISLists[nisList].SkipForward(numScriptsToSkip, doTransition);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ResetNISList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
void cSSXScriptEngine::ResetNISList(eNISList nisList)
{
    mpNISLists[nisList].Reset(true);
    if (mPlayingNISList == nisList) {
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
int cSSXScriptEngine::GetNISListScriptCategory(eNISList nisList, int listIndex)
{
    return mpNISLists[nisList].GetScriptCategory(listIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListVideoCategory__16cSSXScriptEngine8eNISListi);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListVideoCategory(eNISList nisList, int listIndex)
{
    return mpNISLists[nisList].GetVideoCategory(listIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListScriptIndex__16cSSXScriptEngine8eNISListi);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListScriptIndex(eNISList nisList, int listIndex)
{
    return mpNISLists[nisList].GetScriptIndex(listIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListState__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListState(eNISList nisList)
{
    UpdateLoad();
    return mpNISLists[nisList].GetState();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListPlayState__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListPlayState(eNISList nisList)
{
    return mpNISLists[nisList].GetPlayState();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetNISListLength__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetNISListLength(eNISList nisList)
{
    return mpNISLists[nisList].GetLength();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsNISListNextScriptReady__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsNISListNextScriptReady(eNISList list)
{
    return mpNISLists[list].IsPendingScriptReady();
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
        skippable = mpNISLists[mPlayingNISList].GetPlayState() != keNISListStatePlay_Paused;
    }
    return skippable;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", IsPlayingNISListPlayer__16cSSXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsPlayingNISListPlayer(cScriptPlayerMain* pScriptPlayerMain)
{
    if (mPlayingNISList == keNISList_Num) {
        return false;
    }
    return mpNISLists[mPlayingNISList].IsPlayingScriptOwner(pScriptPlayerMain);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddToIdleListByScriptCategory__16cSSXScriptEngine8eNISList18eSSXScriptCategorybiii);
#ifdef SKIP_ASM
// The idle lists' version of AddToNISListByScriptCategory.
int cSSXScriptEngine::AddToIdleListByScriptCategory(eNISList list, eSSXScriptCategory category, bool flag, int arg0, int arg1,
                                    int arg2)
{
    return mpIdleLists[list].AddByScriptCategory(category, flag ? 8 : 0, false, arg0, arg1, arg2);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ReadyIdleList__16cSSXScriptEngine8eNISListb);
#ifdef SKIP_ASM
int cSSXScriptEngine::ReadyIdleList(eNISList list, bool noTransition)
{
    return mpIdleLists[list].ReadyList(noTransition ? tNISList::kePlayOnReady_YesWithNoTransition
                                                    : tNISList::kePlayOnReady_No);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PlayIdleList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::PlayIdleList(eNISList list)
{
    return mpIdleLists[list].Play(false, false);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", ResetIdleList__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
void cSSXScriptEngine::ResetIdleList(eNISList list)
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

INCLUDE_ASM("scripter/ssxscriptengine", GetIdleListState__16cSSXScriptEngine8eNISList);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetIdleListState(eNISList list)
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

INCLUDE_ASM("scripter/ssxscriptengine", RequestScriptByHashID__16cSSXScriptEngineUiiii);
#ifdef SKIP_ASM
// Requests the script with this hash; -1 if the master table lacks it.
int cSSXScriptEngine::RequestScriptByHashID(unsigned int hashID, int mainCharAIIndex, int supportChar0AIIndex,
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
int cSSXScriptEngine::SelectScriptFromCategory(eSSXScriptCategory category, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex)
{
    const tSSXHiveScriptFilter* pFinalChoice = GetScriptFromCategory(category, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
    if (pFinalChoice == 0) {
        return -1;
    }
    return pFinalChoice->scriptIndex;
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
void cSSXScriptEngine::OnPendingDataCancelled(int scriptDataIndex)
{
    CancelAsyncLoadScriptBank(GetBankNumberByDataIdentifier(scriptDataIndex, 2), scriptDataIndex);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnScriptDataReleased__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::OnScriptDataReleased(int scriptDataIndex)
{
    int asyncBankID = GetBankNumberByDataIdentifier(scriptDataIndex, 2);
    if (asyncBankID >= 0)
    {
        PurgeScriptBank(asyncBankID);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnAttachData__16cSSXScriptEnginePCcPviRPvT4);
#ifdef SKIP_ASM
// Registers attached data by the first three letters of its name: a script (type 0), an animation bank (1)
// or a sound bank (2). The first user value is the type, the second the bank slot.
void cSSXScriptEngine::OnAttachData(const char* pName, void* pData, int dataSize, void*& pUserData1, void*& pUserData2)
{
    if (strncmp("scr", pName, 3) == 0) {
        tSSXScriptHeader* header = const_cast<tSSXScriptHeader*>(GetSSXScriptHeader(static_cast<char*>(pData)));
        header->bankNum = mCurrAttachingBankNum;
        pUserData1 = 0;
        AttachScript(pData, header->scriptIndex);
    } else if (strncmp("anm", pName, 3) == 0) {
        pUserData1 = reinterpret_cast<void*>(1);
        pUserData2 = reinterpret_cast<void*>(mCurrAttachingBankNum);
        mAnimationBankManager.LinkBank(mCurrAttachingBankNum, static_cast<char*>(pData));
    } else if (strncmp("snd", pName, 3) == 0) {
        pUserData1 = reinterpret_cast<void*>(2);
        pUserData2 = reinterpret_cast<void*>(mCurrAttachingBankNum);
        mSoundBankManager.LinkBank(mCurrAttachingBankNum, static_cast<char*>(pData), dataSize);
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", OnDetachData__16cSSXScriptEnginePviT1T1);
#ifdef SKIP_ASM
// Releases attached data: a script (0), an animation bank (1) or a sound bank (2). The two user values OnAttachData
// handed out carry the type and the bank ID.
void cSSXScriptEngine::OnDetachData(void* pData, int dataSize, void* pUserData1, void* pUserData2)
{
    switch (reinterpret_cast<int>(pUserData1)) {
    case 0:
        DetachScript(GetSSXScriptHeader(static_cast<char*>(pData))->scriptIndex);
        break;
    case 1:
        mAnimationBankManager.UnlinkBank(reinterpret_cast<int>(pUserData2));
        break;
    case 2:
        mSoundBankManager.UnlinkBank(reinterpret_cast<int>(pUserData2));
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
void cSSXScriptEngine::OnReleaseRequest(int requestHandle, void* pUserData)
{
    ReleaseScriptSetupInfo(static_cast<tSSXScriptSetupInfo*>(pUserData));
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", AddObject__16cSSXScriptEngineP13cScriptObject);
#ifdef SKIP_ASM
// Adds the object to the database, and hands camera and transition objects to their view's camera manager.
// The object types have no source names: 1 is a camera, 2 a transition.
int cSSXScriptEngine::AddObject(cScriptObject* pObject)
{
    int retVal = cScriptDatabaseObject::AddObject(pObject);
    if (pObject->GetObjectType() == 1) {
        cScriptObjCamera* camera = static_cast<cScriptObjCamera*>(pObject);
        mObjectCameraManager[camera->GetViewIndex()].AddCameraObject(camera);
    } else if (pObject->GetObjectType() == 2) {
        cScriptObjTransition* transition = static_cast<cScriptObjTransition*>(pObject);
        mObjectCameraManager[transition->GetViewIndex()].SetTransitionObject(transition);
    }
    return retVal;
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
    cScriptObject* pObject = GetObject(objID);
    if (pObject->mObjType == 1) {
        return static_cast<cScriptObjCamera*>(pObject)->IsInUseByPlayer(playerID);
    } else if (pObject->mObjType == 2) {
        return static_cast<cScriptObjTransition*>(pObject)->IsInUseByPlayer(playerID);
    }
    return cScriptDatabaseObject::IsObjInUseByPlayer(objID, playerID);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetAnimationBankInfo__16cSSXScriptEnginei);
#ifdef SKIP_ASM
tScriptAnimBankInfo* cSSXScriptEngine::GetAnimationBankInfo(int scriptBankNum)
{
    return mAnimationBankManager.GetBankInfo(scriptBankNum);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetSoundBankInfo__16cSSXScriptEnginei);
#ifdef SKIP_ASM
tScriptSoundBankInfo* cSSXScriptEngine::GetSoundBankInfo(int scriptBankNum)
{
    return mSoundBankManager.GetBankInfo(scriptBankNum);
}
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", kCharacterMappingTable);
#ifdef SKIP_ASM
const int kCharacterMappingTable[] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481BD8);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481BE8);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481BF8);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481C08);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481C38);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481C68);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481C78);

INCLUDE_ASM("scripter/ssxscriptengine", GetSubjectRider__16cSSXScriptEngineiP17cScriptPlayerMain);
#ifdef SKIP_ASM
// The rider who plays a script role (the roles of BuildCharacterBitRoleArray), or 0. The computer and actor
// roles run on into each other's lists.
cRider* cSSXScriptEngine::GetSubjectRider(int subjectType, cScriptPlayerMain* pPlayer)
{
    switch (subjectType) {
    case 0: {
        int index = GetScriptSetupInfo(pPlayer)->mainCharAIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 1: {
        int index = GetScriptSetupInfo(pPlayer)->supportChar0AIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 2: {
        int index = GetScriptSetupInfo(pPlayer)->supportChar1AIIndex;
        if (index >= 0) {
            return SSXApp->Game->AI->Riders[index];
        }
        break;
    }
    case 3:
    case 4: {
        int i = subjectType - 3;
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
        int i = subjectType - 5;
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
        int i = subjectType - 10;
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
        int i = subjectType - 15;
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

// t4vect::z() in the PSP build: a reference to the element.
static inline float& vecZ(t4Vector& v) { return v.Vector.Z; }

INCLUDE_ASM("scripter/ssxscriptengine", GetAnchorOrientation__16cSSXScriptEngineiP17cScriptPlayerMainR8t4VectorRfN24);
#ifdef SKIP_ASM
void cSSXScriptEngine::GetAnchorOrientation(int anchorType, cScriptPlayerMain* pPlayer, t4Vector& basePos, float& baseRotX,
                                            float& baseRotY, float& baseRotZ)
{
    baseRotX = 0.0f;
    baseRotY = 0.0f;
    baseRotZ = 0.0f;
    basePos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    switch (anchorType) {
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: {
        cRider* rider = GetSubjectRider(anchorType - 40, pPlayer);
        if (rider != 0) {
            FillOrientationFromRiderOrientationInfo(rider, basePos, baseRotX, baseRotY, baseRotZ);
        }
        break;
    }
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16: case 17: case 18: {
        cRider* rider = GetSubjectRider(anchorType + 2, pPlayer);
        if (rider != 0) {
            FillOrientationFromStartPointInfo(rider, basePos, baseRotX, baseRotY, baseRotZ);
        }
        break;
    }
    case 25:
        FillOrientationFromObjectOrientationInfo(1, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        vecZ(basePos) -= 1000.0f;
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 26:
        FillOrientationFromObjectOrientationInfo(2, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 27:
        FillOrientationFromObjectOrientationInfo(3, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 28:
        FillOrientationFromObjectOrientationInfo(4, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 29:
    {
        eBESectionID section = kSECTION_SKY_G;
        if (GetSSXScriptHeader(pPlayer)->isTransport) {
            section = kSECTION_TRANSPORT;
        }
        FillOrientationFromObjectOrientationInfo(5, basePos, baseRotX, baseRotY, baseRotZ, section, 0);
        break;
    }
    case 30:
    {
        eBESectionID section = kSECTION_SKY_G;
        if (GetSSXScriptHeader(pPlayer)->isTransport) {
            section = kSECTION_TRANSPORT;
        }
        FillOrientationFromObjectOrientationInfo(6, basePos, baseRotX, baseRotY, baseRotZ, section, 0);
        break;
    }
    case 31:
        FillOrientationFromObjectOrientationInfo(9, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 32:
        FillOrientationFromObjectOrientationInfo(10, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        break;
    case 33:
        FillOrientationFromObjectOrientationInfo(11, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        break;
    case 34: case 35: case 36:
        FillOrientationFromObjectOrientationInfo(anchorType - 22, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 37: case 38: case 39:
        FillOrientationFromObjectOrientationInfo(anchorType - 22, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        break;
    case 19:
        FillOrientationFromObjectOrientationInfo(7, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 20: case 21: case 22: {
        static t3Vector kPodiumOffsetTable[3] = {
            t3Vector(-20.0f, 0.0f, 340.0f),
            t3Vector(-20.0f, -275.0f, 280.0f),
            t3Vector(-20.0f, 275.0f, 280.0f),
        };
        const t3Vector& base = kPodiumOffsetTable[anchorType - 20];
        t4Vector offset(base.Vector.X, base.Vector.Y, base.Vector.Z, 0.0f);
        FillOrientationFromObjectOrientationInfo(0, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, &offset);
        break;
    }
    case 23:
        FillOrientationFromObjectOrientationInfo(0, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        {
            t4Vector normal;
            t4Vector hit;
            if (SSXApp->getGame()->getNash()->getGroundHeight(basePos, hit, normal)) {
                basePos.Vector.Z = hit.Vector.Z;
            }
        }
        break;
    case 24:
        FillOrientationFromObjectOrientationInfo(8, basePos, baseRotX, baseRotY, baseRotZ, kSECTION_SKY_G, 0);
        break;
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", MakeTransitionObject__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// Builds a script transition (an eScriptTransition) in black or white; the cross fade is always white. None for the
// camera blend and the cut.
cTransitionObj* cSSXScriptEngine::MakeTransitionObject(int transitionType, int transitionColour)
{
    tARGB transitionARGB;
    switch (transitionColour) {
    case keScriptTransitionColour_Black:
        transitionARGB.set(1.0f, 0.0f, 0.0f, 0.0f);
        break;
    case keScriptTransitionColour_White:
        transitionARGB.set(1.0f, 1.0f, 1.0f, 1.0f);
        break;
    }
    switch (transitionType) {
    case keScriptTransition_CameraBlend:
        break;
    case keScriptTransition_Fade:
        return new cFade_TObj(transitionARGB);
    case keScriptTransition_WipeLeft:
        return new cWipe_TObj(transitionARGB, kHTransitionLeft, kVTransitionNone);
    case keScriptTransition_WipeRight:
        return new cWipe_TObj(transitionARGB, kHTransitionRight, kVTransitionNone);
    case keScriptTransition_WipeUp:
        return new cWipe_TObj(transitionARGB, kHTransitionNone, kVTransitionUp);
    case keScriptTransition_WipeDown:
        return new cWipe_TObj(transitionARGB, kHTransitionNone, kVTransitionDown);
    case keScriptTransition_WipeCircle:
        return new cCircle_TObj(transitionARGB);
    case keScriptTransition_CrossFade:
        return new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    case keScriptTransition_Cut:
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
    cAudioInterface::bxAudio()->OnScriptMusicEvent(0x14, 1);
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
    case keNISStartSituation_InitEvent: {
        cBE::getBE()->getInterface(kInt_Newrace);
        // Pairs of script category and view, ending with a negative category.
        const tNISSequenceStep* sequence = kpFlyInScriptSequenceTable[cBENewRaceInterface::newRace.cGamePath];
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        if (network->getIsNetworkGame()) {
            sequence = kTrackStartSequenceMPNet;
        }
        if (sequence) {
            for (int i = 0; sequence[i].category >= 0; i++) {
                ScriptEngine->AddToNISListByScriptCategory(keNISList_Main, sequence[i].category,
                                                           sequence[i].viewIndex, false, -1, -1, -1);
            }
        }
        break;
    }
    case keNISStartSituation_RestartEvent:
    case keNISStartSituation_NextHeat:
        ScriptEngine->AddToNISListByScriptCategory(keNISList_Main,
                                                   keSSXScriptCategory_wcracestartframe, 0, false, -1, -1, -1);
        break;
    case keNISStartSituation_LastHeat:
        ScriptEngine->AddToNISListByScriptCategory(keNISList_Main, keSSXScriptCategory_wcracestartgate,
                                                   3, false, -1, -1, -1);
        ScriptEngine->AddToNISListByScriptCategory(keNISList_Main,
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
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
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
        ScriptEngine->AddToNISListByScriptCategory(keNISList_Main, category, 1, false, riders[0], riders[1],
                                                   riders[2]);
    }
    if (race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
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
    ScriptEngine->AddToNISListByScriptCategory(keNISList_Main,
                                               keSSXScriptCategory_wcriderchallengeoneventendintro, 1, false,
                                               rivalAIIndex, -1, -1);
    ScriptEngine->AddToNISListByScriptCategory(keNISList_Main,
                                               keSSXScriptCategory_wcriderchallengeoneventendmain, 3, false,
                                               rivalAIIndex, -1, -1);
    player->setRivalChallengePlayed(rider, location.segmentID, isRace, true);
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", GetScriptFromCategory__16cSSXScriptEngine18eSSXScriptCategoryiii);
#ifdef SKIP_ASM
// Picks at random among the category's scripts that fit the characters, keeping only those played least often.
const tSSXHiveScriptFilter* cSSXScriptEngine::GetScriptFromCategory(eSSXScriptCategory category, int mainCharAIIndex, int supportChar0AIIndex,
                                                                   int supportChar1AIIndex)
{
    if (mpFilterTableHeader == 0 || mpCategoryFilterTable[category].numScripts == 0) {
        return 0;
    }
    int roleBits[21];
    BuildCharacterBitRoleArray(roleBits, mainCharAIIndex, supportChar0AIIndex, supportChar1AIIndex);
    int fewestPlays = 0xFFFF;
    int numFound = 0;
    const tSSXHiveScriptFilter** found = new ("ScriptChoice", 0x100, 0) const tSSXHiveScriptFilter*[100];
    int numScripts = mpCategoryFilterTable[category].numScripts;
    const tSSXHiveScriptFilter* filters = mpCategoryFilterTable[category].scriptFilterPtr.pScriptFilter;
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
        mCurrAttachingBankNum = bankNum;
        bank->dataBankHandle = AttachData(pFilename, data, size);
        mCurrAttachingBankNum = 10;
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
    tSSXScriptBankInfo& pCurrBank = mScriptDataBanks[bankNum];
    pCurrBank.dataIdentifier = dataIdentifier;
    if (pMem) {
        pCurrBank.asyncHandle = ASYNCFILE_loadat(pFilename, pMem, memSize);
        pCurrBank.dynamicMem = false;
    } else {
        pCurrBank.asyncHandle = ASYNCFILE_load(pFilename, memFlags);
        pCurrBank.dynamicMem = true;
    }
    if (pCurrBank.asyncHandle) {
        mNumAsyncs++;
    }
    if (!pCurrBank.asyncHandle) {
        pCurrBank.Clear();
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", PurgeScriptBank__16cSSXScriptEnginei);
#ifdef SKIP_ASM
void cSSXScriptEngine::PurgeScriptBank(int bankNum)
{
    tSSXScriptBankInfo& pCurrBank = mScriptDataBanks[bankNum];
    if (pCurrBank.dataBankHandle) {
        void* data = DetachData(pCurrBank.dataBankHandle);
        if (pCurrBank.dynamicMem && data) {
            delete[] static_cast<char*>(data);
        }
    } else if (pCurrBank.asyncHandle) {
        ASYNCFILE_cancel(pCurrBank.asyncHandle);
        ASYNCFILE_release(pCurrBank.asyncHandle, 0, 0);
        mNumAsyncs--;
    }
    pCurrBank.Clear();
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", CancelAsyncLoadScriptBank__16cSSXScriptEngineii);
#ifdef SKIP_ASM
// Stops a bank's pending load and frees its slot.
void cSSXScriptEngine::CancelAsyncLoadScriptBank(int bankNum, int dataIdentifier)
{
    tSSXScriptBankInfo* pCurrBank = &mScriptDataBanks[bankNum];
    if (pCurrBank->asyncHandle != 0) {
        ASYNCFILE_cancel(pCurrBank->asyncHandle);
        ASYNCFILE_release(pCurrBank->asyncHandle, 0, 0);
        mNumAsyncs--;
        pCurrBank->Clear();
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
                mCurrAttachingBankNum = i;
                bank->dataBankHandle = AttachData(name, data, size);
                mCurrAttachingBankNum = 10;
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
                mpCategoryFilterTable[i].scriptFilterPtr.scriptFilterOffset =
                    reinterpret_cast<int>(data) + mpCategoryFilterTable[i].scriptFilterPtr.scriptFilterOffset;
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromStartPointInfo__16cSSXScriptEngineP6cRiderR8t4VectorRfN23);
#ifdef SKIP_ASM
// 97.10%: only the order of the Dir loads before the square root differs (see docs/problematic_functions.md).
void cSSXScriptEngine::FillOrientationFromStartPointInfo(cRider* pRider, t4Vector& basePos, float& baseRotX, float& baseRotY,
                                                         float& baseRotZ)
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Default, pRider->getAIIndex());
    basePos = t4Vector(start->Pos.Vector.X, start->Pos.Vector.Y, start->Pos.Vector.Z, 1.0f);
    baseRotZ = EA::Math::fATan2(start->Dir.Vector.Y, start->Dir.Vector.X);
    float height = start->Dir.Vector.Z;
    t2Vector flat(start->Dir);
    baseRotY = EA::Math::fATan2(height, ~flat);
    baseRotX = 0.0f;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromRiderOrientationInfo__16cSSXScriptEngineP6cRiderR8t4VectorRfN23);
#ifdef SKIP_ASM
void cSSXScriptEngine::FillOrientationFromRiderOrientationInfo(cRider* pRider, t4Vector& basePos, float& baseRotX, float& baseRotY,
                                                               float& baseRotZ)
{
    basePos = pRider->getPosition();
    t4Vector dir = pRider->getFront();
    baseRotZ = EA::Math::fATan2(dir.Vector.Y, dir.Vector.X);
    t2Vector flat(dir.Vector.X, dir.Vector.Y);
    baseRotY = EA::Math::fATan2(dir.Vector.Z, EA::Math::fSqrt(flat.Vector.X * flat.Vector.X + flat.Vector.Y * flat.Vector.Y));
    baseRotX = 0.0f;
}
#endif

INCLUDE_ASM("scripter/ssxscriptengine", FillOrientationFromObjectOrientationInfo__16cSSXScriptEngineiR8t4VectorRfN2312eBESectionIDP8t4Vector);
#ifdef SKIP_ASM
void cSSXScriptEngine::FillOrientationFromObjectOrientationInfo(int objectType, t4Vector& basePos, float& baseRotX,
                                                                float& baseRotY, float& baseRotZ, eBESectionID overrideSectionID,
                                                                t4Vector* pBaseOffset)
{
    if (overrideSectionID == kSECTION_SKY_G) {
        eBELocationID location =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
        overrideSectionID = kLocationToSectionConvTable[location];
    }
    tResourceID* anchorTable = mpAnchorTableDB[overrideSectionID];
    if (anchorTable == 0) {
        return;
    }
    tResourceID id = anchorTable[objectType];
    if (id == tResourceID::Invalid()) {
        return;
    }
    tInstanceRecord* instance = cWorld::m_pTheWorld->getInstanceResource(id);
    basePos = t4Vector(instance->m_fmTransform.Matrix.M[3][0], instance->m_fmTransform.Matrix.M[3][1],
                   instance->m_fmTransform.Matrix.M[3][2], 1.0f);
    baseRotZ = EA::Math::fATan2(instance->m_fmTransform.Matrix.M[0][1], instance->m_fmTransform.Matrix.M[0][0]);
    baseRotY = EA::Math::fASin(instance->m_fmTransform.Matrix.M[0][2]);
    baseRotX = 0.0f;
    if (pBaseOffset != 0) {
        t4Matrix transform = instance->m_fmTransform;
        t4Vector localOffset = *pBaseOffset;
        localOffset.Vector.W = 0.0f;
        localOffset = transform * localOffset;
        basePos += localOffset;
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
void cSSXScriptEngine::ReleaseScriptSetupInfo(tSSXScriptSetupInfo* pSetupInfo)
{
    tSSXScriptSetupInfoLinked* linked = (tSSXScriptSetupInfoLinked*)pSetupInfo;
    linked->pNext = mpSetupInfoUnused;
    linked->mainCharAIIndex = -1;
    linked->supportChar0AIIndex = -1;
    linked->supportChar1AIIndex = -1;
    linked->viewIndex = -1;
    mpSetupInfoUnused = linked;
}
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", kTrackStartSequenceWC);
#ifdef SKIP_ASM
const tNISSequenceStep kTrackStartSequenceWC[] = {{keSSXScriptCategory_wcracestartestablish, 0}, {keSSXScriptCategory_wcracestartentrance, 3}, {keSSXScriptCategory_wcracestartframe, 0}, {static_cast<eSSXScriptCategory>(-1), 0}};
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", kTrackStartSequenceSE);
#ifdef SKIP_ASM
const tNISSequenceStep kTrackStartSequenceSE[] = {{keSSXScriptCategory_wcracestartgate, 3}, {keSSXScriptCategory_wcracestartframe, 0}, {static_cast<eSSXScriptCategory>(-1), 0}};
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", kTrackStartSequenceMPNet);
#ifdef SKIP_ASM
const tNISSequenceStep kTrackStartSequenceMPNet[] = {{keSSXScriptCategory_wcracestartgate, 3}, {static_cast<eSSXScriptCategory>(-1), 0}};
#endif

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481E90);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481EA0);

INCLUDE_RODATA("scripter/ssxscriptengine", D_00481EB0);

INCLUDE_ASM("scripter/ssxscriptengine", BuildCharacterBitRoleArray__16cSSXScriptEnginePiiii);
#ifdef SKIP_ASM
// For each of the 21 script roles, the bit of the character that would play it (0 when nobody does): the
// three given riders, then the players, computer riders, actors and all riders in order.
void cSSXScriptEngine::BuildCharacterBitRoleArray(int* pCharBitRoleArray, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex)
{
    cAI* ai = SSXApp->Game->AI;
    int numPlayers = ai->NumberOfPlayersAllocated;
    int numComputers = ai->NumberOfComputersAllocated;
    for (int role = 0; role < 21; role++) {
        pCharBitRoleArray[role] = 0;
        switch (role) {
        case 0:
            if (mainCharAIIndex < 0) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Riders[mainCharAIIndex]->getIdentity()];
            break;
        case 1:
            if (supportChar0AIIndex < 0) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Riders[supportChar0AIIndex]->getIdentity()];
            break;
        case 2:
            if (supportChar1AIIndex < 0) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Riders[supportChar1AIIndex]->getIdentity()];
            break;
        case 3:
        case 4:
            if (role - 3 >= numPlayers) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Players[role - 3]->getIdentity()];
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (role - 5 >= numComputers) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Computers[role - 5]->getIdentity()];
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (role - 10 >= ai->NumberOfActorsAllocated) {
                break;
            }
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Actors[role - 10]->getIdentity()];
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
            pCharBitRoleArray[role] = kCharacterMappingTable[ai->Riders[role - 15]->getIdentity()];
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

#ifdef SKIP_ASM
// Retail has these after the scripter units' other data (the PSP's all_in_one_scripter defines them), in the range
// the yaml gives sound/ssxAudio, where the matching build takes them from INCLUDE_RODATA lines.
const eBESectionID kLocationToSectionConvTable[23] = {
    kSECTION_ARA1, kSECTION_BRA2, kSECTION_CRA3, kSECTION_DRA4, kSECTION_ERA5, kSECTION_ASS1, kSECTION_DSS2,
    kSECTION_ESS3, kSECTION_ABA1, kSECTION_CBA2, kSECTION_EBA3, kSECTION_BHP1, kSECTION_CHP2, kSECTION_EHP3,
    kSECTION_ABC1, kSECTION_DBC2, kSECTION_EBC3, kSECTION_HUB_A, kSECTION_HUB_B, kSECTION_HUB_C, kSECTION_HUB_D,
    kSECTION_HUB_E, kSECTION_SKY_F,
};
const tVideoDB kVideoDB[3] = {
    {"data/movies/ABC1.mpc", 1, 1, 2.0f, 0x21, 0, -1},
    {"data/movies/DBC2.mpc", 1, 1, 2.0f, 0x21, 0, -1},
    {"data/movies/EBC3.mpc", 1, 1, 2.0f, 0x21, 0, -1},
};
const tVideoDB kVideoDBWidescreen[3] = {
    {"data/movies/ABC1ws.mpc", 1, 1, 2.0f, 0x21, 0, -1},
    {"data/movies/DBC2ws.mpc", 1, 1, 2.0f, 0x21, 0, -1},
    {"data/movies/EBC3ws.mpc", 1, 1, 2.0f, 0x21, 0, -1},
};
#endif
