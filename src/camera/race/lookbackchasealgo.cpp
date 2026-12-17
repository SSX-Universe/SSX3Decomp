#include "common.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "camera/cameraalgorithms.h"
#include "camera/race/lookbackchasealgo.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "eamath.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/lookbackchasealgo", __23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::cLookBackChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LOOKBACK;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", _$_23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::~cLookBackChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", getRestDrop__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
float cLookBackChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", getRaceCamFinalPhaseData__23cLookBackChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", update__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
// Looks back at the rider, then slides the look-at point to the target's projection on the view line.
void cLookBackChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, cfm_sav::Camera_Chase_LookBack_Pullback_kStoppedDistance_LOOKBACK, 0.0f, cfm_sav::Camera_Chase_LookBack_Pullback_kBackReduceSpeed_LOOKBACK, 0.0f, cfm_sav::Camera_Chase_LookBack_Pullback_kBoostBleed_LOOKBACK, cfm_sav::Camera_Chase_LookBack_Pullback_kDistHistoryAccel_LOOKBACK, cfm_sav::Camera_Chase_LookBack_Pullback_kDistHistoryDecel_LOOKBACK);
    updateDropWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_LookBack_Drop_kDefaultSpeedDropRise_LOOKBACK, 0.0f, 0.0f, cfm_sav::Camera_Chase_Common_Drop_kDropHistory_COMMON);
    updateFOVWithSpeed(setup, 0.0f, cfm_sav::Camera_Chase_LookBack_FOV_kDefaultViewScalar_LOOKBACK, 1.0f, 0.95f);
    updateCamTargetLate(setup, cfm_sav::Camera_Chase_LookBack_TargetHeight_kTargetUpDefault_LOOKBACK, cfm_sav::Camera_Chase_LookBack_TargetHeight_kTargetUp_LOOKBACK, cfm_sav::Camera_Chase_LookBack_TargetHeight_kTargetCrouchCorrection_LOOKBACK, cfm_sav::Camera_Chase_LookBack_TargetHeight_kTargetBoostUp_LOOKBACK, cfm_sav::Camera_Chase_LookBack_TargetHeight_kTargetUpSmoothness_LOOKBACK);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, cfm_sav::Camera_Chase_LookBack_LateralShift_kLateralShift_LOOKBACK, cfm_sav::Camera_Chase_LookBack_LateralShift_kLateralShiftTarget_LOOKBACK);
    t4Vector look = CamTargetPos - Position;
    float length = ~look;
    look *= (length + cfm_sav::Camera_Chase_LookBack_LookBack_kLookBackDistance) / length;
    t4Vector eye = Position + look;
    t4Vector toTarget = Target->getPosition() - eye;
    t4Vector targetPos = look * ((toTarget * look) / (look * look)) + eye;
    CamTargetPos = targetPos;
    Position = eye;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", snap__23cLookBackChaseAlgorithmi);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_LookBack_Reset_kDefaultBackDist_LOOKBACK, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/lookbackchasealgo", _vt$23cLookBackChaseAlgorithm);

