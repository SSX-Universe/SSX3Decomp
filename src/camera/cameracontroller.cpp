#include "common.h"
#include "bx/memman.h"
#include "visualfx/splashfx.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "camera/cameraalgorithms.h"
#include "camera/race/fromfrontchasealgo.h"
#include "camera/race/allspinchasealgo.h"
#include "camera/race/directionchasealgo.h"
#include "camera/race/idlechasealgo.h"
#include "camera/race/lazychasealgo.h"
#include "camera/race/lookbackchasealgo.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggeractions.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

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
void cCameraController::snap(int subjectID)
{
    for (cCameraAlgoListNode* node = getAlgorithmList()->begin(); node; node = node->getNext()) {
        node->getAlgorithm()->snap(subjectID);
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
void cManualCameraController::snap(int subjectID)
{
    cCameraController::snap(subjectID);
    ManualAlgo->snap(subjectID);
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
void cManualCameraController::addAlgorithm(cCameraAlgorithm* algo, bool deleteAlgorithmOnDestruction)
{
    clearAlgorithms();
    AlgorithmList->insert(algo, 1.0f, deleteAlgorithmOnDestruction);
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

INCLUDE_RODATA("camera/cameracontroller", D_0045B220);

INCLUDE_RODATA("camera/cameracontroller", D_0045B230);

INCLUDE_RODATA("camera/cameracontroller", D_0045B240);

INCLUDE_RODATA("camera/cameracontroller", D_0045B250);

INCLUDE_RODATA("camera/cameracontroller", D_0045B278);

INCLUDE_RODATA("camera/cameracontroller", D_0045B298);

INCLUDE_RODATA("camera/cameracontroller", D_0045B2B0);

INCLUDE_RODATA("camera/cameracontroller", D_0045B2D8);

INCLUDE_RODATA("camera/cameracontroller", D_0045B300);

INCLUDE_RODATA("camera/cameracontroller", D_0045B328);

INCLUDE_RODATA("camera/cameracontroller", D_0045B348);

INCLUDE_RODATA("camera/cameracontroller", D_0045B370);

INCLUDE_RODATA("camera/cameracontroller", D_0045B390);

INCLUDE_RODATA("camera/cameracontroller", D_0045B3B0);

INCLUDE_RODATA("camera/cameracontroller", D_0045B3D0);

INCLUDE_RODATA("camera/cameracontroller", D_0045B3F8);

INCLUDE_RODATA("camera/cameracontroller", D_0045B420);

INCLUDE_RODATA("camera/cameracontroller", D_0045B448);

INCLUDE_RODATA("camera/cameracontroller", D_0045B470);

INCLUDE_RODATA("camera/cameracontroller", D_0045B498);

INCLUDE_RODATA("camera/cameracontroller", D_0045B4C0);

INCLUDE_RODATA("camera/cameracontroller", D_0045B4E8);

INCLUDE_RODATA("camera/cameracontroller", D_0045B510);

INCLUDE_RODATA("camera/cameracontroller", D_0045B538);

INCLUDE_RODATA("camera/cameracontroller", D_0045B558);

INCLUDE_RODATA("camera/cameracontroller", D_0045B578);

INCLUDE_RODATA("camera/cameracontroller", D_0045B598);

INCLUDE_ASM("camera/cameracontroller", createChaseAlgorithmBlend__22cChaseCameraController12eCamAlgoTypeP9cCTActionf);
#ifdef SKIP_ASM
// Makes the chase algorithm for a camera type, adds it with the blend time (no blend in a replay) and snaps it.
// The cases are in the retail block order.
void cChaseCameraController::createChaseAlgorithmBlend(eCamAlgoType type, cCTAction* action, float blendRate)
{
    cChaseAlgorithm* algorithm = 0;
    if (CamSwitchRecord.IsInReplay) {
        blendRate = 1.0f;
    }
    switch (type) {
    case CAMERA_ALGORITHM_TRIGGER_BOUNDED: {
        if (!SSXApp->getGame()->getReplay()->isPlayback()) {
            cCTBoundObj* bound = static_cast<cCTActionBoundedCam*>(action)->BoundObj;
            if (bound->Type == eCTBoundObjLine) {
                cCTBoundObjLine* line = static_cast<cCTBoundObjLine*>(bound);
                algorithm = new ("SUPERPIPE Chase Camera Algorithm", 0x20000000, 0)
                    cSUPERPIPEChaseAlgorithm(line->worldPoint1(), line->worldPoint2());
                break;
            }
        }
        cBoundedAlgorithm* bounded = new ("Bounded Camera Algorithm", 0x20000000, 0) cBoundedAlgorithm;
        algorithm = bounded;
        bounded->setBoundAction(static_cast<cCTActionBoundedCam*>(action));
        break;
    }
    case CAMERA_ALGORITHM_TRIGGER_SPLINE: {
        cCTActionSpline* splineAction = static_cast<cCTActionSpline*>(action);
        cCTSpline* spline = splineAction->Spline;
        algorithm = new ("Spline Camera Algorithm", 0x20000000, 0)
            cSplineCamAlgorithm(spline->worldPoint(0), spline->worldPoint(1), spline->worldPoint(2),
                                spline->worldPoint(3), splineAction->Time, splineAction->LeadDistance,
                                splineAction->HeightOffset, splineAction->FieldOfView);
        break;
    }
    case CAMERA_ALGORITHM_CHASE_IDLE:
        algorithm = new ("Idle Chase Camera Algorithm", 0x20000000, 0) cIdleChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_MID_RIGHT:
        algorithm = new ("Mid Right Chase Camera Algorithm", 0x20000000, 0) cMidRightChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_MID_LEFT:
        algorithm = new ("Mid Left Chase Camera Algorithm", 0x20000000, 0) cMidLeftChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_MANUAL:
        algorithm = new ("Manual Chase Camera Algorithm", 0x20000000, 0) cManualChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_LAZY:
        algorithm = new ("Lazy Chase Camera Algorithm", 0x20000000, 0) cLazyChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_N:
        algorithm = new ("Direction N Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_N);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_NW:
        algorithm = new ("Direction NW Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_NW);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_W:
        algorithm = new ("Direction W Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_W);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_SW:
        algorithm = new ("Direction SW Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_SW);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_S:
        algorithm = new ("Direction S Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_S);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_SE:
        algorithm = new ("Direction SE Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_SE);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_E:
        algorithm = new ("Direction E Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_E);
        break;
    case CAMERA_ALGORITHM_CHASE_DIRECTION_NE:
        algorithm = new ("Direction NE Chase Camera Algorithm", 0x20000000, 0)
            cDirectionChaseAlgorithm(cDirectionChaseAlgorithm::DIR_NE);
        break;
    case CAMERA_ALGORITHM_CHASE_LOOKBACK:
        algorithm = new ("Look Back Chase Camera Algorithm", 0x20000000, 0) cLookBackChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_MATRIX:
        algorithm = new ("Matrix Chase Camera Algorithm", 0x20000000, 0) cMatrixChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT_LEFT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_LEFT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_REAR_LEFT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_REAR:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_REAR_RIGHT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_RIGHT:
    case CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT_RIGHT:
    {
        float angle = (float)(type - CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT) * (EA::Math::kPi / 4.0f);
        algorithm = new ("Relative Chase Camera Algorithm", 0x20000000, 0) cRelativeChaseAlgorithm(angle);
        algorithm->AlgorithmType = type;
        break;
    }
    case CAMERA_ALGORITHM_CHASE_NEAR:
    case CAMERA_ALGORITHM_CHASE_DEFAULT_2:
        algorithm = new ("DEFAULT_2 Chase Camera Algorithm", 0x20000000, 0) cDEFAULT_2ChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_FAR:
    case CAMERA_ALGORITHM_CHASE_DEFAULT_4:
        algorithm = new ("DEFAULT_4 Chase Camera Algorithm", 0x20000000, 0) cDEFAULT_4ChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_MID:
    case CAMERA_ALGORITHM_CHASE_FIRST_PERSON:
    case CAMERA_ALGORITHM_CHASE_HALFPIPE:
    case CAMERA_ALGORITHM_CHASE_TIGHT:
    case CAMERA_ALGORITHM_CHASE_SLOPE_STYLE:
    case CAMERA_ALGORITHM_CHASE_TRICKY:
    case CAMERA_ALGORITHM_CHASE_MID_FOV:
    case CAMERA_ALGORITHM_CHASE_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_VERY_FAR:
    case CAMERA_ALGORITHM_CHASE_BOOT_LEFT:
    case CAMERA_ALGORITHM_CHASE_BOOT_RIGHT:
    case CAMERA_ALGORITHM_CHASE_PAUL_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_LARRY_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_DYNAMIC_LARRY_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_DYNAMIC_PAUL_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_DYNAMIC_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_HIGH_STUBBORN:
    case CAMERA_ALGORITHM_CHASE_ARA1:
    case CAMERA_ALGORITHM_CHASE_ASS1:
    case CAMERA_ALGORITHM_CHASE_ABA1:
    case CAMERA_ALGORITHM_CHASE_ABC1:
    case CAMERA_ALGORITHM_CHASE_BRA2:
    case CAMERA_ALGORITHM_CHASE_BHP1:
    case CAMERA_ALGORITHM_CHASE_CRA3:
    case CAMERA_ALGORITHM_CHASE_CHP2:
    case CAMERA_ALGORITHM_CHASE_CBA2:
    case CAMERA_ALGORITHM_CHASE_DRA4:
    case CAMERA_ALGORITHM_CHASE_DBC2:
    case CAMERA_ALGORITHM_CHASE_DSS2:
    case CAMERA_ALGORITHM_CHASE_ERA5:
    case CAMERA_ALGORITHM_CHASE_ESS3:
    case CAMERA_ALGORITHM_CHASE_EBA3:
    case CAMERA_ALGORITHM_CHASE_EHP3:
    case CAMERA_ALGORITHM_CHASE_EBC3:
    case CAMERA_ALGORITHM_CHASE_DEFAULT_1:
    case CAMERA_ALGORITHM_CHASE_DEFAULT_3:
    case CAMERA_ALGORITHM_CHASE_DEFAULT_5:
    case CAMERA_ALGORITHM_CHASE_SAFE_LOW:
    case CAMERA_ALGORITHM_CHASE_SAFE_HIGH:
    case CAMERA_ALGORITHM_CHASE_REPLAY:
        algorithm = new ("DEFAULT_3 Chase Camera Algorithm", 0x20000000, 0) cDEFAULT_3ChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_SPOKE:
        algorithm = new ("SPOKE Chase Camera Algorithm", 0x20000000, 0) cSPOKEChaseAlgorithm;
        break;
    case CAMERA_ALGORITHM_CHASE_SUPERPIPE:
        algorithm = 0;
        break;
    case CAMERA_ALGORITHM_CHASE_POST_RACE_1:
        algorithm = new ("POST_RACE_1 Chase Camera Algorithm", 0x20000000, 0) cPOST_RACE_1ChaseAlgorithm(Target);
        break;
    case CAMERA_ALGORITHM_REPLAY_FRONT_RIGHT:
        algorithm = new ("Relative Chase Camera Algorithm", 0x20000000, 0)
            cRelativeChaseAlgorithm(-EA::Math::kPi / 8.0f);
        algorithm->AlgorithmType = type;
        break;
    case CAMERA_ALGORITHM_REPLAY_FRONT_LEFT:
        algorithm = new ("Relative Chase Camera Algorithm", 0x20000000, 0)
            cRelativeChaseAlgorithm(EA::Math::kPi / 8.0f);
        algorithm->AlgorithmType = type;
        break;
    case CAMERA_ALGORITHM_REPLAY_REAR_RIGHT:
        algorithm = new ("Relative Chase Camera Algorithm", 0x20000000, 0)
            cRelativeChaseAlgorithm(-3.0f * EA::Math::kPi / 4.0f);
        algorithm->AlgorithmType = type;
        break;
    case CAMERA_ALGORITHM_REPLAY_REAR_LEFT:
        algorithm = new ("Relative Chase Camera Algorithm", 0x20000000, 0)
            cRelativeChaseAlgorithm(3.0f * EA::Math::kPi / 4.0f);
        algorithm->AlgorithmType = type;
        break;
    }
    algorithm->setTarget(Target);
    addAlgorithm(algorithm, blendRate);
    algorithm->snapCurrent();
}
#endif

