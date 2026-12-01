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
    return 61.68796157836914f;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRaceCamFinalPhaseData__23cMidRightChaseAlgorithmP22cRaceCamFinalPhaseData);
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

INCLUDE_ASM("camera/race/midslightsidechasealgo", update__23cMidRightChaseAlgorithm);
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

INCLUDE_ASM("camera/race/midslightsidechasealgo", snap__23cMidRightChaseAlgorithmi);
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
    return 61.68796157836914f;
}
#endif

INCLUDE_ASM("camera/race/midslightsidechasealgo", getRaceCamFinalPhaseData__22cMidLeftChaseAlgorithmP22cRaceCamFinalPhaseData);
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

INCLUDE_ASM("camera/race/midslightsidechasealgo", update__22cMidLeftChaseAlgorithm);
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

INCLUDE_ASM("camera/race/midslightsidechasealgo", snap__22cMidLeftChaseAlgorithmi);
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
