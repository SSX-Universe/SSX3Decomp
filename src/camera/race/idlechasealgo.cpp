#include "common.h"
#include "camera/cameraalgorithms.h"
#include "camera/race/idlechasealgo.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "eamath.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/idlechasealgo", __19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
cIdleChaseAlgorithm::cIdleChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_IDLE;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", _$_19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
cIdleChaseAlgorithm::~cIdleChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", getRestDrop__19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
float cIdleChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", getRaceCamFinalPhaseData__19cIdleChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cIdleChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", update__19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
// 98.0%: only the float registers of the zoom differ (see docs/problematic_functions.md).
// The eye stays put and only zooms: the field of view narrows as the target gets farther away.
void cIdleChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    CamTargetPos = Target->getPosition() + t4Vector::ZAxis * cfm_sav::Camera_Chase_Idle_Idle_kIdleTargetHeight_IDLE;
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance > 0.0f) {
        View = ((531.66046f / distance) <? 1.0f) * 0.78539819f; // <? because EA::Math::fMin does not match
    }
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", snap__19cIdleChaseAlgorithmi);
#ifdef SKIP_ASM
void cIdleChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        Position = Target->getPosition() + t4Vector::ZAxis * cfm_sav::Camera_Chase_Idle_Idle_kIdleHeight_IDLE + t4Vector::XAxis;
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(cfm_sav::Camera_Chase_Idle_Reset_kDefaultBackDist_IDLE, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/idlechasealgo", _vt$19cIdleChaseAlgorithm);

