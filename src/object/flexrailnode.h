#ifndef OBJECT_FLEXRAILNODE_H
#define OBJECT_FLEXRAILNODE_H

#include "common.h"
#include "object/instancenode.h"
#include "bx/replayframe.h"
#include "intersect/nash.h"

class cFlexRailNode;

// What a space node stands for. Only the values used by decompiled code are listed.
enum eSpaceNodeType {
    kSNT_FlexRail = 3, // PSP name
};

// An octree node tagged with what it stands for (PSP layout). Size 0xC.
class cTypedSpaceNode : public nash::Node {
public:
    /* 0x8 */ eSpaceNodeType type;
};

// A flex rail's node in the collision octree. Size 0x10.
class cFlexRailSpaceNode : public cTypedSpaceNode {
public:
    cFlexRailSpaceNode(cFlexRailNode* node)
    {
        FlexNode = node;
        type = kSNT_FlexRail;
    }

    /* 0xC */ cFlexRailNode* FlexNode;
};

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
    void addSpaceHash();
    void remSpaceHash();

    /* 0x50 */ t4Matrix* Mats;
    /* 0x54 */ cFlexRailSpaceNode* Node; // the rail's node in the collision octree
};

#endif /* OBJECT_FLEXRAILNODE_H */
