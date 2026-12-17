#ifndef OBJECT_FLOATRAILNODE_H
#define OBJECT_FLOATRAILNODE_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "object/flexrailnode.h"
#include "wscript/wscriptman.h"

// One floating node of a cFloatRailNode (PSP layout). Size 0x50.
struct tFloatRailNode {
    tFloatRailNode() { InstId.m_uiRID = 0xFFFFFFFF; }

    /* 0x00 */ t4Vector Force;
    /* 0x10 */ t4Vector Vel;
    /* 0x20 */ t4Vector Pos;
    /* 0x30 */ t4Vector OPos;
    /* 0x40 */ tResourceID InstId;
    /* 0x44 */ int Mesh;
};

struct tIntersectInfo;

// PSP layout. Size 0xC.
class cFloatRailNodeState {
public:
    /* 0x0 */ float LSpring;
    /* 0x4 */ float LDamp;
    /* 0x8 */ float ForceScale;
};

// A floating rail. Only what decompiled code uses is declared. Vtable 0x0048FF30.
class cFloatRailNode : public cFlexRailNode, public cFloatRailNodeState {
public:
    cFloatRailNode(tInstanceRecord* pInst, const tMakeFloatRailData* data);
    cFloatRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cFloatRailNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void updateIntersectInfo(tIntersectInfo& intInfo);
    virtual void applyForce(const tIntersectInfo& intInfo, const t4Vector& force);
    virtual void updateNodes();
    virtual void updateMats();
    virtual int getMesh(int seg);
    virtual void updateBoundBox();
    void getPosition(tFloatRailNode& node) const;

    /* 0x70 */ tFloatRailNode* Nodes; // PSP 0x6C
};

// Inline bodies (their out-of-line copies are in inline/floatrailnode_3615A8).
inline int cFloatRailNode::getMesh(int seg)
{
    return Nodes[seg].Mesh;
}

#endif /* OBJECT_FLOATRAILNODE_H */
