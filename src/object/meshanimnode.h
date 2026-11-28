#ifndef OBJECT_MESHANIMNODE_H
#define OBJECT_MESHANIMNODE_H

#include "common.h"
#include "object/instancenode.h"

// An instance whose meshes fly apart. Its members (PSP: cMeshAnimNodeState and the per-mesh arrays) aren't
// declared yet.
class cMeshAnimNode : public cInstanceNode {
public:
    cMeshAnimNode(const int id, tInstanceRecord* instance, struct tMakeMeshAnimData* data, const tCollideInfo* collide,
                  cInstanceNode* parent);
    virtual ~cMeshAnimNode();
};

#endif /* OBJECT_MESHANIMNODE_H */
