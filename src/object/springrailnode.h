#ifndef OBJECT_SPRINGRAILNODE_H
#define OBJECT_SPRINGRAILNODE_H

#include "common.h"
#include "object/flexrailnode.h"

// One node of a spring rail (PSP layout). Size 0x60.
struct tSpringRailNode {
    /* 0x00 */ t4Vector P;
    /* 0x10 */ t4Vector V;
    /* 0x20 */ t4Vector O;
    /* 0x30 */ t4Vector W;
    /* 0x40 */ t4Vector T;
    /* 0x50 */ tResourceID InstId;
    /* 0x54 */ int Mesh;
};

// A flex rail held by springs. Only what decompiled code uses is declared.
class cSpringRailNode : public cFlexRailNode {
public:
    cSpringRailNode(const int id, cBxReplayFrame* data);
    virtual int getMesh(int index);

    /* 0x60 */ float ASpring; // the PSP build's cSpringRailNodeState, with ADamp and TorqueScale
    /* 0x64 */ float ADamp;
    /* 0x68 */ float TorqueScale;
    /* 0x6C */ char Unknown6C[0x4];
    /* 0x70 */ tSpringRailNode* Nodes;
};

#endif /* OBJECT_SPRINGRAILNODE_H */
