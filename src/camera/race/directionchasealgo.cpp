#include "common.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/race/directionchasealgo", update__24cDirectionChaseAlgorithm);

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
