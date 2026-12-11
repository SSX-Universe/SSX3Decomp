#include "common.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "camera/cameraalgorithms.h"
#include "cfm_sav.h"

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
