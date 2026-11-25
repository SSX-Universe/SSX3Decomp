#include "common.h"
#include "scripter/scriptobj.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"

INCLUDE_ASM("scripter/scriptdbobject", RemoveObjectAll__21cScriptDatabaseObject);
#ifdef SKIP_ASM
void cScriptDatabaseObject::RemoveObjectAll()
{
    for (int i = 0; i < 20; i++) {
        if (mpObjectDatabase[i] != 0) {
            RemoveObject(i);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", MarkObjectAsReserved__21cScriptDatabaseObjectii);
#ifdef SKIP_ASM
void cScriptDatabaseObject::MarkObjectAsReserved(int objID, int playerID)
{
    cScriptObject* object = mpObjectDatabase[objID];
    int numEntities = object->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        MarkEntityAsReserved(object->GetScriptEntity(i), playerID);
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", MarkObjectAsUnreserved__21cScriptDatabaseObjecti);
#ifdef SKIP_ASM
void cScriptDatabaseObject::MarkObjectAsUnreserved(int objID)
{
    cScriptObject* object = mpObjectDatabase[objID];
    int numEntities = object->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        MarkEntityAsUnreserved(object->GetScriptEntity(i));
    }
}
#endif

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

INCLUDE_ASM("scripter/scriptdbobject", GetPlayerIDByEntity__21cScriptDatabaseObjectP13cScriptEntity);
#ifdef SKIP_ASM
// The player using the entity, or -1.
int cScriptDatabaseObject::GetPlayerIDByEntity(cScriptEntity* pEntity)
{
    tScriptEntityRecord* record = &mEntityDatabase[pEntity->mDBID];
    if (record->relation != keScriptEntityRelation_InUse) {
        return -1;
    }
    return record->playerID;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", GetObject__21cScriptDatabaseObjecti);
#ifdef SKIP_ASM
cScriptObject* cScriptDatabaseObject::GetObject(int objID)
{
    return mpObjectDatabase[objID];
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", AddEntity__21cScriptDatabaseObjectiP13cScriptEntity);
#ifdef SKIP_ASM
// 87.25%: the peeled first iteration addresses record 0 through a pointer. See docs/problematic_functions.md.
// Files the entity under the object in the first free record and returns its database ID (30 when full).
int cScriptDatabaseObject::AddEntity(int objID, cScriptEntity* pEntity)
{
    int i;
    for (i = 0; i < 30; i++) {
        tScriptEntityRecord* record = &mEntityDatabase[i];
        if (record->pEntity == 0) {
            record->objID = objID;
            record->pEntity = pEntity;
            pEntity->mDBID = i;
            break;
        }
    }
    return i;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", RemoveEntity__21cScriptDatabaseObjectP13cScriptEntity);
#ifdef SKIP_ASM
// Detaches the entity if it's in use and clears its record.
bool cScriptDatabaseObject::RemoveEntity(cScriptEntity* pEntity)
{
    tScriptEntityRecord* record = &mEntityDatabase[pEntity->mDBID];
    if (record->relation == keScriptEntityRelation_InUse) {
        pEntity->DetachEntity();
    }
    record->pEntity->mDBID = -1;
    record->objID = -1;
    record->pEntity = 0;
    record->playerID = -1;
    record->relation = keScriptEntityRelation_None;
    record->reservedPlayerID = -1;
    return true;
}
#endif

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

INCLUDE_ASM("scripter/scriptdbobject", MarkEntityAsReserved__21cScriptDatabaseObjectP13cScriptEntityi);
#ifdef SKIP_ASM
void cScriptDatabaseObject::MarkEntityAsReserved(cScriptEntity* pEntity, int playerID)
{
    mEntityDatabase[pEntity->mDBID].reservedPlayerID = playerID;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", MarkEntityAsUnreserved__21cScriptDatabaseObjectP13cScriptEntity);
#ifdef SKIP_ASM
void cScriptDatabaseObject::MarkEntityAsUnreserved(cScriptEntity* pEntity)
{
    mEntityDatabase[pEntity->mDBID].reservedPlayerID = -1;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", GetAvailableEntities__21cScriptDatabaseObjectiPP13cScriptEntityi);
#ifdef SKIP_ASM
// 88.39%: register allocation differs. See docs/problematic_functions.md.
// Lists up to maxEntities entities that aren't in use and aren't reserved for another player.
int cScriptDatabaseObject::GetAvailableEntities(int playerID, cScriptEntity** pEntities, int maxEntities)
{
    int count = 0;
    tScriptEntityRecord* record = mEntityDatabase;
    for (int i = 0; i < 30 && count != maxEntities; i++, record++) {
        if (record->pEntity != 0 && record->relation != keScriptEntityRelation_InUse) {
            if (record->reservedPlayerID < 0 || record->reservedPlayerID == playerID) {
                *pEntities++ = record->pEntity;
                count++;
            }
        }
    }
    return count;
}
#endif
