#include "common.h"
#include "camera/cameracontroller.h"

INCLUDE_ASM("camera/cameracontroller", __17cCameraControllerP7cCamera);

INCLUDE_ASM("camera/cameracontroller", func_0015CC10);

INCLUDE_ASM("camera/cameracontroller", func_0015CC70);

INCLUDE_ASM("camera/cameracontroller", func_0015CCF0);

INCLUDE_ASM("camera/cameracontroller", func_0015CD60);

INCLUDE_ASM("camera/cameracontroller", cManualCameraController_cManualCameraController);

INCLUDE_ASM("camera/cameracontroller", func_0015CE10);

INCLUDE_ASM("camera/cameracontroller", func_0015CE98);

INCLUDE_ASM("camera/cameracontroller", func_0015CEE8);

INCLUDE_ASM("camera/cameracontroller", addAlgorithm__23cManualCameraControllerP16cCameraAlgorithmb);

INCLUDE_ASM("camera/cameracontroller", setCurrentAlgorithmType__23cManualCameraController12eCamAlgoType);

INCLUDE_ASM("camera/cameracontroller", func_0015CFD0);

INCLUDE_ASM("camera/cameracontroller", func_0015CFE8);

INCLUDE_ASM("camera/cameracontroller", func_0015D020);

INCLUDE_ASM("camera/cameracontroller", createChaseAlgorithmCut__22cChaseCameraController12eCamAlgoTypeP9cCTAction);
#ifdef SKIP_ASM
void cChaseCameraController::createChaseAlgorithmCut(eCamAlgoType type, cCTAction* action)
{
    createChaseAlgorithmBlend(type, action, 1.0f);
}
#endif

INCLUDE_ASM("camera/cameracontroller", createChaseAlgorithmBlend__22cChaseCameraController12eCamAlgoTypeP9cCTActionf);

