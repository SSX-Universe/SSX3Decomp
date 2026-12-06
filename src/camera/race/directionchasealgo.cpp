#include "common.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/race/directionchasealgo", update__24cDirectionChaseAlgorithm);
#ifdef SKIP_ASM
void cDirectionChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHandplantBlend(setup);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 356.42517f, 0.0f, 76.68663f, 0.0f, 1.6834967f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 0.0f, -168.60406f, 0.0f, 0.0f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.970975f, 1.0f, 0.95f);
    updateCamTargetLate(setup, -0.24752352f, 0.00860355f, 0.12915412f, 0.22476253f, 0.9241908f);
    updateAirCam(setup, 1.8786271f, 2.494721f, 0.19890091f, 0.86729145f);
    updateHalfPipeCam(setup, 1.5269116f);
    updateRailCam(setup, 0.0f, 0.9706982f);
    updateRotation(Angle);
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", __24cDirectionChaseAlgorithmQ224cDirectionChaseAlgorithm13eCamDirection);
#ifdef SKIP_ASM
// One of eight fixed compass views: the type runs from CAMERA_ALGORITHM_CHASE_DIRECTION_N, the angle in eighths of a turn.
cDirectionChaseAlgorithm::cDirectionChaseAlgorithm(eCamDirection direction)
{
    AlgorithmType = static_cast<eCamAlgoType>(direction + CAMERA_ALGORITHM_CHASE_DIRECTION_N);
    Angle = direction * 0.7853982f;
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
void cDirectionChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.6548877f;
    data->PitchBlendingMaxAngleUp = 16.140757f;
    data->PitchBlendingSmoothnessDown = 0.84256876f;
    data->PitchBlendingSmoothnessUp = 0.9264263f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/directionchasealgo", snap__24cDirectionChaseAlgorithmi);
#ifdef SKIP_ASM
void cDirectionChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/directionchasealgo", _vt$24cDirectionChaseAlgorithm);

