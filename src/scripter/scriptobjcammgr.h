#ifndef SCRIPTER_SCRIPTOBJCAMMGR_H
#define SCRIPTER_SCRIPTOBJCAMMGR_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "scripter/scriptobj.h"
#include "scripter/scriptentity.h"
#include "ai/focusbox.h"

class cScriptObjCamera;
class cScriptObjTransition;
struct tSSXFrameCameraManager;

// Drives a view's script cameras. Only the members used by decompiled code are declared (PS2 offsets).
class cScriptObjCameraManager : public cScriptObject, public cScriptEntity {
public:
    cScriptObjCameraManager();
    virtual ~cScriptObjCameraManager();
    int GetViewIndex();
    virtual void OnStartObjectUse(int playerID);
    virtual void OnEndObjectUse(int playerID);
    virtual int GetNumScriptEntities();
    virtual cScriptEntity* GetScriptEntity(int index);
    bool AddCameraObject(cScriptObjCamera* pCameraObject);
    bool RemoveCameraObject(cScriptObjCamera* pCameraObject);
    void Update();
    // Attaches or (with 0) detaches the transition object; false when one is already attached.
    bool SetTransitionObject(cScriptObjTransition* pTransitionObject);
    bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    void SetViewIndex(int viewIndex);
    void SetupCameraObject(int cameraIndex, int cameraSubType);
    void ResetScriptManagementVars();
    virtual void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits);
    virtual void OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float currFrame, float frameDelta,
                               int eventBits);
    void DoCameraTransition(tSSXFrameCameraManager* pFrameInfo, float currFrame);
    cScriptObjCamera* GetCameraObjectByTrack(int track);

    /* 0x01C */ cScriptEntityCamera mEntityCameras[9];
    /* 0x0D0 */ cScriptObjCamera* mpCameraObjects[2];
    /* 0x0D8 */ cScriptObjTransition* mpTransitionObject;
    /* 0x0DC */ int mAttachedCameraObject[2];
    /* 0x0E4 */ int mMainCameraIndex;
    /* 0x0E8 */ bool mInTransition;
    /* 0x0EC */ bool mCutOnBeat;
    /* 0x0F0 */ bool mBeatOccurred;
    /* 0x0F4 */ float mLastBeatTimeLeft;
    /* 0x0F8 */ int mViewIndex;
    /* 0x100 */ cFocusBox mFocusBox; // the position the cameras look at
    /* 0x110 */ bool mUseFocusBox;
};


// Out-of-line copies in inline/scriptobjcammgr_2848A0 (#pragma implementation).

inline cScriptObjCameraManager::~cScriptObjCameraManager() {}

inline int cScriptObjCameraManager::GetViewIndex()
{
    return mViewIndex;
}

#endif /* SCRIPTER_SCRIPTOBJCAMMGR_H */
