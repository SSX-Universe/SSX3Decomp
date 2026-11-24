#include "common.h"
#include "scripter/scriptobj.h"

INCLUDE_ASM("scripter/scriptobj", __13cScriptObjecti);

INCLUDE_ASM("scripter/scriptobj", _$_13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", InitScriptObject__13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", DeInitScriptObject__13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", PauseObjScript__13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", ResumeObjScript__13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", OnStartObjectUse__13cScriptObjecti);
#ifdef SKIP_ASM
void cScriptObject::OnStartObjectUse(int playerId)
{
    mInUse++;
}
#endif

INCLUDE_ASM("scripter/scriptobj", OnEndObjectUse__13cScriptObjecti);
#ifdef SKIP_ASM
void cScriptObject::OnEndObjectUse(int playerId)
{
    mInUse--;
}
#endif

