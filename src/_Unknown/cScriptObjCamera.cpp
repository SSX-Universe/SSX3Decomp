#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "scriptobjcam.h"
#endif
#include "scripter/scriptobjcam.h"

// The implicit destructor's out-of-line copy (#pragma implementation of scripter/scriptobjcam.h).
INCLUDE_ASM("_Unknown/cScriptObjCamera", _$_16cScriptObjCamera);

// Out-of-line copies of the inlines in scripter/scriptobjcam.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cScriptObjCamera", GetCameraEntity__16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetCameraWeight__C16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetBaseTransform__16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetBaseRotX__16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetBaseRotY__16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetBaseRotZ__16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetViewIndex__C16cScriptObjCamera);

INCLUDE_ASM("_Unknown/cScriptObjCamera", func_00284A80);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetNumScriptEntities__16cScriptObjCamera);
#ifdef SKIP_ASM
int cScriptObjCamera::GetNumScriptEntities()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetScriptEntity__16cScriptObjCamerai);
#ifdef SKIP_ASM
cScriptEntity* cScriptObjCamera::GetScriptEntity(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cScriptObjCamera", SetCameraAlgorithm__16cScriptObjCameraP16cCameraAlgorithm);

INCLUDE_ASM("_Unknown/cScriptObjCamera", GetCameraAlgorithm__C16cScriptObjCamera);
