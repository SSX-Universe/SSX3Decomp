#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

#include "common.h"

class cRider;
class cCameraController;
class cManualCameraController;
class cChaseCameraController;
class cScriptCameraController;

enum eCamControllerType {
    CAMERA_CONTROLLER_GENERIC = 0,
    CAMERA_CONTROLLER_MANUAL = 1,
    CAMERA_CONTROLLER_CHASE = 2,
    CAMERA_CONTROLLER_SCRIPT = 3,
    NUM_CAMERA_CONTROLLERS = 4,
};

// A view's camera. Same offsets as the PSP build so far. Only the members used by decompiled code are
// declared.
class cCamera {
public:
    void setCurrentController(eCamControllerType type);
    static void resetChaseControllerSwitches();
    void update();
    void updateCamMat();
    void switchChaseControllerTargetRider(cRider* rider);

    /* 0x00 */ char Unknown00[0xA0];
    /* 0xA0 */ cCameraController* Controller;
    /* 0xA4 */ cManualCameraController* ManualController;
    /* 0xA8 */ cChaseCameraController* ChaseController;
    /* 0xAC */ cScriptCameraController* ScriptController;
};

#endif /* CAMERA_CAMERA_H */
