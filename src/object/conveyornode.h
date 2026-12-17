#ifndef OBJECT_CONVEYORNODE_H
#define OBJECT_CONVEYORNODE_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "object/instancenode.h"

struct tMakeConveyorData;

// A conveyor belt's saved state (PSP layout). Size 0x2C.
struct cConveyorNodeState {
    /* 0x0 */ float Vel;
    /* 0x4 */ char Rotate[24];
    /* 0x1C */ t2Vector UVScroll;
    /* 0x24 */ t2Vector UV;
};

// A conveyor belt instance (PSP names). Only the overrides in the PSP build are declared, in its order.
class cConveyorNode : public cInstanceNode, public cConveyorNodeState {
public:
    virtual ~cConveyorNode();
    cConveyorNode(const int bucket, tInstanceRecord* pInst, tMakeConveyorData* tdata);
    cConveyorNode(const int bucket, cBxReplayFrame* data);

    void update();
    virtual void render();
    virtual void* getNodeState();
    virtual void updateIntersectInfo(tIntersectInfo& intInfo);
    virtual void writeToReplayFrame(cBxReplayFrame* data);
};

// Inline bodies (their out-of-line copies are in inline/conveyornode_361500).
inline cConveyorNode::~cConveyorNode()
{
}

inline void* cConveyorNode::getNodeState()
{
    return static_cast<cConveyorNodeState*>(this);
}

#endif /* OBJECT_CONVEYORNODE_H */
