#include "common.h"
#include "scripter/scriptobjcam.h"

INCLUDE_ASM("_Unknown/cScriptObjCamera_GetNumScriptEntities", GetNumScriptEntities__16cScriptObjCamera);

#ifdef SKIP_ASM
int cScriptObjCamera::GetNumScriptEntities()
{
    return 0;
}
#endif
