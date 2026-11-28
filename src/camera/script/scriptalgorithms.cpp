#include "common.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/script/scriptalgorithms", __21cScriptPointAlgorithm);
#ifdef SKIP_ASM
cScriptPointAlgorithm::cScriptPointAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_POINT;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", func_00169D58);

INCLUDE_ASM("camera/script/scriptalgorithms", func_00169D80);

INCLUDE_ASM("camera/script/scriptalgorithms", func_00169DB0);

INCLUDE_ASM("camera/script/scriptalgorithms", func_00169F88);

INCLUDE_ASM("camera/script/scriptalgorithms", __22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
cScriptTargetAlgorithm::cScriptTargetAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_TARGET;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", func_0016A4B8);

INCLUDE_ASM("camera/script/scriptalgorithms", func_0016A4E0);

INCLUDE_ASM("camera/script/scriptalgorithms", func_0016A510);

INCLUDE_ASM("camera/script/scriptalgorithms", func_0016A868);

INCLUDE_ASM("camera/script/scriptalgorithms", __24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
cScriptRelativeAlgorithm::cScriptRelativeAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_RELATIVE;
}
#endif

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$24cScriptRelativeAlgorithm);

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$22cScriptTargetAlgorithm);

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$21cScriptPointAlgorithm);

