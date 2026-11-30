#include "common.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/cameraalgorithms", __21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
cBasicCameraAlgorithm::cBasicCameraAlgorithm()
{
    Pitch = 0.0f;
    Heading = 0.0f;
    Position = t4Vector::Origin;
    AlgorithmType = CAMERA_ALGORITHM_BASIC;
}
#endif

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

INCLUDE_ASM("camera/cameraalgorithms", __15cCameraJitterer);
#ifdef SKIP_ASM
cCameraJitterer::cCameraJitterer()
{
    FocusJitterTime = 0.05f;
    RollJitterTime = 0.05f;
    OldRandomSideJitter = 0.0f;
    OldRandomUpJitter = 0.0f;
    OldRandomRollJitter = 0.0f;
    RandomSideJitter = 0.0f;
    RandomUpJitter = 0.0f;
    RandomRollJitter = 0.0f;
    CurrFocusJitterTime = FocusJitterTime + 1.0f;
    CurrRollJitterTime = RollJitterTime + 1.0f;
}
#endif

INCLUDE_ASM("camera/cameraalgorithms", updatePositionalJitter__15cCameraJittererf);

INCLUDE_ASM("camera/cameraalgorithms", updateRollJitter__15cCameraJittererf);

INCLUDE_ASM("camera/cameraalgorithms", func_00160228);

INCLUDE_ASM("camera/cameraalgorithms", func_001603F0);

INCLUDE_ASM("camera/cameraalgorithms", __21cManualChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", _$_21cManualChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__21cManualChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__21cManualChaseAlgorithmP22cRaceCamFinalPhaseData);

INCLUDE_ASM("camera/cameraalgorithms", update__21cManualChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", snap__21cManualChaseAlgorithmi);

INCLUDE_ASM("camera/cameraalgorithms", __21cMatrixChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", _$_21cMatrixChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__21cMatrixChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__21cMatrixChaseAlgorithmP22cRaceCamFinalPhaseData);

INCLUDE_ASM("camera/cameraalgorithms", update__21cMatrixChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", snap__21cMatrixChaseAlgorithmi);

INCLUDE_ASM("camera/cameraalgorithms", __23cRelativeChaseAlgorithmf);

INCLUDE_ASM("camera/cameraalgorithms", _$_23cRelativeChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRestDrop__23cRelativeChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", getRaceCamFinalPhaseData__23cRelativeChaseAlgorithmP22cRaceCamFinalPhaseData);

INCLUDE_ASM("camera/cameraalgorithms", update__23cRelativeChaseAlgorithm);

INCLUDE_ASM("camera/cameraalgorithms", snap__23cRelativeChaseAlgorithmi);

INCLUDE_ASM("camera/cameraalgorithms", __19cSplineCamAlgorithmRC8t4VectorN31ffff);

INCLUDE_ASM("camera/cameraalgorithms", _$_19cSplineCamAlgorithm);

