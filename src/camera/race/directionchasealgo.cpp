#include "common.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/race/directionchasealgo", update__24cDirectionChaseAlgorithm);

INCLUDE_ASM("camera/race/directionchasealgo", __24cDirectionChaseAlgorithmQ224cDirectionChaseAlgorithm13eCamDirection);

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
