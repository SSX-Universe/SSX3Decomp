#ifndef OBJECT_ANIMDELTA_H
#define OBJECT_ANIMDELTA_H

#pragma interface

#include "common.h"
#include "object/animobject.h"

class cBxReplayFrame;

// An object animation applied as a delta.
class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(const int bucket, tInstanceRecord* pInstance, const struct tMakeAnimDeltaData* adata);
    cAnimDeltaNode(int id, tObjNodeType type, tInstanceRecord* instance, const tMakeAnimObjectData* data);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void* getNodeState();
    virtual void signal(int signal, float arg);
    virtual bool updateNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x6C */ float Delta;
};

// Inline bodies (their out-of-line copies are in inline/animdelta_361DE0).
inline cAnimDeltaNode::~cAnimDeltaNode()
{
}

inline void* cAnimDeltaNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}

#endif /* OBJECT_ANIMDELTA_H */
