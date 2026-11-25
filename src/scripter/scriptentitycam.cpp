#include "common.h"
#include "scripter/scriptentity.h"

INCLUDE_ASM("scripter/scriptentitycam", __19cScriptEntityCamera);
#ifdef SKIP_ASM
cScriptEntityCamera::cScriptEntityCamera()
{
    mSubType = 9;
    mpCamManager = 0;
}
#endif

INCLUDE_ASM("scripter/scriptentitycam", func_002830C8);

INCLUDE_ASM("scripter/scriptentitycam", func_00283180);

