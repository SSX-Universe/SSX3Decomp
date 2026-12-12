#include "common.h"
#include "camera/race/fromfrontchasealgo.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"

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
void cDEFAULT_2ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.6548877f;
    data->PitchBlendingMaxAngleUp = 16.140757f;
    data->PitchBlendingSmoothnessDown = 0.84256876f;
    data->PitchBlendingSmoothnessUp = 0.9264263f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_2ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_2ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 222.84578f, 5.9163952f, 76.68663f, 5.25f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 5.748742f, 27.034973f, 8.82035f, 7.998478f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.9651794f, 1.0f, 0.95f);
    updateHandplant(setup, 348.6411f, 66.33822f, 162.29973f, 2.0036807f, 0.0f, viewSmoothness, 0.96f, 0.45526078f);
    updateCamTargetLate(setup, 57.041004f, 1.5521312f, 10.378138f, 10.0664825f, 0.9241908f);
    updateAirCam(setup, 1.840967f, 2.494721f, 0.09493582f, 0.854659f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 120.85977f, 0.9706982f);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_2ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_2ChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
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
void cDEFAULT_4ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.6548877f;
    data->PitchBlendingMaxAngleUp = 16.140757f;
    data->PitchBlendingSmoothnessDown = 0.84256876f;
    data->PitchBlendingSmoothnessUp = 0.9264263f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", update__24cDEFAULT_4ChaseAlgorithm);
#ifdef SKIP_ASM
void cDEFAULT_4ChaseAlgorithm::update()
{
    cChaseSetup setup;
    float viewSmoothness = 0.98f;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 505.79816f, 11.549837f, 76.68663f, 11.381945f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 13.021197f, 98.84776f, 12.293619f, 13.058301f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.965348f, 1.0f, 0.95f);
    updateHandplant(setup, 348.6411f, 66.33822f, 162.29973f, 2.0036807f, 0.0f, viewSmoothness, 0.96f, 0.45526078f);
    updateCamTargetLate(setup, 50.02703f, 2.5781052f, 13.977444f, 10.748768f, 0.9241908f);
    updateAirCam(setup, 1.8786271f, 2.494721f, 0.10213389f, 0.85999113f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 167.94658f, 0.9706982f);
    updateViewCam(setup, 600.0f, 300.0f, 100.0f, viewSmoothness);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", snap__24cDEFAULT_4ChaseAlgorithmi);
#ifdef SKIP_ASM
void cDEFAULT_4ChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_4ChaseAlgorithm);

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_3ChaseAlgorithm);

INCLUDE_RODATA("camera/race/fromfrontchasealgo", _vt$24cDEFAULT_2ChaseAlgorithm);

