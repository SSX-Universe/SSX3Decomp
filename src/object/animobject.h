#ifndef OBJECT_ANIMOBJECT_H
#define OBJECT_ANIMOBJECT_H

#include "common.h"
#include "object/animnode.h"

// The saved state of an animated object node (PSP base class). Only its size is declared.
class cAnimObjectNodeState {
public:
    /* 0x00 */ char Unknown00[0x1C];
};

struct tMakeAnimObjectData;

// An animated node driven by an object animation. Only what decompiled code uses is declared.
class cAnimObjectNode : public cAnimObjectNodeState, public cAnimNode {
public:
    cAnimObjectNode(int id, tObjNodeType type, tInstanceRecord* instance, const tMakeAnimObjectData* data);
    cAnimObjectNode(const int id, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
};

#endif /* OBJECT_ANIMOBJECT_H */
