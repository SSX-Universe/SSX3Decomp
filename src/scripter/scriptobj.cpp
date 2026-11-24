#include "common.h"
#include "scripter/scriptobj.h"

INCLUDE_ASM("scripter/scriptobj", __13cScriptObjecti);

INCLUDE_ASM("scripter/scriptobj", _$_13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", InitScriptObject__13cScriptObject);

INCLUDE_ASM("scripter/scriptobj", func_002832D8);

INCLUDE_ASM("scripter/scriptobj", func_00283320);

INCLUDE_ASM("scripter/scriptobj", func_002833A8);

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

