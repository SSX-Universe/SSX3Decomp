#ifndef OBJECT_MESHANIMNODE_H
#define OBJECT_MESHANIMNODE_H

#include "common.h"
#include "object/instancenode.h"

// The part of a mesh anim node saved in replays (PSP names). Size 0xC.
struct cMeshAnimNodeState {
    /* 0x0 */ float Life;
    /* 0x4 */ float AngVel;
    /* 0x8 */ float FadeTime;
};

// An instance whose meshes fly apart. The per-mesh arrays aren't declared yet.
class cMeshAnimNode : public cInstanceNode, public cMeshAnimNodeState {
public:
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    cMeshAnimNode(const int id, tInstanceRecord* instance, struct tMakeMeshAnimData* data, const tCollideInfo* collide,
                  cInstanceNode* parent);
    virtual ~cMeshAnimNode();
    virtual void expire(const bool runScript);
    virtual void loseFocus();

    char Unknown28[0x688]; // the per-mesh rotations, positions and velocities
    /* 0x6B0 */ int Type;
    /* 0x6B4 */ float Drag;
    /* 0x6B8 */ char Unknown6B8[0x8]; // the size retail allocates is 0x6C0
};

#endif /* OBJECT_MESHANIMNODE_H */
