#include "common.h"
#include "camera/race/fromfrontchasealgo.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_2ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_2ChaseAlgorithm::cDEFAULT_2ChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_DEFAULT_2;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_2ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_2ChaseAlgorithm::~cDEFAULT_2ChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRestDrop__24cDEFAULT_2ChaseAlgorithm);
#ifdef SKIP_ASM
float cDEFAULT_2ChaseAlgorithm::getRestDrop()
{
    return 61.68796f;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRaceCamFinalPhaseData__24cDEFAULT_2ChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cDEFAULT_2ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = 0.84256876f;
    data_outArg->PitchBlendingSmoothnessUp = 0.9264263f;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_2ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_2ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_DEFAULT_2_Pullback_kStoppedDistance_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_Pullback_kDistPerSpeed_DEFAULT_2, 76.68663f, 5.25f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, cfm_sav::Camera_Chase_DEFAULT_2_Drop_kDropPerSpeed_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_Drop_kDefaultSpeedDropRise_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_Drop_kBoostDrop_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_Drop_kCrouchDrop_DEFAULT_2, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_DEFAULT_2_FOV_kDefaultViewScalar_DEFAULT_2, 1.0f, 0.95f);
    updateHandplant(setup, cfm_sav::Camera_Chase_Common_Handplant_kSplineTangent_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSplineOffset_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSpeedToSpline_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kExitHandplantDelay_COMMON, 0.0f, viewSmoothness, 0.96f, cfm_sav::Camera_Chase_Common_Handplant_kHandplantZScale_COMMON);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_DEFAULT_2_TargetHeight_kTargetUpDefault_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_TargetHeight_kTargetUp_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_TargetHeight_kTargetCrouchCorrection_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_TargetHeight_kTargetBoostUp_DEFAULT_2, 0.9241908f);
    updateAirCam(setup, cfm_sav::Camera_Chase_DEFAULT_2_Air_kFullScalar_DEFAULT_2, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_DEFAULT_2_Air_kAmplitudeScalar_DEFAULT_2, cfm_sav::Camera_Chase_DEFAULT_2_Air_kAirExitSmoothness_DEFAULT_2);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, cfm_sav::Camera_Chase_DEFAULT_2_Rail_kRailRise_DEFAULT_2, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_2ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_2ChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_3ChaseAlgorithm::cDEFAULT_3ChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_DEFAULT_3;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_3ChaseAlgorithm::~cDEFAULT_3ChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRestDrop__24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
float cDEFAULT_3ChaseAlgorithm::getRestDrop()
{
    return 61.68796f;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRaceCamFinalPhaseData__24cDEFAULT_3ChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cDEFAULT_3ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = 0.84256876f;
    data_outArg->PitchBlendingSmoothnessUp = 0.9264263f;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_3ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_DEFAULT_3_Pullback_kStoppedDistance_DEFAULT_3, 11.549837f, 76.68663f, cfm_sav::Camera_Chase_DEFAULT_3_Pullback_kBoostDist_DEFAULT_3, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, cfm_sav::Camera_Chase_DEFAULT_3_Drop_kDropPerSpeed_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_Drop_kDefaultSpeedDropRise_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_Drop_kBoostDrop_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_Drop_kCrouchDrop_DEFAULT_3, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_DEFAULT_3_FOV_kDefaultViewScalar_DEFAULT_3, 1.0f, 0.95f);
    updateHandplant(setup, cfm_sav::Camera_Chase_Common_Handplant_kSplineTangent_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSplineOffset_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSpeedToSpline_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kExitHandplantDelay_COMMON, 0.0f, viewSmoothness, 0.96f, cfm_sav::Camera_Chase_Common_Handplant_kHandplantZScale_COMMON);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_DEFAULT_3_TargetHeight_kTargetUpDefault_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_TargetHeight_kTargetUp_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_TargetHeight_kTargetCrouchCorrection_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_TargetHeight_kTargetBoostUp_DEFAULT_3, 0.9241908f);
    updateAirCam(setup, cfm_sav::Camera_Chase_DEFAULT_3_Air_kFullScalar_DEFAULT_3, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_DEFAULT_3_Air_kAmplitudeScalar_DEFAULT_3, cfm_sav::Camera_Chase_DEFAULT_3_Air_kAirExitSmoothness_DEFAULT_3);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, cfm_sav::Camera_Chase_DEFAULT_3_Rail_kRailRise_DEFAULT_3, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_3ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_3ChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_4ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_4ChaseAlgorithm::cDEFAULT_4ChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_DEFAULT_4;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_4ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_4ChaseAlgorithm::~cDEFAULT_4ChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRestDrop__24cDEFAULT_4ChaseAlgorithm);
#ifdef SKIP_ASM
float cDEFAULT_4ChaseAlgorithm::getRestDrop()
{
    return 61.68796f;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRaceCamFinalPhaseData__24cDEFAULT_4ChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cDEFAULT_4ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->PitchBlendingMaxAngleDown = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleDown_COMMON;
    data_outArg->PitchBlendingMaxAngleUp = cfm_sav::Camera_Chase_Common_Pitch_kMaxPitchBlendAngleUp_COMMON;
    data_outArg->PitchBlendingSmoothnessDown = 0.84256876f;
    data_outArg->PitchBlendingSmoothnessUp = 0.9264263f;
    data_outArg->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_4ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_4ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_DEFAULT_4_Pullback_kStoppedDistance_DEFAULT_4, 11.549837f, 76.68663f, cfm_sav::Camera_Chase_DEFAULT_4_Pullback_kBoostDist_DEFAULT_4, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, cfm_sav::Camera_Chase_DEFAULT_4_Drop_kDropPerSpeed_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_Drop_kDefaultSpeedDropRise_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_Drop_kBoostDrop_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_Drop_kCrouchDrop_DEFAULT_4, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_DEFAULT_4_FOV_kDefaultViewScalar_DEFAULT_4, 1.0f, 0.95f);
    updateHandplant(setup, cfm_sav::Camera_Chase_Common_Handplant_kSplineTangent_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSplineOffset_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kSpeedToSpline_COMMON, cfm_sav::Camera_Chase_Common_Handplant_kExitHandplantDelay_COMMON, 0.0f, viewSmoothness, 0.96f, cfm_sav::Camera_Chase_Common_Handplant_kHandplantZScale_COMMON);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_DEFAULT_4_TargetHeight_kTargetUpDefault_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_TargetHeight_kTargetUp_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_TargetHeight_kTargetCrouchCorrection_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_TargetHeight_kTargetBoostUp_DEFAULT_4, 0.9241908f);
    updateAirCam(setup, 1.8786271f, cfm_sav::Camera_Chase_Common_Air_kBlendTime_COMMON, cfm_sav::Camera_Chase_DEFAULT_4_Air_kAmplitudeScalar_DEFAULT_4, cfm_sav::Camera_Chase_DEFAULT_4_Air_kAirExitSmoothness_DEFAULT_4);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, cfm_sav::Camera_Chase_DEFAULT_4_Rail_kRailRise_DEFAULT_4, cfm_sav::Camera_Chase_Common_Rail_kRailSmoothness_COMMON);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_4ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_4ChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_4ChaseAlgorithm);

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_3ChaseAlgorithm);

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_2ChaseAlgorithm);

