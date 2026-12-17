#ifndef SCRIPTER_SCRIPTOBJCAM_H
#define SCRIPTER_SCRIPTOBJCAM_H
#pragma interface

#include "common.h"
#include "scripter/scriptobj.h"
#include "vector.h"

class cScriptObjCameraManager;
class cCameraAlgorithm;
class cScriptEntityCamera;

// The script object for a scripted camera; pausing or resuming it pauses or resumes the camera manager's
// script. Only the members used by decompiled code are declared.
class cScriptObjCamera : public cScriptObject {
public:
    cScriptObjCamera(int objType);
    void PauseObjScript();
    void ResumeObjScript();
    virtual void OnStartObjectUse(int playerID);
    virtual void OnEndObjectUse(int playerID);
    virtual cScriptEntity* GetScriptEntity(int index);
    virtual int GetNumScriptEntities();
    void CalculateBaseTransform(cScriptEntityCamera* pCameraEntity);
    // Takes a camera entity into use, or (with 0) lets the current one go.
    void SetCameraEntity(cScriptEntityCamera* pCameraEntity);
    void SetCameraManager(cScriptObjCameraManager* pManager);
    void SetCameraWeight(float weight);
    bool IsInUseByPlayer(int playerID);

    cCameraAlgorithm* GetCameraAlgorithm() const { return mpCameraAlgorithm; }
    int GetViewIndex() const { return mViewIndex; }
    cScriptObjCameraManager* GetCameraManager() { return mpCameraManager; } // named after SetCameraManager
    void SetCameraAlgorithm(cCameraAlgorithm* algorithm) { mpCameraAlgorithm = algorithm; }
    cScriptEntityCamera* GetCameraEntity() { return mpCameraEntity; }
    float GetCameraWeight() const { return mWeight; }
    t4Matrix* GetBaseTransform() { return &mBaseTransform; }
    float GetBaseRotX() { return mBaseRotX; }
    float GetBaseRotY() { return mBaseRotY; }
    float GetBaseRotZ() { return mBaseRotZ; }

    /* 0x10 */ cScriptObjCameraManager* mpCameraManager;
    /* 0x14 */ cScriptEntityCamera* mpCameraEntity;
    /* 0x18 */ float mWeight;
    /* 0x1C */ cCameraAlgorithm* mpCameraAlgorithm;
    /* 0x20 */ int mPlayerID;
    /* 0x30 */ t4Matrix mBaseTransform;
    /* 0x70 */ float mBaseRotX;
    /* 0x74 */ float mBaseRotY;
    /* 0x78 */ float mBaseRotZ;
    /* 0x7C */ int mViewIndex;
};


// Out-of-line copies in inline/scriptobjcam_284A28 (#pragma implementation).

inline int cScriptObjCamera::GetNumScriptEntities()
{
    return 0;
}

inline cScriptEntity* cScriptObjCamera::GetScriptEntity(int index)
{
    return 0;
}

#endif /* SCRIPTER_SCRIPTOBJCAM_H */
