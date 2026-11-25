#ifndef SCRIPTER_SCRIPTDBOBJECT_H
#define SCRIPTER_SCRIPTDBOBJECT_H

#include "common.h"

class cScriptEntity;
class cScriptObject;

// The database of script objects and entities, and which players are using them. Only what decompiled
// code uses is declared.
class cScriptDatabaseObject {
public:
    virtual ~cScriptDatabaseObject();
    virtual int AddObject(cScriptObject* pObject);
    virtual bool RemoveObject(int objID);
    static cScriptDatabaseObject* GetDatabaseObject();
    void MarkEntityAsUsed(cScriptEntity* pEntity, int playerID);
    void MarkEntityAsFree(cScriptEntity* pEntity);

    static cScriptDatabaseObject* mpDatabaseObject;

    /* 0x000 */ char Unknown000[0x2A8];
    // vtable pointer at 0x2A8
};

#endif /* SCRIPTER_SCRIPTDBOBJECT_H */
