#include "common.h"
#include "bx/memman.h"
#include "visualfx/splashfx.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/cameracontroller", __17cCameraControllerP7cCamera);
#ifdef SKIP_ASM
cCameraController::cCameraController(cCamera* camera)
{
    AlgorithmList = new ("Algorithm List", 0x20000000, 0) cCameraAlgoList;
    Camera = camera;
    Input = 0;
    Type = CAMERA_CONTROLLER_GENERIC;
    BlendType = CAMERA_BLEND_NORMAL;
}
#endif

INCLUDE_ASM("camera/cameracontroller", _$_17cCameraController);
#ifdef SKIP_ASM
cCameraController::~cCameraController()
{
    delete AlgorithmList;
}
#endif

INCLUDE_ASM("camera/cameracontroller", snap__17cCameraControlleri);
#ifdef SKIP_ASM
// Snaps every algorithm in the list, then the camera's result.
void cCameraController::snap(int viewIndex)
{
    for (cCameraAlgoListNode* node = getAlgorithmList()->begin(); node; node = node->getNext()) {
        node->getAlgorithm()->snap(viewIndex);
    }
    Camera->snapResultAlgorithm();
    cSplashManager::CameraSnapped(Camera);
}
#endif

INCLUDE_ASM("camera/cameracontroller", snapCurrent__17cCameraController);
#ifdef SKIP_ASM
// Snaps every algorithm in the list, then the camera's result.
void cCameraController::snapCurrent()
{
    for (cCameraAlgoListNode* node = getAlgorithmList()->begin(); node; node = node->getNext()) {
        node->getAlgorithm()->snapCurrent();
    }
    Camera->snapResultAlgorithm();
    cSplashManager::CameraSnapped(Camera);
}
#endif

INCLUDE_ASM("camera/cameracontroller", clearAlgorithms__17cCameraController);
#ifdef SKIP_ASM
void cCameraController::clearAlgorithms()
{
    AlgorithmList->removeAll();
}
#endif

INCLUDE_ASM("camera/cameracontroller", __23cManualCameraControllerP7cCamera);
#ifdef SKIP_ASM
cManualCameraController::cManualCameraController(cCamera* camera)
    : cCameraController(camera)
{
    Type = CAMERA_CONTROLLER_MANUAL;
    ManualAlgo = new ("Manual Cam Algo", 0x20000000, 0) cManualCameraAlgorithm;
    EditorAlgo = new ("Editor Cam Algo", 0x20000000, 0) cEditorCameraAlgorithm;
    setCurrentAlgorithmType(CAMERA_ALGORITHM_MANUAL);
}
#endif

INCLUDE_ASM("camera/cameracontroller", _$_23cManualCameraController);
#ifdef SKIP_ASM
cManualCameraController::~cManualCameraController()
{
    delete ManualAlgo;
    delete EditorAlgo;
}
#endif

INCLUDE_ASM("camera/cameracontroller", snap__23cManualCameraControlleri);
#ifdef SKIP_ASM
void cManualCameraController::snap(int viewIndex)
{
    cCameraController::snap(viewIndex);
    ManualAlgo->snap(viewIndex);
}
#endif

INCLUDE_ASM("camera/cameracontroller", snapCurrent__23cManualCameraController);
#ifdef SKIP_ASM
void cManualCameraController::snapCurrent()
{
    cCameraController::snapCurrent();
    ManualAlgo->snapCurrent();
}
#endif

INCLUDE_ASM("camera/cameracontroller", addAlgorithm__23cManualCameraControllerP16cCameraAlgorithmb);
#ifdef SKIP_ASM
// Replaces whatever is running with this algorithm, fully blended in.
void cManualCameraController::addAlgorithm(cCameraAlgorithm* algorithm, bool replace)
{
    clearAlgorithms();
    AlgorithmList->insert(algorithm, 1.0f, replace);
}
#endif

INCLUDE_ASM("camera/cameracontroller", setCurrentAlgorithmType__23cManualCameraController12eCamAlgoType);
#ifdef SKIP_ASM
// Switches to the editor or the manual algorithm; other types are ignored.
void cManualCameraController::setCurrentAlgorithmType(eCamAlgoType type)
{
    switch (type) {
    case CAMERA_ALGORITHM_EDITOR:
        addAlgorithm(EditorAlgo, false);
        break;
    case CAMERA_ALGORITHM_MANUAL:
        addAlgorithm(ManualAlgo, false);
        break;
    }
}
#endif

INCLUDE_ASM("camera/cameracontroller", getCurrentAlgorithmType__23cManualCameraController);
#ifdef SKIP_ASM
// The type of the algorithm at the head of the list.
eCamAlgoType cManualCameraController::getCurrentAlgorithmType()
{
    return AlgorithmList->begin()->getAlgorithm()->getType();
}
#endif

INCLUDE_ASM("camera/cameracontroller", update__23cManualCameraController);
#ifdef SKIP_ASM
void cManualCameraController::update()
{
    getAlgorithmList()->begin()->getAlgorithm()->update();
}
#endif

INCLUDE_ASM("camera/cameracontroller", shouldDoExtraGroundTest__22cChaseCameraController);
#ifdef SKIP_ASM
bool cChaseCameraController::shouldDoExtraGroundTest()
{
    return CamSwitchRecord.IsInReplay
        && CamSwitchRecord.LatestReplayType != CAMERA_ALGORITHM_WEBCAM
        && CamSwitchRecord.LatestReplayType != CAMERA_ALGORITHM_CHASE_DEFAULT_2;
}
#endif

INCLUDE_ASM("camera/cameracontroller", createChaseAlgorithmCut__22cChaseCameraController12eCamAlgoTypeP9cCTAction);
#ifdef SKIP_ASM
void cChaseCameraController::createChaseAlgorithmCut(eCamAlgoType type, cCTAction* action)
{
    createChaseAlgorithmBlend(type, action, 1.0f);
}
#endif

INCLUDE_ASM("camera/cameracontroller", createChaseAlgorithmBlend__22cChaseCameraController12eCamAlgoTypeP9cCTActionf);

