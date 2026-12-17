#include "common.h"
#include "scripter/scriptdbobject.h"
#include "scripter/scriptobjcammgr.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptobjtransition.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "camera/camera.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("scripter/scriptobjcammgr", __23cScriptObjCameraManager);
#ifdef SKIP_ASM
cScriptObjCameraManager::cScriptObjCameraManager()
    : cScriptObject(0)
{
    for (int i = 0; i < 2; i++) {
        mpCameraObjects[i] = 0;
    }
    for (int j = 0; j < 9; j++) {
        mEntityCameras[j].SetCameraManager(this);
    }
    mpTransitionObject = 0;
    mViewIndex = -1;
    ResetScriptManagementVars();
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", Update__23cScriptObjCameraManager);
#ifdef SKIP_ASM
// Moves the focus box to the view's camera and, if no player entity holds the manager, picks a camera.
void cScriptObjCameraManager::Update()
{
    if (IsInUse()) {
        mFocusBox.setPosition(SSXApp->getGame()->getGameView(mViewIndex)->getPosition());
        if (GetPlayer() == 0) {
            SetupCameraObject(0, 0);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", SetViewIndex__23cScriptObjCameraManageri);
#ifdef SKIP_ASM
void cScriptObjCameraManager::SetViewIndex(int viewIndex)
{
    mViewIndex = viewIndex;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", GetNumScriptEntities__23cScriptObjCameraManager);
#ifdef SKIP_ASM
int cScriptObjCameraManager::GetNumScriptEntities()
{
    return 10;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", GetScriptEntity__23cScriptObjCameraManageri);
#ifdef SKIP_ASM
// Entity 0 is the manager itself; the others are its cameras.
cScriptEntity* cScriptObjCameraManager::GetScriptEntity(int index)
{
    if (index == 0) {
        return this;
    }
    return &mEntityCameras[index - 1];
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", AddCameraObject__23cScriptObjCameraManagerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Takes the camera into a free slot. Returns false when both slots are used.
bool cScriptObjCameraManager::AddCameraObject(cScriptObjCamera* pCameraObject)
{
    for (int i = 0; i < 2; i++) {
        if (mpCameraObjects[i] == 0) {
            mpCameraObjects[i] = pCameraObject;
            pCameraObject->SetCameraManager(this);
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", RemoveCameraObject__23cScriptObjCameraManagerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Gives up the camera with this object ID: lets its entity go and clears the track attached to it.
bool cScriptObjCameraManager::RemoveCameraObject(cScriptObjCamera* pCameraObject)
{
    int searchObjID = pCameraObject->GetObjectID();
    for (int i = 0; i < 2; i++) {
        if (mpCameraObjects[i] != 0 && mpCameraObjects[i]->GetObjectID() == searchObjID) {
            if (IsInUse() && mpCameraObjects[i]->GetCameraEntity() != 0) {
                mpCameraObjects[i]->SetCameraEntity(0);
                for (int j = 0; j < 2; j++) {
                    if (mAttachedCameraObject[j] == i) {
                        mAttachedCameraObject[j] = -1;
                        break;
                    }
                }
            }
            mpCameraObjects[i]->SetCameraManager(0);
            mpCameraObjects[i] = 0;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", SetTransitionObject__23cScriptObjCameraManagerP20cScriptObjTransition);
#ifdef SKIP_ASM
bool cScriptObjCameraManager::SetTransitionObject(cScriptObjTransition* pTransitionObject)
{
    if (pTransitionObject == 0) {
        if (mpTransitionObject->IsInUse()) {
            mpTransitionObject->SetTransition(-1, keScriptTransition_Num, 0.0f, 0.0f, 0.0f, 0.0f);
            mInTransition = false;
        }
        mpTransitionObject->SetCameraManager(0);
        mpTransitionObject = 0;
        return true;
    }
    if (mpTransitionObject) {
        return false;
    }
    mpTransitionObject = pTransitionObject;
    pTransitionObject->SetCameraManager(this);
    return true;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", OnStartObjectUse__23cScriptObjCameraManageri);
#ifdef SKIP_ASM
// Reserves the manager for the player. While the player runs a queued script, the AI keeps the cameras' focus
// box in focus.
void cScriptObjCameraManager::OnStartObjectUse(int playerID)
{
    cScriptDatabaseObject::GetDatabaseObject()->MarkObjectAsReserved(mObjID, playerID);
    ResetScriptManagementVars();
    if (ScriptEngine->IsPlayingNISListPlayer(ScriptEngine->GetRequestPlayerByPlayerID(playerID))) {
        SSXApp->getGame()->getAI()->getFocusMan()->addbox(&mFocusBox);
        mUseFocusBox = true;
    }
    cScriptObject::OnStartObjectUse(playerID);
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", OnEndObjectUse__23cScriptObjCameraManageri);
#ifdef SKIP_ASM
// Frees the manager's reservation, lets go of the cameras and the transition, and takes the focus box back.
void cScriptObjCameraManager::OnEndObjectUse(int playerID)
{
    cScriptDatabaseObject::GetDatabaseObject()->MarkObjectAsUnreserved(mObjID);
    for (int i = 0; i < 2; i++) {
        int attached = mAttachedCameraObject[i];
        if (attached >= 0) {
            mpCameraObjects[attached]->SetCameraEntity(0);
            mAttachedCameraObject[i] = -1;
        }
    }
    if (mpTransitionObject) {
        mpTransitionObject->SetTransition(-1, keScriptTransition_Num, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (mUseFocusBox) {
        SSXApp->getGame()->getAI()->getFocusMan()->removebox(&mFocusBox);
        mUseFocusBox = false;
    }
    ResetScriptManagementVars();
    cScriptObject::OnEndObjectUse(playerID);
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", OnInSeqKeyEvent__23cScriptObjCameraManagerP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
// Key flag 4 starts the transition to the frame's cameras (a music-synced cut is put off
// until the beat); flag 8 ends the blocks: with no camera left everything is let go.
void cScriptObjCameraManager::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits)
{
    if ((eventBits & 0xC) == 0) {
        return;
    }
    tSSXFrameCameraManager frame;
    GetSSXCameraManagerFrame(pEntity, &frame);
    if (eventBits & 4) {
        bool doTransition = true;
        tSSXHeaderCameraManager* header = GetSSXCameraManagerHeader(pEntity);
        if (header->musicSync) {
            tActiveCamera* first = frame.pActiveCameraList;
            if (frame.numActiveCamera > 1 && !mBeatOccurred &&
                first->pCustom->transitionIn == keScriptTransition_Cut) {
                mCutOnBeat = true;
                doTransition = false;
            }
        }
        if (doTransition) {
            DoCameraTransition(&frame, currFrame);
        }
    }
    if (eventBits & 8) {
        if (frame.numActiveCamera == 0) {
            if (mpTransitionObject) {
                mpTransitionObject->SetTransition(-1, keScriptTransition_Num, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            for (int i = 0; i < 2; i++) {
                SetupCameraObject(i, 9);
            }
        } else {
            if (mCutOnBeat) {
                DoCameraTransition(&frame, currFrame);
                mCutOnBeat = false;
            }
            int tracks = 0;
            for (tActiveCamera* camera = frame.pActiveCameraList; camera; camera = camera->pNext) {
                tracks |= 1 << camera->data.track;
            }
            for (int i = 0; i < 2; i++) {
                if (((tracks >> i) & 1) == 0) {
                    SetupCameraObject(i, 9);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", OnInSeqUpdate__23cScriptObjCameraManagerP19cScriptPlayerEntityiffi);
#ifdef SKIP_ASM
// With music sync, watches the music for the start of a beat (the time left in the beat goes up) and makes a cut
// waiting for the beat. Then runs the transition into the frame's camera: a camera blend shares the weight between
// the two tracks over the overlap, the effect transitions run the transition object and swap the cameras when it
// is done, a cross fade just waits for the transition object.
void cScriptObjCameraManager::OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float currFrame, float frameDelta,
                                            int eventBits)
{
    tSSXFrameCameraManager camFrame;
    GetSSXCameraManagerFrame(pEntity, &camFrame);
    if (GetSSXCameraManagerHeader(pEntity)->musicSync) {
        mBeatOccurred = false;
        cSSXAudio* audio = cAudioInterface::bxAudio();
        if (audio->mSongPlaying) {
            float timeLeft = audio->GetMusicSys()->MUSIC_GetTimeToNextBeat();
            if (mLastBeatTimeLeft < timeLeft) {
                mBeatOccurred = true;
                if (mCutOnBeat) {
                    DoCameraTransition(&camFrame, currFrame);
                    mCutOnBeat = false;
                }
            }
            mLastBeatTimeLeft = timeLeft;
        } else {
            mBeatOccurred = true;
        }
    }

    if (camFrame.numActiveCamera == 0 || !mInTransition) {
        return;
    }
    tActiveCamera* active = camFrame.pActiveCameraList;
    switch (active->pCustom->transitionIn) {
    case keScriptTransition_CameraBlend: {
        if (static_cast<float>(active->data.overlapInFrames + active->data.scriptStartFrame) < currFrame) {
            mInTransition = false;
        }
        cScriptObjCamera* camera = GetCameraObjectByTrack(active->data.track);
        cScriptObjCamera* other = GetCameraObjectByTrack(1 - active->data.track);
        if (other == 0) {
            mInTransition = false;
            break;
        }
        float weight = 1.0f;
        if (static_cast<float>(active->data.overlapInFrames + active->data.scriptStartFrame) < currFrame) {
            mInTransition = false;
        } else {
            weight = (currFrame - active->data.scriptStartFrame) / static_cast<float>(active->data.overlapInFrames);
        }
        camera->SetCameraWeight(weight);
        other->SetCameraWeight(1.0f - weight);
        break;
    }
    case keScriptTransition_Fade:
    case keScriptTransition_WipeLeft:
    case keScriptTransition_WipeRight:
    case keScriptTransition_WipeUp:
    case keScriptTransition_WipeDown:
    case keScriptTransition_WipeCircle: {
        cScriptObjCamera* camera = GetCameraObjectByTrack(active->data.track);
        cScriptObjCamera* other = GetCameraObjectByTrack(1 - active->data.track);
        mpTransitionObject->Update(frameDelta);
        if (!mpTransitionObject->IsInUse()) {
            mInTransition = false;
        }
        if (mInTransition && other != 0 &&
            currFrame < static_cast<float>(active->data.overlapInFrames + active->data.scriptStartFrame)) {
            other->SetCameraWeight(1.0f);
            camera->SetCameraWeight(0.0f);
        } else {
            if (other != 0) {
                other->SetCameraWeight(0.0f);
            }
            camera->SetCameraWeight(1.0f);
        }
        break;
    }
    case keScriptTransition_CrossFade:
        mpTransitionObject->Update(frameDelta);
        if (!mpTransitionObject->IsInUse()) {
            mInTransition = false;
        }
        break;
    case keScriptTransition_Cut:
        break;
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", IsMatchingEntity__23cScriptObjCameraManagerP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// A camera entity (type 4) matches when its script was set up for this manager's view.
bool cScriptObjCameraManager::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    if (type != 4) {
        return false;
    } else {
        return ScriptEngine->GetScriptSetupInfo(pEntity->GetOwner())->viewIndex == mViewIndex;
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", ResetScriptManagementVars__23cScriptObjCameraManager);
#ifdef SKIP_ASM
void cScriptObjCameraManager::ResetScriptManagementVars()
{
    for (int i = 0; i < 2; i++) {
        mAttachedCameraObject[i] = -1;
    }
    mMainCameraIndex = 0;
    mInTransition = false;
    mCutOnBeat = false;
    mBeatOccurred = true;
    mLastBeatTimeLeft = 1000000000.0f;
    t4Vector origin;
    origin.Vector.X = 0.0f;
    origin.Vector.Y = 0.0f;
    origin.Vector.Z = 0.0f;
    origin.Vector.W = 1.0f;
    mFocusBox.setPosition(origin);
    mUseFocusBox = false;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", SetupCameraObject__23cScriptObjCameraManagerii);
#ifdef SKIP_ASM
// Gives the track's camera object the playing camera entity of the given sub type; sub type 9 lets it go.
// A track without a camera object takes the first one that isn't in use.
void cScriptObjCameraManager::SetupCameraObject(int trackIndex, int cameraSubType)
{
    int cameraIndex = mAttachedCameraObject[trackIndex];
    if (cameraIndex < 0) {
        if (cameraSubType == 9) {
            return;
        }
        for (int i = 0; i < 2; i++) {
            if (mpCameraObjects[i] && !mpCameraObjects[i]->IsInUse()) {
                cameraIndex = i;
                break;
            }
        }
        if (cameraIndex < 0) {
            return;
        }
    }
    if (cameraSubType == 9) {
        mpCameraObjects[cameraIndex]->SetCameraEntity(0);
        mAttachedCameraObject[trackIndex] = -1;
    } else {
        cScriptEntityCamera* current = mpCameraObjects[cameraIndex]->GetCameraEntity();
        if (!current || current->mSubType != cameraSubType) {
            for (int j = 0; ; j++) {
                if (j >= 9) {
                    return;
                }
                if (mEntityCameras[j].IsPlaying() && mEntityCameras[j].mSubType == cameraSubType) {
                    mpCameraObjects[cameraIndex]->SetCameraEntity(&mEntityCameras[j]);
                    break;
                }
            }
        }
        mAttachedCameraObject[trackIndex] = cameraIndex;
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", GetCameraObjectByTrack__23cScriptObjCameraManageri);
#ifdef SKIP_ASM
cScriptObjCamera* cScriptObjCameraManager::GetCameraObjectByTrack(int track)
{
    int cameraObjectIndex = mAttachedCameraObject[track];
    if (cameraObjectIndex < 0) {
        return 0;
    }
    return mpCameraObjects[cameraObjectIndex];
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", DoCameraTransition__23cScriptObjCameraManagerP22tSSXFrameCameraManagerf);
#ifdef SKIP_ASM
// Cuts to the frame's active camera, releasing the other track's. Unless the transition is a cut or has no
// overlap, the transition object runs it (blends need none).
void cScriptObjCameraManager::DoCameraTransition(tSSXFrameCameraManager* pFrameInfo, float currFrame)
{
    tActiveCamera* active = pFrameInfo->pActiveCameraList;
    int track = active->data.track;
    for (int i = 0; i < 2; i++) {
        if (i != track) {
            if (active->pCustom->transitionIn >= keScriptTransition_CrossFade) {
                SetupCameraObject(i, 9);
            } else {
                cScriptObjCamera* camera = GetCameraObjectByTrack(i);
                if (camera) {
                    camera->SetCameraWeight(0.0f);
                }
            }
        }
    }
    SetupCameraObject(track, active->data.value);
    mInTransition = false;
    if (active->pCustom->transitionIn != keScriptTransition_Cut && active->data.overlapInFrames) {
        mInTransition = true;
        if (active->pCustom->transitionIn >= keScriptTransition_CrossFade) {
            cScriptObjTransition*& transition = mpTransitionObject;
            if (!transition) {
                mInTransition = false;
                return;
            }
            int playerID = cScriptDatabaseObject::GetDatabaseObject()->GetPlayerIDByEntity(this);
            transition->SetTransition(playerID,
                                              static_cast<eScriptTransition>(active->pCustom->transitionIn),
                                              currFrame - active->data.scriptStartFrame,
                                              active->data.overlapInFrames, 0.0f, 0.0f);
        } else if (active->pCustom->transitionIn > keScriptTransition_CameraBlend) {
            cScriptObjTransition*& transition = mpTransitionObject;
            if (!transition) {
                mInTransition = false;
                return;
            }
            int playerID = cScriptDatabaseObject::GetDatabaseObject()->GetPlayerIDByEntity(this);
            transition->SetTransition(playerID,
                                              static_cast<eScriptTransition>(active->pCustom->transitionIn),
                                              active->pCustom->transitionColour,
                                              currFrame - active->data.scriptStartFrame,
                                              active->pCustom->transitionOutFrames, active->data.overlapInFrames,
                                              active->pCustom->transitionHoldFrames);
        }
    }
}
#endif

