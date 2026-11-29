#include "common.h"
#include "object/flexbridgenode.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("object/flexbridgenode", __15cFlexBridgeNodeiP15tInstanceRecordP19tMakeFlexBridgeData);

INCLUDE_ASM("object/flexbridgenode", __15cFlexBridgeNodeiP14cBxReplayFrame);

INCLUDE_ASM("object/flexbridgenode", _$_15cFlexBridgeNode);

INCLUDE_ASM("object/flexbridgenode", setupGrid__15cFlexBridgeNode);

INCLUDE_ASM("object/flexbridgenode", initSpringNodes__15cFlexBridgeNode);
#ifdef SKIP_ASM
// Starts each spring node halfway between the matching vertices of the first two grid rows, then records
// the two bottom corners relative to the first node.
void cFlexBridgeNode::initSpringNodes()
{
    int width = Mesh.Width;
    tSpringNode* node = Mesh.Nodes;
    for (int i = 0; i < Mesh.Width; i++) {
        node->P = Verts[i] + (Verts[width + i] - Verts[i]) * 0.5f;
        node++;
    }
    node = Mesh.Nodes;
    BottomRightOffset = Verts[0] - node->P;
    BottomLeftOffset = Verts[width] - node->P;
}
#endif

INCLUDE_ASM("object/flexbridgenode", applyForce__15cFlexBridgeNodeRC14tIntersectInfoRC8t4Vector);

INCLUDE_ASM("object/flexbridgenode", updateIntersectInfo__15cFlexBridgeNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// Adds the motion of the bridge at the point that was hit: each spring node (one per two faces) turns about
// the bridge's x axis.
// 95.35%: stack slots of the vector temporaries (see docs/problematic_functions.md).
void cFlexBridgeNode::updateIntersectInfo(tIntersectInfo& info)
{
    if (info.Face >= 0) {
        int index = info.Face / 2;
        const tSpringNode* nodes = Mesh.Nodes;
        const t4Matrix& xform = *getRootTransform();
        const tSpringNode& node = nodes[index];
        t4Vector angVel = xform * (t4Vector::XAxis * node.W), position = xform * node.P;
        t4Vector arm = info.Ipos - position;
        t4Vector velocity = xform * node.V + arm % angVel;
        info.Ivel += velocity;
        info.Iangvel += angVel;
    }
}
#endif

INCLUDE_RODATA("object/flexbridgenode", D_0048E778);

INCLUDE_RODATA("object/flexbridgenode", D_0048E788);

INCLUDE_RODATA("object/flexbridgenode", D_0048E798);

INCLUDE_RODATA("object/flexbridgenode", D_0048E7A8);

INCLUDE_RODATA("object/flexbridgenode", D_0048E7B8);

