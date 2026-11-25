#ifndef OBJECT_FLOATINGNODE_H
#define OBJECT_FLOATINGNODE_H

#include "common.h"
#include "vector.h"
#include "object/instancenode.h"

struct t4Matrix;
struct tMakeFloatingData;

// The bounding box of a floating node's instance and its radius. Size 0x30.
struct tFloatBoundBoxInfo {
    /* 0x00 */ tBoundBox BoundBox;
    /* 0x20 */ float Radius;
};

// An object that floats on water. Derives from cMoveNode (a cInstanceNode with a modifier block) and
// cFloatingNodeState (at 0x2C on PS2). Only the members used by decompiled code are declared.
class cFloatingNode : public cInstanceNode {
public:
    cFloatingNode(const int id, tInstanceRecord* instance, tMakeFloatingData* data);

    void initInfo();

    /* 0x1C */ char Unknown1C[0x58];
    /* 0x74 */ t4Matrix* AnimMats;
    /* 0x78 */ tFloatBoundBoxInfo* Info;
};

#endif /* OBJECT_FLOATINGNODE_H */
