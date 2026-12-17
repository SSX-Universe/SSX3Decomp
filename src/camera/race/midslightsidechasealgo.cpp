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
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/midslightsidechasealgo", __23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
cMidRightChaseAlgorithm::cMidRightChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MID_RIGHT;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", _$_23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
cMidRightChaseAlgorithm::~cMidRightChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRestDrop__23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
float cMidRightChaseAlgorithm::getRestDrop()
{
    return cfm_sav::Camera_Chase_MidSide_Drop_kRestDrop_MIDSIDE;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRaceCamFinalPhaseData__23cMidRightChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = cfm_sav::Camera_Chase_MidSide_Pitch_kPitchHistoryDown_MIDSIDE;
    data_outArg->PitchBlendingSmoothnessUp = cfm_sav::Camera_Chase_MidSide_Pitch_kPitchHistoryUp_MIDSIDE;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", update__23cMidRightChaseAlgorithm);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_MidSide_Pullback_kStoppedDistance_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistPerSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBackReduceSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBoostDist_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBoostBleed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistHistoryAccel_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistHistoryDecel_MIDSIDE);
    updateDropWithSpeed(setup, cfm_sav::Camera_Chase_MidSide_Drop_kDropPerSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kDefaultSpeedDropRise_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kBoostDrop_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kCrouchDrop_MIDSIDE, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_MidSide_FOV_kDefaultViewScalar_MIDSIDE, 1.0f, 0.95f);
    updateHandplant(setup, cfm_sav::Camera_Chase_Common_Handplant_kSplineTangent_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSplineOffset_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSpeedToSpline_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kExitHandplantDelay_COMMON, 0.0f, 0.98f, 0.96f, cfm_sav::Camera_Chase_Common_Handplant_kHandplantZScale_COMMON);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUpDefault_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUp_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetCrouchCorrection_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetBoostUp_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUpSmoothness_MIDSIDE);
    updateAirCam(setup, cfm_sav::Camera_Chase_MidSide_Air_kFullScalar_MIDSIDE, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_MidSide_Air_kAmplitudeScalar_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Air_kAirExitSmoothness_MIDSIDE);
    updateHalfPipeCam(setup, cfm_sav::Camera_Chase_MidSide_HalfPipe_kHalfpipeBlendOutTime_MIDSIDE);
    updateRailCam(setup, cfm_sav::Camera_Chase_MidSide_Rail_kRailRise_MIDSIDE, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, 0.98f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, -0.29444468f, cfm_sav::Camera_Chase_MidSide_LateralShift_kLateralShiftTarget_MIDSIDE);
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", snap__23cMidRightChaseAlgorithmi);
#ifdef SKIP_ASM
void cMidRightChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_MidSide_Reset_kDefaultBackDist_MIDSIDE, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", __22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
cMidLeftChaseAlgorithm::cMidLeftChaseAlgorithm()
{
    // Retail sets MID_RIGHT here too.
    AlgorithmType = CAMERA_ALGORITHM_CHASE_MID_RIGHT;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", _$_22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
cMidLeftChaseAlgorithm::~cMidLeftChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRestDrop__22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
float cMidLeftChaseAlgorithm::getRestDrop()
{
    return cfm_sav::Camera_Chase_MidSide_Drop_kRestDrop_MIDSIDE;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRaceCamFinalPhaseData__22cMidLeftChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = cfm_sav::Camera_Chase_MidSide_Pitch_kPitchHistoryDown_MIDSIDE;
    data_outArg->PitchBlendingSmoothnessUp = cfm_sav::Camera_Chase_MidSide_Pitch_kPitchHistoryUp_MIDSIDE;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", update__22cMidLeftChaseAlgorithm);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_MidSide_Pullback_kStoppedDistance_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistPerSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBackReduceSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBoostDist_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kBoostBleed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistHistoryAccel_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Pullback_kDistHistoryDecel_MIDSIDE);
    updateDropWithSpeed(setup, cfm_sav::Camera_Chase_MidSide_Drop_kDropPerSpeed_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kDefaultSpeedDropRise_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kBoostDrop_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Drop_kCrouchDrop_MIDSIDE, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_MidSide_FOV_kDefaultViewScalar_MIDSIDE, 1.0f, 0.95f);
    updateHandplant(setup, cfm_sav::Camera_Chase_Common_Handplant_kSplineTangent_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSplineOffset_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSpeedToSpline_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kExitHandplantDelay_COMMON, 0.0f, 0.98f, 0.96f, cfm_sav::Camera_Chase_Common_Handplant_kHandplantZScale_COMMON);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUpDefault_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUp_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetCrouchCorrection_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetBoostUp_MIDSIDE, cfm_sav::Camera_Chase_MidSide_TargetHeight_kTargetUpSmoothness_MIDSIDE);
    updateAirCam(setup, cfm_sav::Camera_Chase_MidSide_Air_kFullScalar_MIDSIDE, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_MidSide_Air_kAmplitudeScalar_MIDSIDE, cfm_sav::Camera_Chase_MidSide_Air_kAirExitSmoothness_MIDSIDE);
    updateHalfPipeCam(setup, cfm_sav::Camera_Chase_MidSide_HalfPipe_kHalfpipeBlendOutTime_MIDSIDE);
    updateRailCam(setup, cfm_sav::Camera_Chase_MidSide_Rail_kRailRise_MIDSIDE, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, 0.98f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, cfm_sav::Camera_Chase_MidSide_LateralShift_kLateralShift_MIDSIDE, cfm_sav::Camera_Chase_MidSide_LateralShift_kLateralShiftTarget_MIDSIDE);
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", snap__22cMidLeftChaseAlgorithmi);
#ifdef SKIP_ASM
void cMidLeftChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_MidSide_Reset_kDefaultBackDist_MIDSIDE, 300.0f);
        update();
    }
}
#endif
