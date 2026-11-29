#include "common.h"
#include "object/flexrailnode.h"
#include "object/floatrailnode.h"
#include "object/springrailnode.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "bx/memman.h"
#include "intersect/intersectinfo.h"
#include "render/tube.h"
#include "world/world.h"
#include "world/worldcache.h"

// The rail's instance ids while a constructor gathers them: an array of these starts out invalid.
struct tUnknownRailInstId {
    tUnknownRailInstId() { Id.m_ID = 0xFFFFFFFF; }

    tResourceID Id;
};

// Grows the box to take in a point. Both rail updateBoundBox functions need it as an inline: written out in
// the loop, GCC indexes the node instead of walking a pointer to the position.
static inline void growBoundBox(tBoundBox& box, const t4Vector& point)
{
    if (point.x < box.MinPoint.x) {
        box.MinPoint.x = point.x;
    }
    if (point.y < box.MinPoint.y) {
        box.MinPoint.y = point.y;
    }
    if (point.z < box.MinPoint.z) {
        box.MinPoint.z = point.z;
    }
    if (point.x > box.MaxPoint.x) {
        box.MaxPoint.x = point.x;
    }
    if (point.y > box.MaxPoint.y) {
        box.MaxPoint.y = point.y;
    }
    if (point.z > box.MaxPoint.z) {
        box.MaxPoint.z = point.z;
    }
}

INCLUDE_ASM("object/flexrailnode", __13cFlexRailNode12tObjNodeTypeP15tInstanceRecordPC17tMakeFlexRailData);
#ifdef SKIP_ASM
cFlexRailNode::cFlexRailNode(tObjNodeType type, tInstanceRecord* instance, const tMakeFlexRailData* data)
    : cInstanceNode(1, type, instance)
{
    RailFlags = data->Flags;
    NumNodes = 0;
    for (int i = 0; i < 8; i++) {
        if (data->InstIds[i].m_ID != 0xFFFFFFFF) {
            NumNodes++;
        }
    }
    Mats = new ("FlexNodeMats", 0x20000000, 0) t4Matrix[NumNodes - 1];
    Tube = new ("Tube", 0x20000000, 0) cSimpleTube(NumNodes * 8 - 9);
}
#endif

INCLUDE_ASM("object/flexrailnode", __13cFlexRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlexRailNode::cFlexRailNode(const int id, cBxReplayFrame* data)
    : cInstanceNode(id, data)
{
    cFlexRailNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cFlexRailNodeState));
    Mats = new ("FlexNodeMats", 0x20000000, 0) t4Matrix[NumNodes - 1];
    Tube = new ("Tube", 0x20000000, 0) cSimpleTube(NumNodes * 8 - 9);
}
#endif

INCLUDE_ASM("object/flexrailnode", _$_13cFlexRailNode);
#ifdef SKIP_ASM
cFlexRailNode::~cFlexRailNode()
{
    delete[] Mats;
    delete Tube;
}
#endif

INCLUDE_ASM("object/flexrailnode", update__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::update()
{
    updateNodes();
    updateMats();
    updateSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", updateSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
// Recomputes the bounds and moves the rail's node in the collision octree to match.
void cFlexRailNode::updateSpaceHash()
{
    tBoundBox oldBox = BoundBox;
    const tBoundBox& box = BoundBox;
    updateBoundBox();
    cObjectInterface::getNash()->movenode(nash::kNodeType2, Node, box, oldBox);
}
#endif

INCLUDE_ASM("object/flexrailnode", render__13cFlexRailNode);

INCLUDE_ASM("object/flexrailnode", splineIntersect__13cFlexRailNodeRC8t4VectorN21UiRbRfP14tIntersectInfo);

INCLUDE_ASM("object/flexrailnode", writeToReplayFrame__13cFlexRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlexRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    cFlexRailNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFlexRailNodeState));
}
#endif

INCLUDE_ASM("object/flexrailnode", addSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
// 97%: retail orders the three stores differently (see docs/problematic_functions.md).
void cFlexRailNode::addSpaceHash()
{
    Node = new ("FlexRailSpaceNode", 0x20000000, 0) cFlexRailSpaceNode(this);
    cObjectInterface::getNash()->addnode(nash::kNodeType2, Node, BoundBox);
}
#endif

INCLUDE_ASM("object/flexrailnode", remSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::remSpaceHash()
{
    cObjectInterface::getNash()->remnode(nash::kNodeType2, Node, BoundBox);
    delete Node;
    Node = 0;
}
#endif

INCLUDE_ASM("object/flexrailnode", __14cFloatRailNodeP15tInstanceRecordPC18tMakeFloatRailData);
#ifdef SKIP_ASM
cFloatRailNode::cFloatRailNode(tInstanceRecord* instance, const tMakeFloatRailData* data)
    : cFlexRailNode(ATYPE_FLOATRAIL, instance, data)
{
    LSpring = data->LSpring;
    LDamp = data->LDamp;
    ForceScale = data->ForceScale;
    tUnknownRailInstId ids[8];
    int meshes[8];
    int count = 0;
    const tResourceID* id = data->InstIds;
    const int* mesh = data->Meshes;
    for (int n = 0; n < 8; n++, id++, mesh++) {
        if (id->m_ID != 0xFFFFFFFF) {
            ids[count].Id = *id;
            meshes[count] = *mesh;
            count++;
        }
    }
    Nodes = new ("FloatRailNodes", 0x20000000, 0) tFloatRailNode[NumNodes];
    for (int i = 0; i < NumNodes; i++) {
        Nodes[i].InstId = ids[i].Id;
        Nodes[i].Mesh = meshes[i];
        Nodes[i].Vel = t4Vector::Zero;
        Nodes[i].Force = t4Vector::Zero;
        getPosition(Nodes[i]);
        Nodes[i].OPos = Nodes[i].Pos;
    }
    updateMats();
    updateBoundBox();
    addSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", __14cFloatRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFloatRailNode::cFloatRailNode(const int id, cBxReplayFrame* data)
    : cFlexRailNode(id, data)
{
    cFloatRailNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cFloatRailNodeState));
    Nodes = new ("FloatRailNodes", 0x20000000, 0) tFloatRailNode[NumNodes];
    data->read(reinterpret_cast<char*>(Nodes), NumNodes * sizeof(tFloatRailNode));
    updateMats();
    updateBoundBox();
    addSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", _$_14cFloatRailNode);
#ifdef SKIP_ASM
cFloatRailNode::~cFloatRailNode()
{
    remSpaceHash();
    delete[] Nodes;
}
#endif

INCLUDE_ASM("object/flexrailnode", updateBoundBox__14cFloatRailNode);
#ifdef SKIP_ASM
void cFloatRailNode::updateBoundBox()
{
    BoundBox.MinPoint = BoundBox.MaxPoint = Nodes[0].Pos;
    for (int i = 1; i < NumNodes; i++) {
        growBoundBox(BoundBox, Nodes[i].Pos);
    }
    BoundBox.expand(200.0f);
}
#endif

INCLUDE_ASM("object/flexrailnode", getPosition__C14cFloatRailNodeR14tFloatRailNode);
#ifdef SKIP_ASM
void cFloatRailNode::getPosition(tFloatRailNode& node) const
{
    t4Matrix transform;
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(node.InstId);
    buildMeshMat(instance, node.Mesh, transform);
    node.Pos = node.OPos = transform.getOffset();
}
#endif

INCLUDE_ASM("object/flexrailnode", updateMats__14cFloatRailNode);

INCLUDE_ASM("object/flexrailnode", applyForce__14cFloatRailNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cFloatRailNode::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
    if (info.Seg >= 0) {
        Nodes[info.Seg].Force += force * (1.0f - info.T);
        Nodes[info.Seg + 1].Force += force * info.T;
    }
}
#endif

INCLUDE_ASM("object/flexrailnode", updateIntersectInfo__14cFloatRailNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cFloatRailNode::updateIntersectInfo(tIntersectInfo& info)
{
    if (info.Seg >= 0) {
        info.Ivel += Nodes[info.Seg].Vel * info.T;
        info.Ivel += Nodes[info.Seg + 1].Vel * (1.0f - info.T);
    }
}
#endif

INCLUDE_ASM("object/flexrailnode", updateNodes__14cFloatRailNode);

INCLUDE_ASM("object/flexrailnode", writeToReplayFrame__14cFloatRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFloatRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cFlexRailNode::writeToReplayFrame(data);
    cFloatRailNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFloatRailNodeState));
    data->write(reinterpret_cast<const char*>(Nodes), NumNodes * sizeof(tFloatRailNode));
}
#endif

INCLUDE_ASM("object/flexrailnode", __15cSpringRailNodeP15tInstanceRecordPC19tMakeSpringRailData);
#ifdef SKIP_ASM
cSpringRailNode::cSpringRailNode(tInstanceRecord* instance, const tMakeSpringRailData* data)
    : cFlexRailNode(ATYPE_SPRINGRAIL, instance, data)
{
    ASpring = data->ASpring;
    ADamp = data->ADamp;
    TorqueScale = data->TorqueScale;
    tUnknownRailInstId ids[8];
    int meshes[8];
    int count = 0;
    const tResourceID* id = data->InstIds;
    const int* mesh = data->Meshes;
    for (int n = 0; n < 8; n++, id++, mesh++) {
        if (id->m_ID != 0xFFFFFFFF) {
            ids[count].Id = *id;
            meshes[count] = *mesh;
            count++;
        }
    }
    Nodes = new ("SpringRailNodes", 0x20000000, 0) tSpringRailNode[NumNodes];
    for (int i = 0; i < NumNodes; i++) {
        Nodes[i].InstId = ids[i].Id;
        Nodes[i].Mesh = meshes[i];
        Nodes[i].W = t4Vector::Zero;
        Nodes[i].T = t4Vector::Zero;
        Nodes[i].O = t4Vector::Zero;
        Nodes[i].V = t4Vector::Zero;
        getPosition(Nodes[i]);
    }
    for (int j = 0; j < NumNodes - 1; j++) {
        Nodes[j].V = Nodes[j + 1].P - Nodes[j].P;
    }
    updateMats();
    updateBoundBox();
    addSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", __15cSpringRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cSpringRailNode::cSpringRailNode(const int id, cBxReplayFrame* data)
    : cFlexRailNode(id, data)
{
    cSpringRailNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cSpringRailNodeState));
    Nodes = new ("SpringRailNodes", 0x20000000, 0) tSpringRailNode[NumNodes];
    data->read(reinterpret_cast<char*>(Nodes), NumNodes * sizeof(tSpringRailNode));
    updateMats();
    addSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", _$_15cSpringRailNode);
#ifdef SKIP_ASM
cSpringRailNode::~cSpringRailNode()
{
    remSpaceHash();
    delete[] Nodes;
}
#endif

INCLUDE_ASM("object/flexrailnode", updateBoundBox__15cSpringRailNode);
#ifdef SKIP_ASM
void cSpringRailNode::updateBoundBox()
{
    BoundBox.MinPoint = BoundBox.MaxPoint = Nodes[0].P;
    for (int i = 1; i < NumNodes; i++) {
        growBoundBox(BoundBox, Nodes[i].P);
    }
    BoundBox.expand(200.0f);
}
#endif

INCLUDE_ASM("object/flexrailnode", getPosition__C15cSpringRailNodeR15tSpringRailNode);
#ifdef SKIP_ASM
void cSpringRailNode::getPosition(tSpringRailNode& node) const
{
    t4Matrix transform;
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(node.InstId);
    buildMeshMat(instance, node.Mesh, transform);
    node.P = transform.getOffset();
}
#endif

INCLUDE_ASM("object/flexrailnode", updateMats__15cSpringRailNode);

INCLUDE_RODATA("object/flexrailnode", D_0048E7C8);

INCLUDE_RODATA("object/flexrailnode", D_0048E7D8);

INCLUDE_RODATA("object/flexrailnode", D_0048E7F0);

INCLUDE_RODATA("object/flexrailnode", D_0048E808);

INCLUDE_RODATA("object/flexrailnode", D_0048E820);

INCLUDE_RODATA("object/flexrailnode", D_0048E830);

