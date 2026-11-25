#ifndef CAMERA_CAMERACONTROLLER_H
#define CAMERA_CAMERACONTROLLER_H

#include "common.h"
#include "camera/cameratarget.h"

class cCamera;

// Base of the camera controllers. Only the members used by decompiled code are declared.
class cCameraController {
public:
    virtual ~cCameraController();
    virtual void update();
    virtual void snap(int);
    virtual void snapCurrent();

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ cCamera* Camera;
    /* 0x14 */ // vtable pointer
};

// Controller for the chase camera.
class cChaseCameraController : public cCameraController {
public:
    cRiderCameraTarget* getTarget() { return Target; }

    /* 0x18 */ char Unknown18[8];
    /* 0x20 */ cRiderCameraTarget* Target;
};

#endif /* CAMERA_CAMERACONTROLLER_H */
