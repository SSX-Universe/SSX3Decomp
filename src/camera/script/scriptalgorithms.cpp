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

INCLUDE_ASM("camera/script/scriptalgorithms", snap__21cScriptPointAlgorithmi);
#ifdef SKIP_ASM
void cScriptPointAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__21cScriptPointAlgorithm);
#ifdef SKIP_ASM
void cScriptPointAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__21cScriptPointAlgorithm);

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__21cScriptPointAlgorithm);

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

INCLUDE_ASM("camera/script/scriptalgorithms", snap__22cScriptTargetAlgorithmi);
#ifdef SKIP_ASM
void cScriptTargetAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
void cScriptTargetAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__22cScriptTargetAlgorithm);

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__22cScriptTargetAlgorithm);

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

