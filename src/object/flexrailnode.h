#ifndef OBJECT_FLEXRAILNODE_H
#define OBJECT_FLEXRAILNODE_H

#include "common.h"
#include "object/instancenode.h"
#include "bx/replayframe.h"

namespace nash {
class Node;
}

// A flex rail's saved state (PSP layout). Size 0x30.
class cFlexRailNodeState {
public:
    /* 0x00 */ int NumNodes;
    /* 0x04 */ int RailFlags;
    /* 0x10 */ tBoundBox BoundBox;
};

// A bendable rail. Only what decompiled code uses is declared; updateNodes and updateMats are its own
// first two virtuals (vtable 0x0048FD90, slots 47 and 48).
class cFlexRailNode : public cInstanceNode, public cFlexRailNodeState {
public:
    cFlexRailNode(const int id, cBxReplayFrame* data);
    virtual ~cFlexRailNode();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void updateNodes();
    virtual void updateMats();
    virtual int getMesh(int index);
    virtual void updateBoundBox();
    void updateSpaceHash();

    /* 0x50 */ t4Matrix* Mats;
    /* 0x54 */ nash::Node* Node; // the rail's node in the collision octree (cFlexRailSpaceNode in the PSP build)
};

#endif /* OBJECT_FLEXRAILNODE_H */
