#include "common.h"
#include "scripter/scriptobj.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"

INCLUDE_ASM("scripter/scriptdbobject", func_0027D050);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D0C0);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D170);

INCLUDE_ASM("scripter/scriptdbobject", IsObjInUseByPlayer__21cScriptDatabaseObjectii);
#ifdef SKIP_ASM
// Whether any of the object's entities is in use by the player.
bool cScriptDatabaseObject::IsObjInUseByPlayer(int objID, int playerID)
{
    cScriptObject* object = mpObjectDatabase[objID];
    int numEntities = object->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        if (IsEntityInUseByPlayer(object->GetScriptEntity(i)->mDBID, playerID)) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", IsEntityInUseByPlayer__21cScriptDatabaseObjectii);
#ifdef SKIP_ASM
bool cScriptDatabaseObject::IsEntityInUseByPlayer(int entityID, int playerID)
{
    return mEntityDatabase[entityID].playerID == playerID;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", GetDatabaseObject__21cScriptDatabaseObject);
#ifdef SKIP_ASM
cScriptDatabaseObject* cScriptDatabaseObject::GetDatabaseObject()
{
    return mpDatabaseObject;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", func_0027D2F0);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D320);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D330);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D390);

INCLUDE_ASM("scripter/scriptdbobject", MarkEntityAsUsed__21cScriptDatabaseObjectP13cScriptEntityi);
#ifdef SKIP_ASM
// The entity's object is told when the first of the player's entities on it comes into use.
void cScriptDatabaseObject::MarkEntityAsUsed(cScriptEntity* pEntity, int playerID)
{
    tScriptEntityRecord* record = &mEntityDatabase[pEntity->mDBID];
    if (!IsObjInUseByPlayer(record->objID, playerID)) {
        mpObjectDatabase[record->objID]->OnStartObjectUse(playerID);
    }
    record->playerID = playerID;
    record->relation = keScriptEntityRelation_InUse;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", MarkEntityAsFree__21cScriptDatabaseObjectP13cScriptEntity);
#ifdef SKIP_ASM
// The object is told when the player no longer uses any of its entities.
void cScriptDatabaseObject::MarkEntityAsFree(cScriptEntity* pEntity)
{
    tScriptEntityRecord* record = &mEntityDatabase[pEntity->mDBID];
    int playerID = record->playerID;
    record->playerID = -1;
    record->relation = keScriptEntityRelation_None;
    if (!IsObjInUseByPlayer(record->objID, playerID)) {
        mpObjectDatabase[record->objID]->OnEndObjectUse(playerID);
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", func_0027D540);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D558);

INCLUDE_ASM("scripter/scriptdbobject", func_0027D578);
