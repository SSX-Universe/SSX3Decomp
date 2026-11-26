#ifndef OBJECT_ANIMNODE_H
#define OBJECT_ANIMNODE_H

#include "common.h"
#include "object/movenode.h"

// The saved state of an animated node (PSP base class). Only its size is declared.
class cAnimNodeState {
public:
    /* 0x00 */ char Unknown00[0x14];
};

// An animated moving object. Size 0x50 on the PS2; only the members used by decompiled code are declared.
class cAnimNode : public cAnimNodeState, public cMoveNode {
public:
    cAnimNode(const int id, tObjNodeType type, tInstanceRecord* instance);
    virtual ~cAnimNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x40 */ char Unknown40[0x10];
};

#endif /* OBJECT_ANIMNODE_H */
