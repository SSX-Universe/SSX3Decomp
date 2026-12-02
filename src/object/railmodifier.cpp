#include "common.h"
#include "object/railmodifier.h"
#include "object/instancenode.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "replay/frameptr.h"
#include "object/flexrailnode.h"
#include "bx/memman.h"
#include "world/chunkresolve.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/spline3d.h"

INCLUDE_ASM("object/railmodifier", add__9cRailLinkP9cRailLink);
#ifdef SKIP_ASM
// Inserts the link directly after this one.
void cRailLink::add(cRailLink* link)
{
    if (Next) {
        Next->Prev = link;
    }
    link->Prev = this;
    link->Next = Next;
    Next = link;
}
#endif

INCLUDE_ASM("object/railmodifier", append__9cRailLinkP9cRailLink);
#ifdef SKIP_ASM
// Links link in at the end of this list.
void cRailLink::append(cRailLink* link)
{
    cRailLink* last = this;
    while (last->Next) {
        last = last->Next;
    }
    link->Next = 0;
    link->Prev = last;
    last->Next = link;
}
#endif

INCLUDE_ASM("object/railmodifier", unlink__9cRailLink);
#ifdef SKIP_ASM
void cRailLink::unlink()
{
    if (Next) {
        Next->Prev = Prev;
    }
    if (Prev) {
        Prev->Next = Next;
    }
    Next = 0;
    Prev = 0;
}
#endif

INCLUDE_ASM("object/railmodifier", __13cRailModifierRC12tAddRailDataP15tInstanceRecord);
#ifdef SKIP_ASM
// Attaches the rail to the instance and takes its spline's segments out of the collision tree.
cRailModifier::cRailModifier(const tAddRailData& data, tInstanceRecord* instance)
{
    SplineId.m_ID = 0xFFFFFFFF;
    Next = 0;
    Prev = 0;
    Instance = instance;
    SplineId = data.SplineId;
    Mesh = data.Mesh;
    if (!Instance->m_pActiveNode->hasBoundBox()) {
        BoundBox = tBoundBox(Instance->m_fvMin, Instance->m_fvMax);
        BoundBox.expand(100.0f);
    }
    buildXform();
    updateBoundBox();
    cObjectInterface::getNash()->addnode(nash::kNodeType2, Node, BoundBox);
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(SplineId);
    tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(spline->mpStartSegment);
    for (int i = 0; i < spline->mNumSegments; i++) {
        tBoundBox box(segment->m_fvMin, segment->m_fvMax);
        cObjectInterface::getNash()->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
        segment = segment->m_NextSeg;
    }
}
#endif

INCLUDE_ASM("object/railmodifier", __13cRailModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Loads the saved state and takes the spline's segments out of the collision tree.
cRailModifier::cRailModifier(cBxReplayFrame* data)
{
    SplineId.m_ID = 0xFFFFFFFF;
    Next = 0;
    Prev = 0;
    data->read(reinterpret_cast<char*>(static_cast<cRailModifierState*>(this)), sizeof(cRailModifierState));
    Instance = data->readReplayInstance();
    buildXform();
    cObjectInterface::getNash()->addnode(nash::kNodeType2, Node, BoundBox);
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(SplineId);
    tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(spline->mpStartSegment);
    for (int i = 0; i < spline->mNumSegments; i++) {
        tBoundBox box(segment->m_fvMin, segment->m_fvMax);
        cObjectInterface::getNash()->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
        segment = segment->m_NextSeg;
    }
}
#endif

INCLUDE_ASM("object/railmodifier", _$_13cRailModifier);
#ifdef SKIP_ASM
// Puts the spline's segments back into the collision tree and takes the rail's node out.
cRailModifier::~cRailModifier()
{
    cObjectInterface::getNash()->remnode(nash::kNodeType2, Node, BoundBox);
    delete Node;
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(SplineId);
    tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(spline->mpStartSegment);
    for (int i = 0; i < spline->mNumSegments; i++) {
        tBoundBox box(segment->m_fvMin, segment->m_fvMax);
        cObjectInterface::getNash()->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
        segment = segment->m_NextSeg;
    }
    unlink();
}
#endif

INCLUDE_ASM("object/railmodifier", updateBoundBox__13cRailModifier);
#ifdef SKIP_ASM
// Takes the instance node's bounds, grown by 100 on every side.
void cRailModifier::updateBoundBox()
{
    if (Instance->m_pActiveNode->hasBoundBox()) {
        BoundBox = *Instance->m_pActiveNode->getBoundBox();
        BoundBox.expand(100.0f);
    }
}
#endif

INCLUDE_ASM("object/railmodifier", buildXform__13cRailModifier);
#ifdef SKIP_ASM
// Builds the inverse of the transform of the instance (or of one of its meshes) and makes the octree node.
void cRailModifier::buildXform()
{
    tModelRecord* model = Instance->m_pModel;
    tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    if (Mesh < 0) {
        XForm = Instance->m_fmTransform;
    } else {
        float scale = Instance->m_fScale;
        t4Vector scaleVec(scale, scale, scale, 1.0f);
        tMeshHeirarchyRecord* mesh = &meshes[Mesh];
        XForm = *mesh->m_MeshMatrix.m_pMatrix;
        t4Vector scaledOffset;
        t4Vector offset = XForm.getOffset();
        scaledOffset.x = offset.x * scaleVec.x;
        scaledOffset.y = offset.y * scaleVec.y;
        scaledOffset.z = offset.z * scaleVec.z;
        scaledOffset.w = offset.w * scaleVec.w;
        XForm.setOffset(scaledOffset);
        int parent = mesh->m_iParentID;
        while (parent != -1) {
            mesh = &meshes[parent];
            XForm = animscalemult(XForm, *mesh->m_MeshMatrix.m_pMatrix, scaleVec);
            parent = mesh->m_iParentID;
        }
        XForm = XForm * Instance->m_fmTransform;
    }
    XForm.transposeInverse();
    cRailSpaceNode* node = new ("RailNode", 0x20000000, 0) cRailSpaceNode;
    node->Rail = this;
    node->type = kSNT_Rail;
    Node = node;
}
#endif

INCLUDE_ASM("object/railmodifier", update__13cRailModifier);
#ifdef SKIP_ASM
// Recomputes the bounds and moves the rail's octree node to match.
void cRailModifier::update()
{
    tBoundBox oldBox = BoundBox;
    const tBoundBox& box = BoundBox;
    updateBoundBox();
    cObjectInterface::getNash()->movenode(nash::kNodeType2, Node, box, oldBox);
}
#endif

INCLUDE_ASM("object/railmodifier", writeToReplayFrame__13cRailModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    const cRailModifierState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailModifierState));
    data->writeReplayInstance(Instance);
}
#endif

INCLUDE_RODATA("object/railmodifier", D_0048EA60);

INCLUDE_ASM("object/railmodifier", getInvMat__13cRailModifierR8t4Matrix);
#ifdef SKIP_ASM
// The mesh's transform, taken through the rail's inverse transform.
void cRailModifier::getInvMat(t4Matrix& mat)
{
    cInstanceNode::buildMeshMat(Instance, Mesh, mat);
    mat = XForm * mat;
}
#endif

INCLUDE_ASM("object/railmodifier", splineIntersect__13cRailModifierRC8t4VectorN21UiRbRfP14tIntersectInfo);

