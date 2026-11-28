#ifndef OBJECT_ANIMDELTA_H
#define OBJECT_ANIMDELTA_H

#include "common.h"
#include "object/animobject.h"

// An object animation applied as a delta.
class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int id, tObjNodeType type, tInstanceRecord* instance, const tMakeAnimObjectData* data);
    virtual ~cAnimDeltaNode();
    virtual void* getNodeState();
};

#endif /* OBJECT_ANIMDELTA_H */
