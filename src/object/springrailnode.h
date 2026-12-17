#ifndef OBJECT_SPRINGRAILNODE_H
#define OBJECT_SPRINGRAILNODE_H

#pragma interface

#include "common.h"
#include "object/flexrailnode.h"

// One node of a spring rail (PSP layout). Size 0x60.
struct tSpringRailNode {
    tSpringRailNode() { InstId.m_uiRID = 0xFFFFFFFF; }

    /* 0x00 */ t4Vector P;
    /* 0x10 */ t4Vector V;
    /* 0x20 */ t4Vector O;
    /* 0x30 */ t4Vector W;
    /* 0x40 */ t4Vector T;
    /* 0x50 */ tResourceID InstId;
    /* 0x54 */ int Mesh;
};

struct tIntersectInfo;

// PSP layout. Size 0xC.
class cSpringRailNodeState {
public:
    /* 0x0 */ float ASpring;
    /* 0x4 */ float ADamp;
    /* 0x8 */ float TorqueScale;
};

// A sprung rail. Only what decompiled code uses is declared. Vtable 0x0048FD90.
class cSpringRailNode : public cFlexRailNode, public cSpringRailNodeState {
public:
    cSpringRailNode(tInstanceRecord* pInst, const tMakeSpringRailData* data);
    cSpringRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cSpringRailNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void updateIntersectInfo(tIntersectInfo& intInfo);
    virtual void applyForce(const tIntersectInfo& intInfo, const t4Vector& force);
    virtual void updateNodes();
    virtual void updateMats();
    virtual int getMesh(int seg);
    virtual void updateBoundBox();
    void getPosition(tSpringRailNode& node) const;

    /* 0x70 */ tSpringRailNode* Nodes; // PSP 0x6C
};

// Inline bodies (their out-of-line copies are in inline/springrailnode_3615C0).
inline int cSpringRailNode::getMesh(int seg)
{
    return Nodes[seg].Mesh;
}

#endif /* OBJECT_SPRINGRAILNODE_H */
