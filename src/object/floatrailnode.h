#ifndef OBJECT_FLOATRAILNODE_H
#define OBJECT_FLOATRAILNODE_H

#include "common.h"
#include "vector.h"
#include "object/flexrailnode.h"
#include "wscript/wscriptman.h"

// One floating node of a cFloatRailNode (PSP layout). Size 0x50.
struct tFloatRailNode {
    /* 0x00 */ t4Vector Force;
    /* 0x10 */ t4Vector Vel;
    /* 0x20 */ t4Vector Pos;
    /* 0x30 */ t4Vector OPos;
    /* 0x40 */ tResourceID InstId;
    /* 0x44 */ int Mesh;
};

// A floating rail. Only what decompiled code uses is declared.
class cFloatRailNode : public cFlexRailNode {
public:
    cFloatRailNode(const int id, cBxReplayFrame* data);
    virtual ~cFloatRailNode();
    virtual int getMesh(int index);

    char Unknown60[0x10]; // includes the PSP's cFloatRailNodeState floats
    /* 0x70 */ tFloatRailNode* Nodes; // PSP 0x6C
};

#endif /* OBJECT_FLOATRAILNODE_H */
