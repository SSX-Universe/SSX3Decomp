#include "common.h"
#include "object/flexbridgenode.h"
#include "object/flagnode.h"
#include "intersect/intersectinfo.h"
#include "intersect/bxnash.h"
#include "bx/replayframe.h"
#include "render/graphicsman.h"
#include "util/objectinterface.h"
#include "argb.h"
#include "eamath.h"
#include "bx/memman.h"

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
#ifdef SKIP_ASM
// Builds a two-row grid across the instance's first quad: each row runs from one corner to the next, with
// the UVs and colours spread the same way, then pads the bounds and lists two triangles per grid cell.
void cFlexBridgeNode::setupGrid()
{
    cGraphicsMan* graphicsMan = cGraphicsMan::TheGraphicsMan;
    int width = Mesh.Width;
    int numFaces = (width - 1) * 2;
    int numVerts = width * 2;
    GridMesh = graphicsMan->CreateGridMesh(width, 2, 0x20000000);
    Verts = new ("BridgeVerts", 0x20000000, 0) t4Vector[numVerts];
    FaceNorms = new ("BridgeNorms", 0x20000000, 0) t4Vector[numVerts];
    Faces = new ("BridgeFaces", 0x20000000, 0) unsigned char[numFaces * 3];
    t3Vector verts[4];
    t2Vector uvs[4];
    tARGB colours[4];
    t2Vector* gridUVs = new ("TempBridgeUVs", 0x100, 0) t2Vector[numVerts];
    tARGB* gridColours = new ("TempBridgeRGBs", 0x100, 0) tARGB[numVerts];
    graphicsMan->GetMeshQuad(Instance, 0, verts, uvs, colours);
    for (int i = 0; i < width; i++) {
        float f = static_cast<float>(i);
        float step = 1.0f / static_cast<float>(width - 1);
        Verts[i] = t4Vector(verts[0] + (verts[1] - verts[0]) * f * step, 1.0f);
        Verts[width + i] = t4Vector(verts[2] + (verts[3] - verts[2]) * f * step, 1.0f);
        gridUVs[i] = uvs[0] + (uvs[1] - uvs[0]) * f * step;
        gridUVs[width + i] = uvs[2] + (uvs[3] - uvs[2]) * f * step;
        gridColours[i].A = 1.0f;
        gridColours[i].R = colours[0].R + (colours[1].R - colours[0].R) * f * step;
        gridColours[i].G = colours[0].G + (colours[1].G - colours[0].G) * f * step;
        gridColours[i].B = colours[0].B + (colours[1].B - colours[0].B) * f * step;
        gridColours[width + i].A = 1.0f;
        gridColours[width + i].R = colours[2].R + (colours[3].R - colours[2].R) * f * step;
        gridColours[width + i].G = colours[2].G + (colours[3].G - colours[2].G) * f * step;
        gridColours[width + i].B = colours[2].B + (colours[3].B - colours[2].B) * f * step;
    }
    GridMesh->Update(verts, gridColours, gridUVs);
    delete[] gridUVs;
    delete[] gridColours;
    tInstanceRecord* instance = Instance;
    BoundBox.MinPoint = t4Vector(instance->m_fvMin, 1.0f);
    BoundBox.MaxPoint = t4Vector(instance->m_fvMax, 1.0f);
    tBoundBox oldBox = BoundBox;
    t4Vector pad(100.0f, 100.0f, 100.0f, 0.0f);
    BoundBox.MinPoint -= pad;
    BoundBox.MaxPoint += pad;
    nash::Node* node = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
    cObjectInterface::getNash()->movenode(nash::instance, node, BoundBox, oldBox);
    int vert = 0;
    int index = 0;
    for (int face = 0; face < numFaces - 1; face += 2) {
        Faces[index + 0] = vert;
        Faces[index + 1] = vert + width;
        Faces[index + 2] = vert + 1;
        Faces[index + 3] = vert + width;
        Faces[index + 4] = vert + width + 1;
        Faces[index + 5] = vert + 1;
        index += 6;
        vert++;
    }
}
#endif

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

