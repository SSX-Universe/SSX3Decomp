#ifdef SKIP_ASM
// The unit that holds the out-of-line copies of these headers' inlines.
#pragma implementation "cameracontroller.h"
#pragma implementation "camera.h"
#pragma implementation "cameratarget.h"
#endif

#include "common.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "camera/cameraalgorithms.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "eamath.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("camera/script/scriptcontroller", func_00167DE8);

INCLUDE_ASM("camera/script/scriptcontroller", snap__21cBasicCameraAlgorithmi);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::snap(int viewIndex)
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snapCurrent__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::snapCurrent()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::update()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getDefaultView__16cCameraAlgorithm);
#ifdef SKIP_ASM
float cCameraAlgorithm::getDefaultView()
{
    return EA::Math::kPi * 0.25f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getTargetPos__16cCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cCameraAlgorithm::getTargetPos()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRaceCamFinalPhaseData__21cBasicCameraAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", doRaceCamFinalPhase__21cBasicCameraAlgorithmb);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::doRaceCamFinalPhase(bool finalPhase)
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", updateAlgorithm__16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cCameraAlgorithm::updateAlgorithm(bool ignoreCollisions)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", notifyMoveZ__16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cCameraAlgorithm::notifyMoveZ(bool moveZ)
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", shouldSnapOnUpdate__16cCameraAlgorithm);
#ifdef SKIP_ASM
bool cCameraAlgorithm::shouldSnapOnUpdate()
{
    return false;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
cBasicCameraAlgorithm::~cBasicCameraAlgorithm() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setPosition__21cBasicCameraAlgorithmRC8t4Vector);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setPosition(const t4Vector& position)
{
    Position = position;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setPitch__21cBasicCameraAlgorithmf);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setPitch(float pitch)
{
    Pitch = pitch;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setHeading__21cBasicCameraAlgorithmf);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setHeading(float heading)
{
    Heading = heading;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPosition__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cBasicCameraAlgorithm::getPosition()
{
    return Position;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPitch__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
float cBasicCameraAlgorithm::getPitch()
{
    return Pitch;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getHeading__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
float cBasicCameraAlgorithm::getHeading()
{
    return Heading;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_22cManualCameraAlgorithm);

INCLUDE_ASM("camera/script/scriptcontroller", _$_22cEditorCameraAlgorithm);

INCLUDE_ASM("camera/script/scriptcontroller", _$_15cChaseAlgorithm);

INCLUDE_ASM("camera/script/scriptcontroller", getTargetPos__15cChaseAlgorithm);
#ifdef SKIP_ASM
t4Vector cChaseAlgorithm::getTargetPos()
{
    return CamTargetPos;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", shouldSnapOnUpdate__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
bool cLookAtChaseAlgorithm::shouldSnapOnUpdate()
{
    return DoSnap;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FB8__Fv);
#ifdef SKIP_ASM
void func_00167FB8() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setAlgorithmType__16cCameraAlgorithm12eCamAlgoType);
#ifdef SKIP_ASM
void cCameraAlgorithm::setAlgorithmType(eCamAlgoType type)
{
    AlgorithmType = type;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getAlgorithmType__16cCameraAlgorithm);
#ifdef SKIP_ASM
eCamAlgoType cCameraAlgorithm::getAlgorithmType()
{
    return AlgorithmType;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getType__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getBlendType__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getAlgorithmList__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getLatestAlgoType__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getTarget__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FF8__Fv);
#ifdef SKIP_ASM
void func_00167FF8() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168000__Fv);
#ifdef SKIP_ASM
void func_00168000() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168008__Fv);
#ifdef SKIP_ASM
void func_00168008() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168010__Fv);
#ifdef SKIP_ASM
void func_00168010() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPreferredChaseAlgorithm__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getManualAlgo__23cManualCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getEditorAlgo__23cManualCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_13cSimpleCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__13cSimpleCamera);
#ifdef SKIP_ASM
void cSimpleCamera::update()
{
    updateCamMat();
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getFOV__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getFOV()
{
    return View;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getNear__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getNear()
{
    return Near;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getFar__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getFar()
{
    return Far;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getCamMat__13cSimpleCamera);
#ifdef SKIP_ASM
const t4Matrix& cSimpleCamera::getCamMat()
{
    return CamMat;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPosition__13cSimpleCamera);
#ifdef SKIP_ASM
const t4Vector& cSimpleCamera::getPosition()
{
    return Pose.P;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPose__13cSimpleCamera);
#ifdef SKIP_ASM
const tPose& cSimpleCamera::getPose()
{
    return Pose;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getDirection__13cSimpleCamera);
#ifdef SKIP_ASM
t4Vector& cSimpleCamera::getDirection()
{
    return Direction;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setPosition__13cSimpleCameraRC8t4Vector);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setOrientation__13cSimpleCameraRC8t4Vector);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setPose__13cSimpleCameraRC5tPose);
#ifdef SKIP_ASM
void cSimpleCamera::setPose(const tPose& pose)
{
    Pose = pose;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setFOV__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setFOV(float view)
{
    View = view;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setMaxFar__13cSimpleCameraf);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setMinNear__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setMinNear(float nearPlane)
{
    MinNear = nearPlane;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setMaxFOV__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setMaxFOV(float maxView)
{
    MaxView = maxView;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getCurrentController__7cCamera);
#ifdef SKIP_ASM
cCameraController* cCamera::getCurrentController()
{
    return Controller;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getManualController__7cCamera);
#ifdef SKIP_ASM
cManualCameraController* cCamera::getManualController()
{
    return ManualController;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getChaseController__7cCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getScriptController__7cCamera);
#ifdef SKIP_ASM
cScriptCameraController* cCamera::getScriptController()
{
    return ScriptController;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", isStreamReady__7cCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getStreamFocusID__7cCamera);
#ifdef SKIP_ASM
int cCamera::getStreamFocusID()
{
    return StreamFocusID;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setRider__18cRiderCameraTargetP6cRider);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRider__18cRiderCameraTarget);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/script/scriptcontroller", verify__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// Snaps the camera behind and above its rider when it is too close to the target or far off.
// 97.78%: only the t4Vector::ZAxis address set-up differs (see docs/problematic_functions.md).
void cLookAtChaseAlgorithm::verify()
{
    float minDistance = 20.0f;
    t4Vector delta = CamTargetPos - Position;
    float distance = ~delta;
    if (distance < minDistance || distance > 1.0e20f) {
        t4Vector front = Target->getRider()->getFront();
        t4Vector targetPos = Target->getPosition();
        int one = 1;
        float liftHeight = 50.0f;
        t4Vector position = targetPos - front * 200.0f + t4Vector::ZAxis * liftHeight;
        Position = position;
        CamTargetPos = targetPos;
        DoSnap = one;
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168298);

INCLUDE_ASM("camera/script/scriptcontroller", __19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
cLazyChaseAlgorithm::cLazyChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LAZY;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
cLazyChaseAlgorithm::~cLazyChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRestDrop__19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
float cLazyChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRaceCamFinalPhaseData__19cLazyChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cLazyChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
// The eye trails the target on a loose leash: it eases toward a point a fixed distance back, faster the farther off it is.
// 94.52%: the t4Vector::ZAxis address set-up and the order of two compares differ (see docs/problematic_functions.md).
void cLazyChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    CamTargetPos = setup.TPos + t4Vector::ZAxis * 2.3602667f;
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance > 0.0f) {
        float nearDistance = 188.07303f;
        offset *= 180.19183f / distance;
        t4Vector eye = CamTargetPos - offset;
        float blend;
        if (distance >= nearDistance) {
            if (distance <= 775.458f) {
                blend = (distance - nearDistance) / 587.385f;
            } else {
                blend = 1.0f;
            }
        } else {
            blend = 0.0f;
        }
        float keep = (1.0f - blend) * 0.9916904f + blend * 0.8601375f;
        Position = Position * keep + eye * (1.0f - keep);
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__19cLazyChaseAlgorithmi);
#ifdef SKIP_ASM
// 93.34%: the t4Vector::ZAxis address set-up and some register choices differ (see docs/problematic_functions.md).
void cLazyChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        Position = Target->getPosition() + t4Vector::ZAxis * 100.0f - Target->getFront() * 200.0f;
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::cLookBackChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LOOKBACK;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::~cLookBackChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRestDrop__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
float cLookBackChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRaceCamFinalPhaseData__23cLookBackChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
// Looks back at the rider, then slides the look-at point to the target's projection on the view line.
// 93.56%: only instruction order differs (see docs/problematic_functions.md).
void cLookBackChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 193.19983f, 0.0f, 76.68663f, 0.0f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 0.0f, 1.2432045f, 0.0f, 0.0f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.9927758f, 1.0f, 0.95f);
    updateCamTargetLate(setup, 0.72122616f, 0.0108226f, 0.22186217f, 0.54256654f, 0.9241908f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, 0.13458502f, 1.766399f);
    t4Vector look = CamTargetPos - Position;
    float length = ~look;
    look *= (length + 294.93588f) / length;
    t4Vector eye = Position + look;
    t4Vector toTarget = Target->getPosition() - eye;
    t4Vector targetPos = look * ((toTarget * look) / (look * look)) + eye;
    CamTargetPos = targetPos;
    Position = eye;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__23cLookBackChaseAlgorithmi);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
cMidRightChaseAlgorithm::cMidRightChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MID_RIGHT;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
cMidRightChaseAlgorithm::~cMidRightChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRestDrop__23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
float cMidRightChaseAlgorithm::getRestDrop()
{
    return 61.68796157836914f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRaceCamFinalPhaseData__23cMidRightChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.654887676239014f;
    data->PitchBlendingMaxAngleUp = 16.140756607055664f;
    data->PitchBlendingSmoothnessDown = 0.8425687551498413f;
    data->PitchBlendingSmoothnessUp = 0.9264262914657593f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 555.0844f, 11.549837f, 76.68663f, 307.05496f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 12.331472f, 84.090965f, 38.643223f, 93.62935f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.85670286f, 1.0f, 0.95f);
    updateHandplant(setup, 348.6411f, 66.33822f, 162.29973f, 2.0036807f, 0.0f, 0.98f, 0.96f, 0.45526078f);
    updateCamTargetLate(setup, -8.730511f, 64.151985f, 58.114906f, 5.9314246f, 0.9241908f);
    updateAirCam(setup, 1.8786271f, 2.494721f, 0.34134337f, 0.86729145f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 200.33115f, 0.9706982f);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, 0.98f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, -0.29444468f, 0.65218884f);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__23cMidRightChaseAlgorithmi);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
cMidLeftChaseAlgorithm::cMidLeftChaseAlgorithm()
{
    // Retail sets MID_RIGHT here too.
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MID_RIGHT;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
cMidLeftChaseAlgorithm::~cMidLeftChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRestDrop__22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
float cMidLeftChaseAlgorithm::getRestDrop()
{
    return 61.68796157836914f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getRaceCamFinalPhaseData__22cMidLeftChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.654887676239014f;
    data->PitchBlendingMaxAngleUp = 16.140756607055664f;
    data->PitchBlendingSmoothnessDown = 0.8425687551498413f;
    data->PitchBlendingSmoothnessUp = 0.9264262914657593f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 555.0844f, 11.549837f, 76.68663f, 307.05496f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 12.331472f, 84.090965f, 38.643223f, 93.62935f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.85670286f, 1.0f, 0.95f);
    updateHandplant(setup, 348.6411f, 66.33822f, 162.29973f, 2.0036807f, 0.0f, 0.98f, 0.96f, 0.45526078f);
    updateCamTargetLate(setup, -8.730511f, 64.151985f, 58.114906f, 5.9314246f, 0.9241908f);
    updateAirCam(setup, 1.8786271f, 2.494721f, 0.34134337f, 0.86729145f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 200.33115f, 0.9706982f);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, 0.98f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, 0.29444468f, 0.65218884f);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__22cMidLeftChaseAlgorithmi);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __23cScriptCameraControlleriP7cCamera);
#ifdef SKIP_ASM
cScriptCameraController::cScriptCameraController(int viewIndex, cCamera* camera)
    : cCameraController(camera)
{
    Type = CAMERA_CONTROLLER_SCRIPT;
    ScriptObj = new ("ScriptObjCamArray", 0, 0) cScriptObjCamera*[2];
    for (int i = 0; i < 2; i++) {
        ScriptObj[i] = new ("ScriptObjCam", 0, 0) cScriptObjCamera(viewIndex);
        ScriptObj[i]->InitScriptObject();
    }
    IsActive = false;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_23cScriptCameraController);
#ifdef SKIP_ASM
cScriptCameraController::~cScriptCameraController()
{
    for (int i = 0; i < 2; i++) {
        ScriptObj[i]->DeInitScriptObject();
        delete ScriptObj[i];
    }
    delete[] ScriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", addCamera__23cScriptCameraControllerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Makes the algorithm for the script camera's type of entity and adds it to the list.
void cScriptCameraController::addCamera(cScriptObjCamera* scriptCamera)
{
    cScriptAlgorithm* algorithm;
    switch (scriptCamera->GetCameraEntity()->GetPlayer()->GetType()) {
    case 0:
        algorithm = new ("Manual Script Camera Algo", 0x20000000, 0) cScriptManualAlgorithm;
        break;
    case 1:
        algorithm = new ("Target Script Camera Algo", 0x20000000, 0) cScriptPointAlgorithm;
        break;
    case 2:
        algorithm = new ("Subject Script Camera Algo", 0x20000000, 0) cScriptTargetAlgorithm;
        break;
    case 3:
        algorithm = new ("Algorithmic Script Camera Algo", 0x20000000, 0) cScriptRelativeAlgorithm;
        break;
    default:
        return;
    }
    algorithm->setScriptObj(scriptCamera);
    scriptCamera->SetCameraAlgorithm(algorithm);
    addAlgorithm(algorithm, true);
    IsActive = true;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", removeCamera__23cScriptCameraControllerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Takes the script camera's algorithm out of the list; the controller goes inactive when none are left.
void cScriptCameraController::removeCamera(cScriptObjCamera* scriptCamera)
{
    if (IsActive) {
        cCameraAlgoList* list = getAlgorithmList();
        for (cCameraAlgoListNode* node = list->begin(); node; node = node->getNext()) {
            cCameraAlgorithm* algorithm = scriptCamera->GetCameraAlgorithm();
            if (node->getAlgorithm() == algorithm) {
                list->remove(node);
                break;
            }
        }
        if (list->length() <= 0) {
            IsActive = false;
        }
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", addAlgorithm__23cScriptCameraControllerP16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cScriptCameraController::addAlgorithm(cCameraAlgorithm* algorithm, bool replace)
{
    getAlgorithmList()->insert(algorithm, 1.0f, replace);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__23cScriptCameraController);
#ifdef SKIP_ASM
// 3t^2 - 2t^3, held at 1.
static inline float smoothStep_0_to_1(const float t)
{
    float s = 3.0f * (t * t) - 2.0f * (t * t) * t;
    if (s > 1.0f) {
        s = 1.0f;
    }
    return s;
}

// Reads each scripted camera's weight and updates its algorithm.
void cScriptCameraController::update()
{
    for (cCameraAlgoListNode* node = getAlgorithmList()->begin(); node; node = node->getNext()) {
        node->Weight = static_cast<cScriptAlgorithm*>(node->getAlgorithm())->getScriptObj()->GetCameraWeight();
        node->SmoothWeight = smoothStep_0_to_1(node->Weight);
        node->getAlgorithm()->update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptAlgorithm::cScriptAlgorithm()
{
    ScriptObj = 0;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_GENERIC;
    Controller = SSXApp->getGame()->getGameView(0)->ScriptController;
    Target = t4Vector::Origin;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setScriptObj__16cScriptAlgorithmP16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptAlgorithm::setScriptObj(cScriptObjCamera* scriptCamera)
{
    ScriptObj = scriptCamera;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getScriptObj__16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptObjCamera* cScriptAlgorithm::getScriptObj()
{
    return ScriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __22cScriptManualAlgorithm);
#ifdef SKIP_ASM
cScriptManualAlgorithm::cScriptManualAlgorithm()
{
    Position = t4Vector::Origin;
    Heading = 0.0f;
    Pitch = 0.0f;
    Roll = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_MANUAL;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__22cScriptManualAlgorithmi);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snapCurrent__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::update()
{
    cScriptPlayerEntity* player = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraManual* header = GetSSXCameraManualHeader(player);
    const t4Matrix& base = ScriptObj->mBaseTransform;
    Near = header->nearPlane;
    Far = header->farPlane;
    GetSSXCameraManualFrame(player, &FrameInfo);
    View = deg2rad(FrameInfo.fov);
    Position = t4Vector(FrameInfo.posX, FrameInfo.posY, FrameInfo.posZ, 1.0f);
    Position = base * Position;
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;
    Target = base * t4Vector(FrameInfo.targetX, FrameInfo.targetY, FrameInfo.targetZ, 1.0f);

    t4Vector direction = Target - Position;
    Heading = EA::Math::fATan2(direction.y, direction.x);
    Pitch = EA::Math::fATan2(direction.z, ~t2Vector(direction));

    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPose__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
// The camera's matrix: the jittered position, then roll, pitch and heading.
tPose cScriptManualAlgorithm::getPose()
{
    t4Matrix transform;
    transform.setIdentity();
    transform.translate(Position + Jitterer.func_00160228(Heading, Pitch));
    transform.rotate(t4Vector::XAxis, Roll + Jitterer.func_001603F0());
    transform.rotate(t4Vector::YAxis, -Pitch);
    transform.rotate(t4Vector::ZAxis, Heading);
    return tPose(transform);
}
#endif
