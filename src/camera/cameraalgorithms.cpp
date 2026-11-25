#include "common.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/cameraalgorithms", __21cBasicCameraAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getPose__21cBasicCameraAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", __22cManualCameraAlgorithm);
#ifdef SKIP_ASM
cManualCameraAlgorithm::cManualCameraAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_MANUAL;
}
#endif

