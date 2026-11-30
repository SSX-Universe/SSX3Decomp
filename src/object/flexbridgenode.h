#ifndef OBJECT_FLEXBRIDGENODE_H
#define OBJECT_FLEXBRIDGENODE_H

#include "common.h"
#include "vector.h"
#include "object/instancenode.h"
#include "object/spring.h"

class cGridMesh;
class cBxReplayFrame;
struct tMakeFlexBridgeData;

// A flex bridge's saved state (PSP layout). Size 0x30.
class cFlexBridgeNodeState {
public:
    /* 0x00 */ t4Vector BottomLeftOffset;
    /* 0x10 */ t4Vector BottomRightOffset;
    /* 0x20 */ float RailHeight;
    /* 0x24 */ int TextureId;
};

// A bendable bridge: a spring strip across a grid of vertices (PSP layout, PSP size 0xB0). Only what
// decompiled code uses is declared.
class cFlexBridgeNode : public cInstanceNode, public cFlexBridgeNodeState {
public:
    void updateGrid(); // PSP name
    cFlexBridgeNode(const int id, tInstanceRecord* instance, tMakeFlexBridgeData* data);
    cFlexBridgeNode(const int id, cBxReplayFrame* data);

    void setupGrid();
    void initSpringNodes();
    virtual void updateIntersectInfo(tIntersectInfo& info);

    /* 0x50 */ cSpring Mesh;
    /* 0x78 */ cGridMesh* GridMesh;
    /* 0x7C */ t4Vector* Verts;
    char Unknown80[0x30]; // retail allocates 0xB0
};

#endif /* OBJECT_FLEXBRIDGENODE_H */
