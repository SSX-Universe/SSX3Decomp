#include "common.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "camera/cameraalgorithms.h"
#include "camera/race/directionchasealgo.h"
#include "confman/cfm_sav.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/directionchasealgo", update__24cDirectionChaseAlgorithm);
#ifdef SKIP_ASM
void cDirectionChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_Direction_Pullback_kStoppedDistance_DIRECTION, 0.0f, cfm_sav::Camera_Chase_Direction_Pullback_kBackReduceSpeed_DIRECTION, 0.0f, cfm_sav::Camera_Chase_Direction_Pullback_kBoostBleed_DIRECTION, cfm_sav::Camera_Chase_Direction_Pullback_kDistHistoryAccel_DIRECTION, cfm_sav::Camera_Chase_Direction_Pullback_kDistHistoryDecel_DIRECTION);
    updateDropWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_Direction_Drop_kDefaultSpeedDropRise_DIRECTION, 0.0f, 0.0f, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_Direction_FOV_kDefaultViewScalar_DIRECTION, 1.0f, 0.95f);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_Direction_TargetHeight_kTargetUpDefault_DIRECTION, cfm_sav::Camera_Chase_Direction_TargetHeight_kTargetUp_DIRECTION, cfm_sav::Camera_Chase_Direction_TargetHeight_kTargetCrouchCorrection_DIRECTION, cfm_sav::Camera_Chase_Direction_TargetHeight_kTargetBoostUp_DIRECTION, cfm_sav::Camera_Chase_Direction_TargetHeight_kTargetUpSmoothness_DIRECTION);
    updateAirCam(setup, cfm_sav::Camera_Chase_Direction_Air_kFullScalar_DIRECTION, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_Direction_Air_kAmplitudeScalar_DIRECTION, cfm_sav::Camera_Chase_Direction_Air_kAirExitSmoothness_DIRECTION);
    updateHalfPipeCam(setup, cfm_sav::Camera_Chase_Direction_HalfPipe_kHalfpipeBlendOutTime_DIRECTION);
    updateRailCam(setup, 0.0f, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateRotation(Angle);
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", __24cDirectionChaseAlgorithmQ224cDirectionChaseAlgorithm13eCamDirection);
#ifdef SKIP_ASM
// One of eight fixed compass views: the type runs from CAMERA_ALGORITHM_CHASE_DIRECTION_N, the angle in eighths of a turn.
cDirectionChaseAlgorithm::cDirectionChaseAlgorithm(eCamDirection dir)
{
    AlgorithmType = static_cast<eCamAlgoType>(dir + CAMERA_ALGORITHM_CHASE_DIRECTION_N);
    Angle = dir * 0.7853982f;
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", _$_24cDirectionChaseAlgorithm);
#ifdef SKIP_ASM
cDirectionChaseAlgorithm::~cDirectionChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", getRestDrop__24cDirectionChaseAlgorithm);
#ifdef SKIP_ASM
float cDirectionChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", getRaceCamFinalPhaseData__24cDirectionChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cDirectionChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = cfm_sav::Camera_Chase_Direction_Pitch_kPitchHistoryDown_DIRECTION;
    data_outArg->PitchBlendingSmoothnessUp = cfm_sav::Camera_Chase_Direction_Pitch_kPitchHistoryUp_DIRECTION;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", snap__24cDirectionChaseAlgorithmi);
#ifdef SKIP_ASM
void cDirectionChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_Direction_Reset_kDefaultBackDist_DIRECTION, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/directionchasealgo", _vt$24cDirectionChaseAlgorithm);

INCLUDE_ASM("camera/race/directionchasealgo", func_00177610__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00177610(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", func_00177650);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("camera/race/directionchasealgo", func_00177E28__Fv);
#ifdef SKIP_ASM
void func_00177E28() {}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", func_00177E30);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser above (named through config/static_inits.txt).
#endif
