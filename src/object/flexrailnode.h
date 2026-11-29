#ifndef OBJECT_FLEXRAILNODE_H
#define OBJECT_FLEXRAILNODE_H

#include "common.h"
#include "object/instancenode.h"
#include "bx/replayframe.h"
#include "intersect/nash.h"

class cFlexRailNode;
class cSimpleTube;
struct tIntersectInfo;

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

// What a rail is made from (PSP layout; the PSP names the arrays InstId1-8 and Mesh1-8). Size 0x48.
struct tMakeFlexRailData {
    /* 0x00 */ tResourceID InstId;
    /* 0x04 */ tResourceID InstIds[8];
    /* 0x24 */ int Meshes[8];
    /* 0x44 */ int Flags;
};

// PSP layouts. Size 0x54.
struct tMakeFloatRailData : tMakeFlexRailData {
    /* 0x48 */ float LSpring;
    /* 0x4C */ float LDamp;
    /* 0x50 */ float ForceScale;
};

struct tMakeSpringRailData : tMakeFlexRailData {
    /* 0x48 */ float ASpring;
    /* 0x4C */ float ADamp;
    /* 0x50 */ float TorqueScale;
};

// A bendable rail. Only what decompiled code uses is declared; updateNodes and updateMats are its own
// first two virtuals (vtable 0x004900D0, slots 47 and 48).
class cFlexRailNode : public cInstanceNode, public cFlexRailNodeState {
public:
    cFlexRailNode(tObjNodeType type, tInstanceRecord* instance, const tMakeFlexRailData* data);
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
    /* 0x58 */ cSimpleTube* Tube;
};

#endif /* OBJECT_FLEXRAILNODE_H */
