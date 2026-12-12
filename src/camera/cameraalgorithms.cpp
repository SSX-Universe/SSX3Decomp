#include "common.h"
#include "camera/cameraalgorithms.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "input/input.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "confman/cmcamera.h"

// .sdata
float sManualCamHeading = 0.0f;
float sManualCamPitch = 0.0f;
float sManualCamDistance = 220.0f;
int splineReady = 0;           // racealgorithms' air spline, built once
int halfpipeSplineReady = 0;   // and its halfpipe spline

INCLUDE_ASM("camera/cameraalgorithms", __21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
cBasicCameraAlgorithm::cBasicCameraAlgorithm()
{
    Pitch = 0.0f;
    Heading = 0.0f;
    Position = t4Vector::Origin;
    AlgorithmType = CAMERA_ALGORITHM_BASIC;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getPose__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
tPose cBasicCameraAlgorithm::getPose()
{
    t4Matrix matrix = t4Matrix::Identity;
    matrix.translate(Position);
    matrix.rotate(t4Vector::YAxis, -Pitch);
    matrix.rotate(t4Vector::ZAxis, Heading);
    return tPose(matrix);
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __22cManualCameraAlgorithm);
#ifdef SKIP_ASM
cManualCameraAlgorithm::cManualCameraAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_MANUAL;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", snap__22cManualCameraAlgorithmi);
#ifdef SKIP_ASM
void cManualCameraAlgorithm::snap(int)
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__22cManualCameraAlgorithm);
#ifdef SKIP_ASM
// Flies the free camera from the viewing pad's camera axes: pitch is clamped to +-pi/2, the heading wraps into
// [0, 2pi), and boost scales the turn rates (at least 2x) and the move and strafe steps.
void cManualCameraAlgorithm::update()
{
    cInput* input = SSXApp->Game->ViewMan->PlayerCamera[0]->ManualController->Input;
    float boost = input->getValue(kIS_CameraBoost);
    float pitchRate = input->getValue(kIS_CameraPitch);
    float turnRate = input->getValue(kIS_CameraTurn);
    float move = input->getValue(kIS_CameraMove);
    float strafe = input->getValue(kIS_CameraStrafe);

    float turnBoost = boost >? 2.0f; // EA::Math::fMax does not match here
    float pitch = bracket(-(EA::Math::kPi / 2.0f),
                          Pitch + turnBoost * (pitchRate * (EA::Math::kPi / 5.0f)) * (1.0f / 60.0f), EA::Math::kPi / 2.0f);
    float heading = Heading + turnBoost * (turnRate * (EA::Math::kPi / 5.0f)) * (1.0f / 60.0f);
    heading -= EA::Math::fFloor(heading * (1.0f / (2.0f * EA::Math::kPi))) * (2.0f * EA::Math::kPi);
    t4Vector forward(EA::Math::fCos(pitch) * EA::Math::fCos(heading), EA::Math::fCos(pitch) * EA::Math::fSin(heading),
                     EA::Math::fSin(pitch), 0.0f);
    t4Vector side(EA::Math::fSin(heading), -EA::Math::fCos(heading), 0.0f, 0.0f);
    t4Vector position = t4Vector(Position) + forward * (boost * (move * 25.0f));
    position += side * (boost * (strafe * -25.0f));

    Pitch = pitch;
    Heading = heading;
    Position = position;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __22cEditorCameraAlgorithm);
#ifdef SKIP_ASM
cEditorCameraAlgorithm::cEditorCameraAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_EDITOR;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __15cCameraJitterer);
#ifdef SKIP_ASM
cCameraJitterer::cCameraJitterer()
{
    FocusJitterTime = 0.05f;
    RollJitterTime = 0.05f;
    OldRandomSideJitter = 0.0f;
    OldRandomUpJitter = 0.0f;
    OldRandomRollJitter = 0.0f;
    RandomSideJitter = 0.0f;
    RandomUpJitter = 0.0f;
    RandomRollJitter = 0.0f;
    CurrFocusJitterTime = FocusJitterTime + 1.0f;
    CurrRollJitterTime = RollJitterTime + 1.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", updatePositionalJitter__15cCameraJittererf);
#ifdef SKIP_ASM
void cCameraJitterer::updatePositionalJitter(float focusJitter)
{
    FocusJitterFactor = focusJitter;
    if (focusJitter != 0.0f) {
        if (CurrFocusJitterTime > FocusJitterTime) {
            OldRandomSideJitter = RandomSideJitter;
            OldRandomUpJitter = RandomUpJitter;
            RandomSideJitter = (frand(1.0f) - 0.5f) * 2.0f;
            RandomUpJitter = (frand(1.0f) - 0.5f) * 2.0f;
            CurrFocusJitterTime = 0.0f;
        } else {
            CurrFocusJitterTime += 1.0f / 60.0f;
        }
    } else {
        OldRandomSideJitter = 0.0f;
        OldRandomUpJitter = 0.0f;
        RandomSideJitter = 0.0f;
        RandomUpJitter = 0.0f;
        CurrFocusJitterTime = 0.0f;
    }
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", updateRollJitter__15cCameraJittererf);
#ifdef SKIP_ASM
void cCameraJitterer::updateRollJitter(float rollJitter)
{
    RollJitterFactor = rollJitter;
    if (rollJitter != 0.0f) {
        if (CurrRollJitterTime > RollJitterTime) {
            OldRandomRollJitter = RandomRollJitter;
            while (EA::Math::fAbs(OldRandomRollJitter - RandomRollJitter) < 0.5f) {
                RandomRollJitter = (frand(1.0f) - 0.5f) * 2.0f;
            }
            CurrRollJitterTime = 0.0f;
        } else {
            CurrRollJitterTime += 1.0f / 60.0f;
        }
    } else {
        CurrRollJitterTime = 0.0f;
        RandomRollJitter = 0.0f;
        OldRandomRollJitter = 0.0f;
    }
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getPositionalJitter__15cCameraJittererff);
#ifdef SKIP_ASM
t4Vector cCameraJitterer::getPositionalJitter(float heading, float pitch)
{
    if (FocusJitterFactor == 0.0f) {
        return t4Vector::Zero;
    }
    t4Vector forward(EA::Math::fCos(pitch) * EA::Math::fCos(heading), EA::Math::fCos(pitch) * EA::Math::fSin(heading),
                     -EA::Math::fSin(pitch), 0.0f);
    t4Vector right(EA::Math::fSin(heading), -EA::Math::fCos(heading), 0.0f, 0.0f);
    t4Vector up = forward % right;
    float blend = CurrFocusJitterTime / FocusJitterTime;
    float side = RandomSideJitter - OldRandomSideJitter;
    float rise = RandomUpJitter - OldRandomUpJitter;
    float factor = FocusJitterFactor;
    t4Vector offset = (right * (blend * side) + up * (blend * rise)) * (factor * 10.0f);
    return offset;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRollJitter__15cCameraJitterer);
#ifdef SKIP_ASM
float cCameraJitterer::getRollJitter()
{
    if (RollJitterFactor == 0.0f) {
        return 0.0f;
    }
    return RollJitterFactor * (CurrRollJitterTime / RollJitterTime * deg2rad(0.45f))
        * (RandomRollJitter - OldRandomRollJitter);
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __21cManualChaseAlgorithm);
#ifdef SKIP_ASM
cManualChaseAlgorithm::cManualChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MANUAL;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", _$_21cManualChaseAlgorithm);
#ifdef SKIP_ASM
cManualChaseAlgorithm::~cManualChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__21cManualChaseAlgorithm);
#ifdef SKIP_ASM
float cManualChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__21cManualChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cManualChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__21cManualChaseAlgorithm);
#ifdef SKIP_ASM
// The free camera's heading, pitch and distance, kept between updates (see docs/unnamed_symbols.md).

void cManualChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    cInput* input = SSXApp->getInput(SSXApp->getGame()->getReplay()->PadNum);
    float forward = input->getValue(kIS_ChaseManualCamHeading);
    float side = input->getValue(kIS_ChaseManualCamPitch);
    float zoom = -input->getValue(kIS_ChaseManualCamStrafe);
    forward *= EA::Math::fAbs(forward);
    side *= EA::Math::fAbs(side);
    zoom *= EA::Math::fAbs(zoom);
    sManualCamHeading += forward * 0.05f;
    if (sManualCamHeading > 6.2831855f) {
        sManualCamHeading -= 6.2831855f;
    } else if (sManualCamHeading < 0.0f) {
        sManualCamHeading += 6.2831855f;
    }
    sManualCamPitch += side * 0.05f;
    sManualCamPitch = bracket(0.0f, sManualCamPitch, 1.5079645f);
    Pitch = sManualCamPitch;
    Heading = sManualCamHeading;
    t4Vector look;
    calcLookVectorFromPitchAndHeading(&look);
    float scale = zoom * 0.05f + 1.0f;
    look /= ~look;
    sManualCamDistance = bracket(150.0f, sManualCamDistance * scale, 850.0f);
    CamTargetPos = setup.TPos;
    Position = CamTargetPos - look * sManualCamDistance;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", snap__21cManualChaseAlgorithmi);
#ifdef SKIP_ASM
void cManualChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __21cMatrixChaseAlgorithm);
#ifdef SKIP_ASM
cMatrixChaseAlgorithm::cMatrixChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MATRIX;
    LastAngle = 0.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", _$_21cMatrixChaseAlgorithm);
#ifdef SKIP_ASM
cMatrixChaseAlgorithm::~cMatrixChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__21cMatrixChaseAlgorithm);
#ifdef SKIP_ASM
float cMatrixChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__21cMatrixChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cMatrixChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__21cMatrixChaseAlgorithm);
#ifdef SKIP_ASM
// Circles the rider: the angle steps on each update and the camera sits on a fixed-radius ring around the target,
// in the plane of the rider's flat direction of travel (or its front, or the x axis when both are near zero).
void cMatrixChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    float epsilon = 0.001f;
    t4Vector front;
    if (EA::Math::fAbs(setup.TVel.x) > epsilon || EA::Math::fAbs(setup.TVel.y) > epsilon) {
        front = setup.TVel;
    } else {
        front = Target->getFront();
        if (EA::Math::fAbs(front.x) < epsilon && EA::Math::fAbs(front.y) < epsilon) {
            front = t4Vector::XAxis;
        }
    }
    front.z = 0.0f;
    t4Vector side = t4Vector::ZAxis % front;
    front /= ~front;
    side /= ~side;
    LastAngle += 0.06135241f;
    LastAngle = minradian(LastAngle);
    float radius = cfm_sav::Camera_Chase_Matrix_kHorizontalOffset_MATRIX;
    CamTargetPos = Target->getPosition() + t4Vector::ZAxis * 0.0f;
    Position = CamTargetPos + front * (EA::Math::fCos(LastAngle) * radius) + side * (EA::Math::fSin(LastAngle) * radius) +
               t4Vector::ZAxis * cfm_sav::Camera_Chase_Matrix_kVerticalPositionOffset_MATRIX;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", snap__21cMatrixChaseAlgorithmi);
#ifdef SKIP_ASM
void cMatrixChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __23cRelativeChaseAlgorithmf);
#ifdef SKIP_ASM
cRelativeChaseAlgorithm::cRelativeChaseAlgorithm(float angle)
{
    Angle = angle;
    Initialized = false;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", _$_23cRelativeChaseAlgorithm);
#ifdef SKIP_ASM
cRelativeChaseAlgorithm::~cRelativeChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__23cRelativeChaseAlgorithm);
#ifdef SKIP_ASM
float cRelativeChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__23cRelativeChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cRelativeChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__23cRelativeChaseAlgorithm);
#ifdef SKIP_ASM
// Holds the camera at a fixed angle from the rider's flat direction of travel (or its front, or the x axis), then
// smooths the target and the look vector against the previous update's once initialised.
void cRelativeChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    float epsilon = 0.001f;
    t4Vector front;
    if (EA::Math::fAbs(setup.TVel.x) > epsilon || EA::Math::fAbs(setup.TVel.y) > epsilon) {
        front = setup.TVel;
    } else {
        front = Target->getFront();
        if (EA::Math::fAbs(front.x) < epsilon && EA::Math::fAbs(front.y) < epsilon) {
            front = t4Vector::XAxis;
        }
    }
    front.z = 0.0f;
    t4Vector side = t4Vector::ZAxis % front;
    front /= ~front;
    side /= ~side;
    CamTargetPos = Target->getPosition() + t4Vector::ZAxis * 0.0f;
    if (Initialized) {
        CamTargetPos = LastCamTargetPos * 0.64f + CamTargetPos * 0.36f;
    }
    LastCamTargetPos = CamTargetPos;
    float radius = 385.9184f;
    Position = CamTargetPos + front * (EA::Math::fCos(Angle) * radius) + side * (EA::Math::fSin(Angle) * radius) +
               t4Vector::ZAxis * cfm_sav::Camera_Chase_Relative_kVerticalPositionOffset_RELATIVE;
    if (Initialized) {
        t4Vector look = CamTargetPos - Position;
        t4Vector smoothed = LastLook * 0.97f + look * (1.0f - 0.97f);
        Position = CamTargetPos - smoothed;
    }
    LastLook = CamTargetPos - Position;
    Initialized = true;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", snap__23cRelativeChaseAlgorithmi);
#ifdef SKIP_ASM
void cRelativeChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(100.0f, 100.0f);
        Initialized = false;
        update();
    }
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", __19cSplineCamAlgorithmRC8t4VectorN31ffff);
#ifdef SKIP_ASM
cSplineCamAlgorithm::cSplineCamAlgorithm(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                         const t4Vector& p3, const float totalTime, const float leadDistance,
                                         const float heightOffset, const float view)
{
    LeadDistance = leadDistance;
    HeightOffset = heightOffset;
    View = view;
    AlgorithmType = CAMERA_ALGORITHM_SPLINE;
    XOfT.initAsNatural(4);
    YOfT.initAsNatural(4);
    ZOfT.initAsNatural(4);
    float time1 = totalTime * 0.333333f;
    float time2 = totalTime * 0.666667f;
    XOfT.addPoint(0.0f, p0.x);
    XOfT.addPoint(time1, p1.x);
    XOfT.addPoint(time2, p2.x);
    XOfT.addPoint(totalTime, p3.x);
    YOfT.addPoint(0.0f, p0.y);
    YOfT.addPoint(time1, p1.y);
    YOfT.addPoint(time2, p2.y);
    YOfT.addPoint(totalTime, p3.y);
    ZOfT.addPoint(0.0f, p0.z);
    ZOfT.addPoint(time1, p1.z);
    ZOfT.addPoint(time2, p2.z);
    ZOfT.addPoint(totalTime, p3.z);
    TotalTime = totalTime;
    LastEvaluatedTime = 0.0f;
    float length = 0.0f;
    t4Vector last(XOfT.evaluate(0.0f), YOfT.evaluate(0.0f), ZOfT.evaluate(0.0f), 1.0f);
    for (int i = 1; i <= 100; i++) {
        float time = EA::Math::fMin(totalTime * i * 0.01f, totalTime);
        t4Vector point(XOfT.evaluate(time), YOfT.evaluate(time), ZOfT.evaluate(time), 1.0f);
        length += ~(point - last);
        last = point;
    }
    Speed = length * 0.9f / totalTime;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", _$_19cSplineCamAlgorithm);
#ifdef SKIP_ASM
cSplineCamAlgorithm::~cSplineCamAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__19cSplineCamAlgorithm);
#ifdef SKIP_ASM
float cSplineCamAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__19cSplineCamAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cSplineCamAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__19cSplineCamAlgorithm);
#ifdef SKIP_ASM
void cSplineCamAlgorithm::update()
{
    float time = (LastEvaluatedTime + 1.0f / 60.0f) <? TotalTime;
    float step = Speed * (1.0f / 60.0f);
    {
        t4Vector last = Position;
        t4Vector point(XOfT.evaluate(time), YOfT.evaluate(time), ZOfT.evaluate(time), 1.0f);
        t4Vector delta = point - last;
        float distance = ~delta;
        if (0.0f < distance) {
            float evaluated = LastEvaluatedTime;
            evaluated = (evaluated + (time - evaluated) / (distance / step)) <? TotalTime;
            LastEvaluatedTime = evaluated;
            Position = t4Vector(XOfT.evaluate(evaluated), YOfT.evaluate(evaluated), ZOfT.evaluate(evaluated), 1.0f);
        }
    }
    CamTargetPos = Target->getPosition() + HeightOffset * t4Vector::ZAxis + LeadDistance * Target->getFront();
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", snap__19cSplineCamAlgorithmi);
#ifdef SKIP_ASM
void cSplineCamAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/cameraalgorithms", _vt$13cSimpleCamera);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$23cManualCameraController);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$22cChaseCameraController);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$17cCameraController);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$19cSplineCamAlgorithm);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$23cRelativeChaseAlgorithm);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$21cMatrixChaseAlgorithm);

INCLUDE_RODATA("camera/cameraalgorithms", _vt$21cManualChaseAlgorithm);

