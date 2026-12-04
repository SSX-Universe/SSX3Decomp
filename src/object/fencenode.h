#ifndef OBJECT_FENCENODE_H
#define OBJECT_FENCENODE_H

#include "common.h"
#include "object/instancenode.h"
#include "wscript/wscriptargs.h"

// A fence's replay state (PSP name and layout). Size 0x24.
class cFenceNodeState {
public:
    /* 0x00 */ tMakeFenceData FenceData;
    /* 0x10 */ float Force;
    /* 0x14 */ float ForceMax;
    /* 0x18 */ float ForceStep;
    /* 0x1C */ int NextPropTime;
    /* 0x20 */ int PrevPropTime;
};

class cGridMesh;

// A fence (PSP name and members): a cInstanceNode with a cFenceNodeState, a grid mesh and 16 vertices. Only the
// members used by decompiled code are declared. Size 0x10C on the PS2.
class cFenceNode : public cInstanceNode, public cFenceNodeState {
public:
    cFenceNode(const int id, cBxReplayFrame* data);
    virtual ~cFenceNode();
    void setupFence();

    /* 0x040 */ cGridMesh* GridMesh;
    /* 0x044 */ t3Vector Verts[16];
    /* 0x104 */ tInstanceRecord* NextInstance;
    /* 0x108 */ tInstanceRecord* PrevInstance;
};

#endif /* OBJECT_FENCENODE_H */
