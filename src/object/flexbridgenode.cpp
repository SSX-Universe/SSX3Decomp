#include "common.h"
#include "object/flexbridgenode.h"
#include "intersect/intersectinfo.h"
#include "intersect/bxnash.h"
#include "bx/replayframe.h"
#include "render/graphicsman.h"
#include "util/objectinterface.h"
#include "argb.h"
#include "eamath.h"

INCLUDE_ASM("object/flexbridgenode", __15cFlexBridgeNodeiP15tInstanceRecordP19tMakeFlexBridgeData);
#ifdef SKIP_ASM
// Sizes the spring strip from the first edge of the instance's first quad, builds the grid and lays the
// spring nodes along it.
cFlexBridgeNode::cFlexBridgeNode(const int id, tInstanceRecord* instance, tMakeFlexBridgeData* data)
    : cInstanceNode(id, ATYPE_FLEXBRIDGE, instance)
{
    TextureId = 12;
    RailHeight = 100.0f;
    t3Vector verts[4];
    t2Vector uvs[4];
    tARGB colours[4];
    cGraphicsMan::TheGraphicsMan->GetMeshQuad(Instance, 0, verts, uvs, colours);
    t3Vector edge = verts[1] - verts[0];
    Mesh.setupSpring(data, ~edge);
    setupGrid();
    initSpringNodes();
    updateGrid();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    Instance->m_iFlags = (Instance->m_iFlags & ~0x20u) | 0x40;
}
#endif

INCLUDE_ASM("object/flexbridgenode", __15cFlexBridgeNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlexBridgeNode::cFlexBridgeNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data), Mesh(data)
{
    setupGrid();
    data->read(reinterpret_cast<char*>(static_cast<cFlexBridgeNodeState*>(this)), sizeof(cFlexBridgeNodeState));
    updateGrid();
}
#endif

INCLUDE_ASM("object/flexbridgenode", _$_15cFlexBridgeNode);
#ifdef SKIP_ASM
// Frees the grid and puts the instance back in the collision tree at its own bounds.
cFlexBridgeNode::~cFlexBridgeNode()
{
    delete[] Faces;
    delete[] FaceNorms;
    delete[] Verts;
    cGraphicsMan::TheGraphicsMan->DeleteGridMesh(GridMesh);
    tBoundBox oldBox = BoundBox;
    tInstanceRecord* instance = Instance;
    BoundBox.MinPoint = t4Vector(instance->m_fvMin, 1.0f);
    BoundBox.MaxPoint = t4Vector(instance->m_fvMax, 1.0f);
    nash::Node* node = reinterpret_cast<nash::Node*>(instance); // starts with the node's links
    cObjectInterface::getNash()->movenode(nash::instance, node, BoundBox, oldBox);
}
#endif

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

#ifdef SKIP_ASM
// Pushes the spring node under the hit face (one node per two faces): the force, in the bridge's own space,
// moves it, and the force along the face normal twists it by the hit's distance across the bridge.
void cFlexBridgeNode::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
    if (info.Face >= 0) {
        const t4Matrix& xform = *getRootTransform();
        t4Vector relPos = info.Ipos - xform.getOffset();
        t4Vector across = xform * !BottomRightOffset;
        t4Vector normal = xform * FaceNorms[info.Face];
        float offset = relPos * across;
        int index = info.Face / 2;
        tSpringNode& node = Mesh.Nodes[index];
        node.F += Mesh.ForceScale * xform.invMult(force);
        node.T += Mesh.TorqueScale * (normal * force) * offset;
    }
}
#endif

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

INCLUDE_ASM("object/flexbridgenode", func_00347268);

INCLUDE_ASM("object/flexbridgenode", update__15cFlexBridgeNode);
#ifdef SKIP_ASM
void cFlexBridgeNode::update()
{
    Mesh.update();
    updateGrid();
}
#endif

INCLUDE_ASM("object/flexbridgenode", updateGrid__15cFlexBridgeNode);

