#include "common.h"
#include "eamath.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "animation/animmodel.h"
#include "confman/cfm_sav.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/allspinchasealgo", __20cSPOKEChaseAlgorithm);
#ifdef SKIP_ASM
cSPOKEChaseAlgorithm::cSPOKEChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_SPOKE;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", _$_20cSPOKEChaseAlgorithm);
#ifdef SKIP_ASM
cSPOKEChaseAlgorithm::~cSPOKEChaseAlgorithm()
{
}
#endif

// The same constants as cSUPERPIPEChaseAlgorithm's (vtable slots and gp literals line up).
INCLUDE_ASM("camera/race/allspinchasealgo", getRestDrop__20cSPOKEChaseAlgorithm);
#ifdef SKIP_ASM
float cSPOKEChaseAlgorithm::getRestDrop()
{
    return cfm_sav::Camera_Chase_SPOKE_Drop_kRestDrop_SPOKE;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRaceCamFinalPhaseData__20cSPOKEChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cSPOKEChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = cfm_sav::Camera_Chase_SPOKE_Pitch_kPitchHistoryDown_SPOKE;
    data_outArg->PitchBlendingSmoothnessUp = cfm_sav::Camera_Chase_SPOKE_Pitch_kPitchHistoryUp_SPOKE;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRiderPosition__20cSPOKEChaseAlgorithm);
#ifdef SKIP_ASM
// The rider's position, pulled 80% of the way to the camera target's.
t4Vector cSPOKEChaseAlgorithm::getRiderPosition()
{
    return Target->getRider()->getPosition() * (1.0f - 0.8f) + Target->getPosition() * 0.8f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getDesiredPosition__20cSPOKEChaseAlgorithmRC8t4Vector);
#ifdef SKIP_ASM
// 250 behind the eased look direction (the rider's velocity, or the handplant's tangent) and 30 up.
t4Vector cSPOKEChaseAlgorithm::getDesiredPosition(const t4Vector& vel)
{
    t4Vector dir;
    if (Target->getRider()->getMotionState() == MS_Handplant) {
        dir = Target->getHandplantSplineTangent();
    } else {
        dir = vel;
    }
    float length = ~dir;
    if (length < 0.01f) {
        dir = Target->getFront();
    } else {
        dir /= length;
    }
    t4Vector look = LastLookDir * 0.96f + dir * (1.0f - 0.96f);
    length = ~look;
    if (length < 0.02f) {
        look = dir;
    } else {
        look /= length;
    }
    LastLookDir = look;
    t4Vector position = getRiderPosition() + t4Vector::ZAxis * 30.0f - look * 250.0f;
    return position;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", update__20cSPOKEChaseAlgorithm);
#ifdef SKIP_ASM
// Eases the eye towards getDesiredPosition: the weight kept on the old eye falls from 0.988 at an eye distance of 150
// to 0 at 1500 (its square root while handplanting). The camera looks 37 above the rider.
void cSPOKEChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    View = EA::Math::kPi / 4.0f;
    float keep = (1.0f - rampStep(150.0f, 1500.0f, ~(CamTargetPos - Position))) * 0.988f;
    if (Target->getRider()->getMotionState() == MS_Handplant) {
        keep = EA::Math::fSqrt(keep);
    }
    Position = keep * Position + (1.0f - keep) * getDesiredPosition(setup.TVel);
    CamTargetPos = getRiderPosition() + t4Vector::ZAxis * 37.0f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", snap__20cSPOKEChaseAlgorithmi);
#ifdef SKIP_ASM
void cSPOKEChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        LastLookDir = Target->getFront();
        Position = getDesiredPosition(Target->getVelocity());
        CamTargetPos = getRiderPosition() + t4Vector::ZAxis * 37.0f;
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_SPOKE_Reset_kDefaultBackDist_SPOKE, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", __24cSUPERPIPEChaseAlgorithmRC8t4VectorT1);
#ifdef SKIP_ASM
cSUPERPIPEChaseAlgorithm::cSUPERPIPEChaseAlgorithm(const t4Vector& point1, const t4Vector& point2)
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_SUPERPIPE;
    Point1 = point1;
    Point2 = point2;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", _$_24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
cSUPERPIPEChaseAlgorithm::~cSUPERPIPEChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRestDrop__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
float cSUPERPIPEChaseAlgorithm::getRestDrop()
{
    return cfm_sav::Camera_Chase_SUPERPIPE_Drop_kRestDrop_SUPERPIPE;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRaceCamFinalPhaseData__24cSUPERPIPEChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = cfm_sav::Camera_Chase_SUPERPIPE_Pitch_kPitchHistoryDown_SUPERPIPE;
    data_outArg->PitchBlendingSmoothnessUp = cfm_sav::Camera_Chase_SUPERPIPE_Pitch_kPitchHistoryUp_SUPERPIPE;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getIdealPosition__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
// The target projected onto the pipe's axis (Point1 to Point2), then 1500 back along it.
t4Vector cSUPERPIPEChaseAlgorithm::getIdealPosition()
{
    t4Vector axis = !(Point1 - Point2);
    t4Vector offset = Target->getPosition() - Point1;
    float t = (offset * axis) / (axis * axis);
    t4Vector projection = axis * t;
    t4Vector result = Point1 + projection - axis * 1500.0f;
    return result;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getIdealTargetPos__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
t4Vector cSUPERPIPEChaseAlgorithm::getIdealTargetPos()
{
    return Target->getPosition() + t4Vector::ZAxis * -100.0f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", update__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    View = 0.7853982f;
    Position = getIdealPosition();
    CamTargetPos = getIdealTargetPos();
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance < 1.0f) {
        offset = t4Vector::XAxis * 600.0f;
    } else if (600.0f < distance) {
        offset *= 600.0f / distance;
        Position = CamTargetPos - offset;
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", snap__24cSUPERPIPEChaseAlgorithmi);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        Position = getIdealPosition();
        CamTargetPos = getIdealTargetPos();
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_SUPERPIPE_Reset_kDefaultBackDist_SUPERPIPE, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", __26cPOST_RACE_1ChaseAlgorithmP18cRiderCameraTarget);
#ifdef SKIP_ASM
// Starts from the rider's flat direction of travel (its front when it is slower than 1), or the x axis.
cPOST_RACE_1ChaseAlgorithm::cPOST_RACE_1ChaseAlgorithm(cRiderCameraTarget* target)
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_POST_RACE_1;
    AgeInFrames = 0;
    StartDir = ~target->getVelocity() > 1.0f ? !target->getVelocity() : target->getFront();
    StartDir.Vector.Z = 0.0f;
    float length = ~StartDir;
    if (length > 0.01f) {
        StartDir /= length;
    } else {
        StartDir = t4Vector::XAxis;
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", _$_26cPOST_RACE_1ChaseAlgorithm);
#ifdef SKIP_ASM
cPOST_RACE_1ChaseAlgorithm::~cPOST_RACE_1ChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRestDrop__26cPOST_RACE_1ChaseAlgorithm);
#ifdef SKIP_ASM
float cPOST_RACE_1ChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRaceCamFinalPhaseData__26cPOST_RACE_1ChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cPOST_RACE_1ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", update__26cPOST_RACE_1ChaseAlgorithm);
#ifdef SKIP_ASM
// Swings the camera back and forth around the rider over 1100 frames, turning StartDir about the z axis; further
// back and higher once two or more riders are allocated.
void cPOST_RACE_1ChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    AgeInFrames++;
    AgeInFrames %= 1100;
    float phase = minradian(AgeInFrames * (1.0f / 1100.0f) * (2.0f * EA::Math::kPi));
    float angle = (1.0f - EA::Math::fCos(phase)) * 0.74827886f + -0.74827886f;
    angle = minradian(angle);
    tquat rotation;
    rotation.setrotation(t4Vector::ZAxis, angle);
    t4Vector look = rotation.xform(StartDir);
    CamTargetPos = Target->getPosition() + t4Vector::ZAxis * -3.0f;
    bool multiplayer = SSXApp->Game->AI->getNumRiders() >= 2;
    float height = 0.0f;
    if (multiplayer) {
        height = 150.0f;
    }
    float distance = 0.0f;
    if (multiplayer) {
        distance = 200.0f;
    }
    Position = CamTargetPos - look * (distance + 126.0f) + t4Vector::ZAxis * (height + -27.0f);
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", snap__26cPOST_RACE_1ChaseAlgorithmi);
#ifdef SKIP_ASM
void cPOST_RACE_1ChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/allspinchasealgo", _vt$26cPOST_RACE_1ChaseAlgorithm);

INCLUDE_RODATA("camera/race/allspinchasealgo", _vt$24cSUPERPIPEChaseAlgorithm);

INCLUDE_RODATA("camera/race/allspinchasealgo", _vt$20cSPOKEChaseAlgorithm);

INCLUDE_ASM("camera/race/allspinchasealgo", func_00178F18__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00178F18(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", func_00178F58);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", func_00179730__Fv);
#ifdef SKIP_ASM
void func_00179730() {}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", func_00179738);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser above (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("camera/race/allspinchasealgo", D_0045CDE8);

