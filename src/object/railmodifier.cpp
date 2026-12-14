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
#include "eamath.h"
#include "intersect/intersectinfo.h"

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
static inline tBoundBox func_unknownInstanceBox(const tInstanceRecord* instance)
{
    tBoundBox box(instance->m_fvMin, instance->m_fvMax);
    return box;
}

// Attaches the rail to the instance and takes its spline's segments out of the collision tree.
cRailModifier::cRailModifier(const tAddRailData& data, tInstanceRecord* instance)
{
    Next = 0;
    Prev = 0;
    Instance = instance;
    SplineId = data.SplineId;
    Mesh = data.Mesh;
    if (!Instance->m_pActiveNode->hasBoundBox()) {
        BoundBox = func_unknownInstanceBox(Instance);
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

static inline t4Matrix animscalemult(const t4Matrix& local, const t4Vector& scale, const t4Matrix& parent)
{
    t4Matrix scaled;
    *reinterpret_cast<t4Vector*>(scaled.Unknown00[0]) = parent.getXAxis();
    *reinterpret_cast<t4Vector*>(scaled.Unknown00[1]) = parent.getYAxis();
    *reinterpret_cast<t4Vector*>(scaled.Unknown00[2]) = parent.getZAxis();
    t4Vector scaledOffset;
    t4Vector offset = parent.getOffset();
    scaledOffset.x = offset.x * scale.x;
    scaledOffset.y = offset.y * scale.y;
    scaledOffset.z = offset.z * scale.z;
    scaledOffset.w = offset.w * scale.w;
    scaled.setOffset(scaledOffset);
    return local * scaled;
}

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
        int mesh = Mesh;
        XForm = *meshes[mesh].m_MeshMatrix.m_pMatrix;
        {
            t4Vector scaledOffset;
            t4Vector offset = XForm.getOffset();
            scaledOffset.x = offset.x * scaleVec.x;
            scaledOffset.y = offset.y * scaleVec.y;
            scaledOffset.z = offset.z * scaleVec.z;
            scaledOffset.w = offset.w * scaleVec.w;
            XForm.setOffset(scaledOffset);
        }
        int parent = meshes[mesh].m_iParentID;
        while (parent != -1) {
            XForm = animscalemult(XForm, scaleVec, *meshes[parent].m_MeshMatrix.m_pMatrix);
            parent = meshes[parent].m_iParentID;
        }
        XForm = XForm * Instance->m_fmTransform;
    }
    XForm.transposeInverse();
    Node = new ("RailNode", 0x20000000, 0) cRailSpaceNode;
    Node->Rail = this;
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
#ifdef SKIP_ASM
// Finds the point of the rail's spline nearest to point. Each segment's cubic is taken through the rail's transform,
// sampled at five points (the nearest point on each chord between them), then narrowed by a golden-section search
// around the best sample. A hit closer than dist (or the first one) is recorded in info. minPos and maxPos are not
// used.
void cRailModifier::splineIntersect(const t4Vector& minPos, const t4Vector& maxPos, const t4Vector& point,
                                    unsigned int flags, bool& hit, float& dist, tIntersectInfo* info)
{
    tSplineRecord* spline = cObjectInterface::getWorld()->getSplineResource(SplineId);
    if (!(spline->m_iFlags & flags)) {
        return;
    }
    t4Matrix invMat;
    getInvMat(invMat);
    tSplineSegmentRecord* seg = reinterpret_cast<tSplineSegmentRecord*>(spline->mpStartSegment);
    for (int i = 0; i < spline->mNumSegments; i++) {
        float tLo = 0.0f;
        float tHi = 1.0f;
        t4Vector pos;
        t4Vector next;
        t4Vector chord;
        t4Matrix segMat(seg->m_fmBasisMat * invMat);

        // The chord samples.
        pos = splineEval(segMat, tLo);
        float best = ~(point - pos);
        int bestIdx = 0;
        int k;
        for (k = 1; k < 5; k++) {
            next = splineEval(segMat, k * 0.25f);
            chord = next - pos;
            float s = bracket(0.0f, ((point - pos) * chord) / (chord * chord), 1.0f);
            chord = pos + s * chord;
            float d = ~(point - chord);
            if (d < best) {
                best = d;
                bestIdx = k;
            }
            pos = next;
        }

        // The golden-section search over the samples either side of the best one.
        const float minx[5] = {0.0f, 0.0f, 0.0f, 0.25f, 0.25f};
        const float maxx[5] = {0.75f, 0.75f, 1.0f, 1.0f, 1.0f};
        tLo = minx[bestIdx];
        tHi = maxx[bestIdx];
        float tc = tLo + (tHi - tLo) * 0.381966f;
        float td = tLo + (tHi - tLo) * 0.618034f;
        pos = splineEval(segMat, tLo);
        float fa = ~(pos - point);
        pos = splineEval(segMat, tc);
        float fc = ~(pos - point);
        pos = splineEval(segMat, td);
        float fd = ~(pos - point);
        float t = td;
        float d = fd;
        pos = splineEval(segMat, tHi);
        float fb = ~(pos - point);
        for (k = 0; k < 24; k++) {
            if (EA::Math::fAbs(tHi - tLo) <= 0.0005f) {
                break;
            }
            if (fd < fc) {
                tLo = tc;
                tc = td;
                td = tc * 0.618034f + tHi * 0.381966f;
                pos = splineEval(segMat, td);
                float probe = ~(pos - point);
                fc = fd;
                fd = probe;
                t = td;
                d = fd;
            } else {
                tHi = td;
                td = tc;
                tc = td * 0.618034f + tLo * 0.381966f;
                pos = splineEval(segMat, tc);
                float probe = ~(pos - point);
                fd = fc;
                fc = probe;
                t = tc;
                d = fc;
            }
        }

        if (!hit || d < dist) {
            hit = true;
            dist = d;
            info->Init();
            info->Ipos = pos;
            info->Inorm = !splineSlope(segMat, t);
            info->Stype = spline->m_eSurfaceType;
            info->Inst = Instance;
            info->Mesh = Mesh;
            info->T = t;
            info->Spline = spline;
            info->Patch = 0;
        }
        seg = seg->m_NextSeg;
    }
}
#endif

INCLUDE_ASM("object/railmodifier", render__13cRailModifier);
#ifdef SKIP_ASM
void cRailModifier::render() {}
#endif
