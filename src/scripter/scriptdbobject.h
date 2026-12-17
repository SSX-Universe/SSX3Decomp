#ifndef SCRIPTER_SCRIPTDBOBJECT_H
#define SCRIPTER_SCRIPTDBOBJECT_H

#include "common.h"

class cScriptEntity;
class cScriptObject;

// The database of script objects and entities, and which players are using them. Only what decompiled
// code uses is declared.
enum eScriptEntityRelation {
    keScriptEntityRelation_None = 0,
    keScriptEntityRelation_InUse = 1,
    keScriptEntityRelation_Num = 2,
};

// What the database knows about one script entity. Size 0x14, same as the PSP build.
struct tScriptEntityRecord {
    /* 0x00 */ cScriptEntity* pEntity;
    /* 0x04 */ int objID;
    /* 0x08 */ int playerID;
    /* 0x0C */ eScriptEntityRelation relation;
    /* 0x10 */ int reservedPlayerID;
};

class cScriptDatabaseObject {
public:
    cScriptDatabaseObject();
    virtual ~cScriptDatabaseObject();
    virtual int AddObject(cScriptObject* pObject);
    virtual bool RemoveObject(int objID);
    virtual bool IsObjInUseByPlayer(int objID, int playerID);
    bool IsEntityInUseByPlayer(int entityID, int playerID);
    static cScriptDatabaseObject* GetDatabaseObject();
    void MarkEntityAsUsed(cScriptEntity* pEntity, int playerID);
    void MarkEntityAsFree(cScriptEntity* pEntity);
    int GetPlayerIDByEntity(cScriptEntity* pEntity);
    cScriptObject* GetObject(int objID);
    int AddEntity(int objID, cScriptEntity* pScriptEntity);
    bool RemoveEntity(cScriptEntity* pScriptEntity);
    void MarkEntityAsReserved(cScriptEntity* pEntity, int playerID);
    void MarkEntityAsUnreserved(cScriptEntity* pEntity);
    void RemoveObjectAll();
    void MarkObjectAsReserved(int objID, int playerID);
    void MarkObjectAsUnreserved(int objID);
    int GetAvailableEntities(int playerID, cScriptEntity** ppEntityList, int maxAvailableEntities);

    static cScriptDatabaseObject* mpDatabaseObject;

    /* 0x000 */ cScriptObject* mpObjectDatabase[20];
    /* 0x050 */ tScriptEntityRecord mEntityDatabase[30];
    // vtable pointer at 0x2A8
};

#endif /* SCRIPTER_SCRIPTDBOBJECT_H */
