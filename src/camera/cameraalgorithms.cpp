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

INCLUDE_ASM("camera/cameraalgorithms", snap__22cManualCameraAlgorithmi);
#ifdef SKIP_ASM
void cManualCameraAlgorithm::snap(int)
{
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", update__22cManualCameraAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", __22cEditorCameraAlgorithm);
#ifdef SKIP_ASM
cEditorCameraAlgorithm::cEditorCameraAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_EDITOR;
}
#endif

