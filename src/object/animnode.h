#ifndef OBJECT_ANIMNODE_H
#define OBJECT_ANIMNODE_H

#include "common.h"
#include "object/movenode.h"

class cMeshAnimFrame;

// The saved state of an animated node (PSP base class and names; the PS2 bool is 4 bytes).
class cAnimNodeState {
public:
    /* 0x00 */ float CurrTime;
    /* 0x04 */ float CacheTime;
    /* 0x08 */ float FrameStart;
    /* 0x0C */ float FrameEnd;
    /* 0x10 */ bool MeshVelocityDirty;
};

// An animated moving object. Size 0x50 on the PS2; only the members used by decompiled code are declared.
class cAnimNode : public cAnimNodeState, public cMoveNode {
public:
    cAnimNode(const int id, tObjNodeType type, tInstanceRecord* instance);
    cAnimNode(const int id, cBxReplayFrame* data);
    virtual ~cAnimNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    void cacheFrame();
    void setAnimMeshCache();

    /* 0x40 */ int NumAnimMeshes;
    /* 0x44 */ t4Matrix* AnimMats;
    /* 0x48 */ cMeshAnimFrame* AnimFrames;
    /* 0x4C */ char* MeshVelocity; // 0x20 bytes per mesh
};

#endif /* OBJECT_ANIMNODE_H */
