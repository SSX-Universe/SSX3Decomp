#ifndef SCRIPTER_SCRIPTDBOBJECT_H
#define SCRIPTER_SCRIPTDBOBJECT_H

#include "common.h"

class cScriptEntity;

// The database of script objects and entities, and which players are using them. Only what decompiled
// code uses is declared.
class cScriptDatabaseObject {
public:
    static cScriptDatabaseObject* GetDatabaseObject();
    void MarkEntityAsUsed(cScriptEntity* pEntity, int playerID);
    void MarkEntityAsFree(cScriptEntity* pEntity);

    static cScriptDatabaseObject* mpDatabaseObject;
};

#endif /* SCRIPTER_SCRIPTDBOBJECT_H */
