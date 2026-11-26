#ifndef SCRIPTER_SCRIPTOBJCAM_H
#define SCRIPTER_SCRIPTOBJCAM_H

#include "common.h"
#include "scripter/scriptobj.h"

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
    void SetCameraManager(cScriptObjCameraManager* manager);
    void SetCameraWeight(float weight);
    bool IsInUseByPlayer(int playerID);

    cCameraAlgorithm* GetCameraAlgorithm() const { return mpCameraAlgorithm; }

    /* 0x10 */ cScriptObjCameraManager* mpCameraManager;
    /* 0x14 */ cScriptEntityCamera* mpCameraEntity;
    /* 0x18 */ float mWeight;
    /* 0x1C */ cCameraAlgorithm* mpCameraAlgorithm;
};

// The script object that runs the camera scripts.
class cScriptObjCameraManager : public cScriptObject {
public:
    cScriptObjCameraManager();
};

#endif /* SCRIPTER_SCRIPTOBJCAM_H */
