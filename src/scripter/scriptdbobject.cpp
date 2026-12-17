#include "common.h"
#include "scripter/scriptobj.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"
#include "scripter/ssxscriptengine.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A34D8[] = "snd";
#endif

cScriptDatabaseObject* cScriptDatabaseObject::mpDatabaseObject = 0;

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A34E0[] = "buffer";
#endif

cBXScriptEngine* cBXScriptEngine::mpScriptEngine = 0;

INCLUDE_ASM("scripter/scriptdbobject", __21cScriptDatabaseObject);
#ifdef SKIP_ASM
// The database is a singleton: the newest one registers itself.
cScriptDatabaseObject::cScriptDatabaseObject()
{
    mpDatabaseObject = this;
    for (int i = 0; i < 20; i++) {
        mpObjectDatabase[i] = 0;
    }
    for (int i = 0; i < 30; i++) {
        mEntityDatabase[i].pEntity = 0;
        mEntityDatabase[i].objID = -1;
        mEntityDatabase[i].playerID = -1;
        mEntityDatabase[i].relation = keScriptEntityRelation_None;
        mEntityDatabase[i].reservedPlayerID = -1;
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", _$_21cScriptDatabaseObject);
#ifdef SKIP_ASM
cScriptDatabaseObject::~cScriptDatabaseObject()
{
    RemoveObjectAll();
    mpDatabaseObject = 0;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", AddObject__21cScriptDatabaseObjectP13cScriptObject);
#ifdef SKIP_ASM
// Stores the object in the first free slot and files its entities under it. Returns the object's ID (20
// when the database is full).
int cScriptDatabaseObject::AddObject(cScriptObject* pObject)
{
    int objID;
    for (objID = 0; objID < 20; objID++) {
        if (mpObjectDatabase[objID] == 0) {
            mpObjectDatabase[objID] = pObject;
            break;
        }
    }
    int numEntities = pObject->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        AddEntity(objID, pObject->GetScriptEntity(i));
    }
    return objID;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", RemoveObject__21cScriptDatabaseObjecti);
#ifdef SKIP_ASM
// Removes the object and all of its entities.
bool cScriptDatabaseObject::RemoveObject(int objID)
{
    cScriptObject* object = mpObjectDatabase[objID];
    if (object == 0) {
        return false;
    }
    int numEntities = object->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        RemoveEntity(object->GetScriptEntity(i));
    }
    mpObjectDatabase[objID] = 0;
    return true;
}
#endif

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
    cScriptObject* pObject = mpObjectDatabase[objID];
    int numEntities = pObject->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        MarkEntityAsReserved(pObject->GetScriptEntity(i), playerID);
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", MarkObjectAsUnreserved__21cScriptDatabaseObjecti);
#ifdef SKIP_ASM
void cScriptDatabaseObject::MarkObjectAsUnreserved(int objID)
{
    cScriptObject* pObject = mpObjectDatabase[objID];
    int numEntities = pObject->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        MarkEntityAsUnreserved(pObject->GetScriptEntity(i));
    }
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", IsObjInUseByPlayer__21cScriptDatabaseObjectii);
#ifdef SKIP_ASM
// Whether any of the object's entities is in use by the player.
bool cScriptDatabaseObject::IsObjInUseByPlayer(int objID, int playerID)
{
    cScriptObject* pObject = mpObjectDatabase[objID];
    int numEntities = pObject->GetNumScriptEntities();
    for (int i = 0; i < numEntities; i++) {
        if (IsEntityInUseByPlayer(pObject->GetScriptEntity(i)->mDBID, playerID)) {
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
// Files the entity under the object in the first free record and returns its database ID (30 when full).
int cScriptDatabaseObject::AddEntity(int objID, cScriptEntity* pScriptEntity)
{
    int entityID;
    for (entityID = 0; entityID < 30; entityID++) {
        tScriptEntityRecord* record = &mEntityDatabase[entityID];
        if (record->pEntity == 0) {
            record->objID = objID;
            record->pEntity = pScriptEntity;
            pScriptEntity->mDBID = entityID;
            break;
        }
    }
    return entityID;
}
#endif

INCLUDE_ASM("scripter/scriptdbobject", RemoveEntity__21cScriptDatabaseObjectP13cScriptEntity);
#ifdef SKIP_ASM
// Detaches the entity if it's in use and clears its record.
bool cScriptDatabaseObject::RemoveEntity(cScriptEntity* pScriptEntity)
{
    tScriptEntityRecord* record = &mEntityDatabase[pScriptEntity->mDBID];
    if (record->relation == keScriptEntityRelation_InUse) {
        pScriptEntity->DetachEntity();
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
// Lists up to maxEntities entities that aren't in use and aren't reserved for another player. The PSP build's
// shape: the record is indexed at the top of a plain 30-pass loop, the count test breaks out and each check
// continues.
int cScriptDatabaseObject::GetAvailableEntities(int playerID, cScriptEntity** ppEntityList, int maxAvailableEntities)
{
    int numAvailableEntities = 0;
    for (int i = 0; i < 30; i++) {
        tScriptEntityRecord* record = &mEntityDatabase[i];
        if (numAvailableEntities == maxAvailableEntities) {
            break;
        }
        if (record->pEntity == 0) {
            continue;
        }
        if (record->relation == keScriptEntityRelation_InUse) {
            continue;
        }
        if (record->reservedPlayerID >= 0 && record->reservedPlayerID != playerID) {
            continue;
        }
        ppEntityList[numAvailableEntities] = record->pEntity;
        numAvailableEntities++;
    }
    return numAvailableEntities;
}
#endif
