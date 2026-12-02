#ifndef OBJECT_ANIMDELTA_H
#define OBJECT_ANIMDELTA_H

#include "common.h"
#include "object/animobject.h"

class cBxReplayFrame;

// An object animation applied as a delta.
class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(const int id, tInstanceRecord* instance, const struct tMakeAnimDeltaData* data);
    cAnimDeltaNode(int id, tObjNodeType type, tInstanceRecord* instance, const tMakeAnimObjectData* data);
    cAnimDeltaNode(int id, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void* getNodeState();
    virtual void signal(int signal, float value);
    virtual bool updateNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x6C */ float Delta;
};

#endif /* OBJECT_ANIMDELTA_H */
