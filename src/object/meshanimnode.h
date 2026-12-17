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

// An instance whose meshes fly apart (PSP layout).
class cMeshAnimNode : public cInstanceNode, public cMeshAnimNodeState {
public:
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    cMeshAnimNode(const int bucket, tInstanceRecord* pInstance, struct tMakeMeshAnimData* mdata, const tCollideInfo* tc,
                  cInstanceNode* pOldNode);
    cMeshAnimNode(const int bucket, cBxReplayFrame* data);
    virtual ~cMeshAnimNode();
    virtual void expire(const bool runscript);
    virtual void loseFocus();
    virtual void render();
    void init();
    void update();

    /* 0x030 */ tQuaternion Qrot[24]; // per-mesh rotations
    /* 0x1B0 */ t4Vector Axis[24];
    /* 0x330 */ float Angle[24];
    /* 0x390 */ t4Vector Disperse;
    /* 0x3A0 */ t4Vector InitVel;
    /* 0x3B0 */ t4Vector Pos[24];
    /* 0x530 */ t4Vector Vel[24];
    /* 0x6B0 */ int Type;
    /* 0x6B4 */ float Drag;
    /* 0x6B8 */ char Unknown6B8[0x8]; // the size retail allocates is 0x6C0
};

#endif /* OBJECT_MESHANIMNODE_H */
