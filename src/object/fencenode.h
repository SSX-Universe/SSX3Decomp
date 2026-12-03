#ifndef OBJECT_FENCENODE_H
#define OBJECT_FENCENODE_H

#include "common.h"
#include "object/instancenode.h"

// A fence (PSP name). The PSP class is a cInstanceNode with a cFenceNodeState, a grid mesh and 16 vertices;
// only the replay constructor is declared here and the members are padding. Size 0x10C on the PS2.
class cFenceNode : public cInstanceNode {
public:
    cFenceNode(const int id, cBxReplayFrame* data);

    /* 0x1C */ char Unknown1C[0xF0];
};

#endif /* OBJECT_FENCENODE_H */
