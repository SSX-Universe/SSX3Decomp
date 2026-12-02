#include "common.h"
#include "object/flexbridgenode.h"
#include "object/flagnode.h"
#include "intersect/intersectinfo.h"
#include "intersect/worldinttypes.h"
#include "world/chunkresolve.h"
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

INCLUDE_ASM("object/flexbridgenode", intersect__15cFlexBridgeNodeR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
// Tests the grid as a collision mesh in the bridge's own space, then moves the hits back into the world.
int cFlexBridgeNode::intersect(cWorldIntersectType& type, tIntersectInfo* info, int max, int flags)
{
    if (!(flags & 2)) {
        return 0;
    }
    tPolyModelMesh mesh;
    int width = Mesh.Width;
    mesh.NumFaces = (width - 1) * 2;
    mesh.NumVertices = width * 2;
    mesh.Face = Faces;
    mesh.Vertex = Verts;
    mesh.Normal = FaceNorms;
    const t4Matrix* xform = getRootTransform();
    t4Matrix inverse(*xform);
    inverse.transposeInverse();
    type.Transform(inverse, 1.0f / Instance->m_fScale);
    int numHits = type.IsMeshInt(&mesh, true, info, max);
    type.UnTransform();
    for (int i = 0; i < numHits; i++) {
        info[i].Init();
        float scale = Instance->m_fScale;
        info[i].Ipos = *xform * info[i].Ipos.scale(t4Vector(scale, scale, scale, 1.0f));
        info[i].Inorm = *xform * info[i].Inorm;
        info[i].HitType = 1;
        info[i].Inst = Instance;
        info[i].Mesh = Instance->m_pModel->m_iNumMeshes - 1;
        info[i].SphTree = 0;
        info[i].Ivel = t4Vector::Zero;
        info[i].Iangvel = t4Vector::Zero;
        info[i].Stype = Instance->m_pCollideRecord->meshCollide(info[i].Mesh).SurfaceType;
    }
    return numHits;
}
#endif

INCLUDE_ASM("object/flexbridgenode", update__15cFlexBridgeNode);
#ifdef SKIP_ASM
void cFlexBridgeNode::update()
{
    Mesh.update();
    updateGrid();
}
#endif

INCLUDE_ASM("object/flexbridgenode", updateGrid__15cFlexBridgeNode);
#ifdef SKIP_ASM
// Turns each grid row about its spring node by the node's angle, recomputes the two face normals of each grid
// cell, refits the bounds to the moved vertices and hands them to the grid mesh.
void cFlexBridgeNode::updateGrid()
{
    int width = Mesh.Width;
    t4Vector rightUp = t4Vector::ZAxis * ~BottomRightOffset;
    t4Vector leftUp = t4Vector::ZAxis * ~BottomLeftOffset;
    int numVerts = width * 2;
    int numFaces = (width - 1) * 2;
    tSpringNode* node = Mesh.Nodes;
    for (int i = 0; i < width; i++) {
        float sine, cosine;
        EA::Math::fSinCos(node->O, sine, cosine);
        Verts[i] = node->P + cosine * BottomRightOffset + sine * rightUp;
        Verts[width + i] = node->P + cosine * BottomLeftOffset - sine * leftUp;
        node++;
    }
    for (int face = 0, row = 0; face < numFaces; face += 2, row++) {
        FaceNorms[face] = !((Verts[width + row + 1] - Verts[row]) % (Verts[width + row] - Verts[row]));
        FaceNorms[face + 1] = !((Verts[row + 1] - Verts[row]) % (Verts[width + row + 1] - Verts[row]));
    }
    t3Vector gridVerts[32];
    float minX = 1e10f, minY = 1e10f, minZ = 1e10f;
    float maxX = -1e10f, maxY = -1e10f, maxZ = -1e10f;
    const t4Matrix& xform = *getRootTransform();
    for (int i = 0; i < numVerts; i++) {
        gridVerts[i] = Verts[i];
        t4Vector pos = xform * Verts[i];
        minX = pos.x < minX ? pos.x : minX;
        maxX = maxX < pos.x ? pos.x : maxX;
        minY = pos.y < minY ? pos.y : minY;
        maxY = maxY < pos.y ? pos.y : maxY;
        minZ = pos.z < minZ ? pos.z : minZ;
        maxZ = maxZ < pos.z ? pos.z : maxZ;
    }
    tBoundBox oldBox = BoundBox;
    BoundBox.MinPoint = t4Vector(minX, minY, minZ, 1.0f);
    BoundBox.MaxPoint = t4Vector(maxX, maxY, maxZ, 1.0f);
    nash::Node* instance = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
    cObjectInterface::getNash()->movenode(nash::instance, instance, BoundBox, oldBox);
    GridMesh->Update(gridVerts);
}
#endif

