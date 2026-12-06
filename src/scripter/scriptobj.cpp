#include "common.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"
#include "scripter/scriptobj.h"

INCLUDE_ASM("scripter/scriptobj", __13cScriptObjecti);
#ifdef SKIP_ASM
cScriptObject::cScriptObject(int objType)
{
    mObjType = objType;
    mObjID = -1;
    mInUse = 0;
}
#endif

INCLUDE_ASM("scripter/scriptobj", _$_13cScriptObject);
#ifdef SKIP_ASM
// Leaves the script database if the object is still registered.
cScriptObject::~cScriptObject()
{
    if (mObjID != -1 && mObjID != 0) {
        DeInitScriptObject();
        mObjID = -1;
    }
}
#endif

INCLUDE_ASM("scripter/scriptobj", InitScriptObject__13cScriptObject);
#ifdef SKIP_ASM
// Adds this object to the script database, which gives it its ID.
void cScriptObject::InitScriptObject()
{
    mObjID = cScriptDatabaseObject::GetDatabaseObject()->AddObject(this);
}
#endif

INCLUDE_ASM("scripter/scriptobj", DeInitScriptObject__13cScriptObject);
#ifdef SKIP_ASM
// Takes this object out of the script database.
void cScriptObject::DeInitScriptObject()
{
    cScriptDatabaseObject::GetDatabaseObject()->RemoveObject(mObjID);
    mObjID = -1;
}
#endif

INCLUDE_ASM("scripter/scriptobj", PauseObjScript__13cScriptObject);
#ifdef SKIP_ASM
void cScriptObject::PauseObjScript()
{
    int numEntities = GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        GetScriptEntity(i)->PauseEntityScript();
    }
}
#endif

INCLUDE_ASM("scripter/scriptobj", ResumeObjScript__13cScriptObject);
#ifdef SKIP_ASM
void cScriptObject::ResumeObjScript()
{
    int numEntities = GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        GetScriptEntity(i)->ResumeEntityScript();
    }
}
#endif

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

INCLUDE_RODATA("scripter/scriptobj", _vt$13cScriptObject);

