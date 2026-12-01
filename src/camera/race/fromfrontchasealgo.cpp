#include "common.h"
#include "camera/race/fromfrontchasealgo.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_2ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_2ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRestDrop__24cDEFAULT_2ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRaceCamFinalPhaseData__24cDEFAULT_2ChaseAlgorithmP22cRaceCamFinalPhaseData);

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_2ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_2ChaseAlgorithmi);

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
void cDEFAULT_3ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.6548877f;
    data->PitchBlendingMaxAngleUp = 16.140757f;
    data->PitchBlendingSmoothnessDown = 0.84256876f;
    data->PitchBlendingSmoothnessUp = 0.9264263f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_3ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 300.92493f, 11.549837f, 76.68663f, 10.755208f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 11.678784f, 31.225603f, 11.392387f, 9.33469f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.9599078f, 1.0f, 0.95f);
    updateHandplant(setup, 348.6411f, 66.33822f, 162.29973f, 2.0036807f, 0.0f, viewSmoothness, 0.96f, 0.45526078f);
    updateCamTargetLate(setup, 31.102573f, 0.37469128f, 12.332657f, 10.589058f, 0.9241908f);
    updateAirCam(setup, 1.8110173f, 2.494721f, 0.1364145f, 0.8536683f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 146.389f, 0.9706982f);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_3ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_3ChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_4ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_4ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRestDrop__24cDEFAULT_4ChaseAlgorithm);

INCLUDE_ASM("camera/race/fromfrontchasealgo", getRaceCamFinalPhaseData__24cDEFAULT_4ChaseAlgorithmP22cRaceCamFinalPhaseData);

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_4ChaseAlgorithm);

