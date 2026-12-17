#include "common.h"
#include "intersect/overlaplist.h"
#include "intersect/intersectinfo.h"
#include "intersect/bxnash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/worldinttypes.h"
#include "intersect/intersectorder.h"
#include "eamath.h"
#include "world/worldcache.h"
#include "object/flexrailnode.h"
#include "object/railmodifier.h"
#include "object/spline3d.h"

INCLUDE_ASM("intersect/overlaplist", __cl__C24OverlapInstancesCallbackRCQ24nash4Cell);
#ifdef SKIP_ASM
// Adds each instance in the cell whose bounds overlap the box: its own bounds when flag 0x20 is set, else (flag
// 0x40) its active node's, if that node has any. Each instance record starts with its nash::Node. The PSP asserts
// number < maximum before each add.
void OverlapInstancesCallback::operator()(const nash::Cell& cell) const
{
    for (nash::Node* node = cell.nodesinside[nash::instance].head; node; node = node->next) {
        tInstanceRecord* inst = reinterpret_cast<tInstanceRecord*>(node);
        if (inst->m_iFlags & 0x20) {
            if (box.isOverlaping(inst->m_fvMin, inst->m_fvMax)) {
                instances[number++] = inst;
            }
        } else if (inst->m_iFlags & 0x40) {
            if (inst->m_pActiveNode->hasBoundBox() && box.isOverlaping(*inst->m_pActiveNode->getBoundBox())) {
                instances[number++] = inst;
            }
        }
    }
}
#endif

INCLUDE_ASM("intersect/overlaplist", getinstances__12cOverlapListRC9tBoundBox);
#ifdef SKIP_ASM
// Collects the instances in the box (PSP name).
void cOverlapList::getinstances(const tBoundBox& box)
{
    deletecount = nash->getdeletecount();
    OverlapInstancesCallback callback(box, instances, numinstances, 64);
    nash->intersect(callback, box);
    numpatches = 0xFFFFFFFF; // not collected
    numtyped = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("intersect/overlaplist", gettyped__12cOverlapListRC9tBoundBox);
#ifdef SKIP_ASM
// Collects the typed space nodes in the box (PSP name).
void cOverlapList::gettyped(const tBoundBox& box)
{
    deletecount = nash->getdeletecount();
    OverlapTypedCallback callback(box, typed, numtyped, 512);
    nash->intersect(callback, box);
    numpatches = 0xFFFFFFFF; // not collected
    numinstances = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("intersect/overlaplist", getpatchesandinstances__12cOverlapListRC9tBoundBox);
#ifdef SKIP_ASM
// Collects the instances and patches in the box (PSP name).
void cOverlapList::getpatchesandinstances(const tBoundBox& box)
{
    deletecount = nash->getdeletecount();
    OverlapPatchesAndInstancesCallback callback(box, instances, numinstances, 64, patches, numpatches, 64);
    nash->intersect(callback, box);
    numtyped = 0xFFFFFFFF; // not collected
}
#endif

INCLUDE_ASM("intersect/overlaplist", geteverything__12cOverlapListRC9tBoundBox);
#ifdef SKIP_ASM
// Collects the instances, patches and typed space nodes in the box (PSP name).
void cOverlapList::geteverything(const tBoundBox& box)
{
    deletecount = nash->getdeletecount();
    OverlapEverythingCallback callback(box, instances, numinstances, 64, patches, numpatches, 64, typed, numtyped,
                                       512);
    nash->intersect(callback, box);
}
#endif

INCLUDE_ASM("intersect/overlaplist", terrainIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoiP8tIntHint);
#ifdef SKIP_ASM
int cOverlapList::terrainIntersect(cWorldIntersectType& inttype, tIntersectInfo* intersectinfo, int maxintersectinfo, tIntHint* hint)
{
    int numintersectinfo = 0;
    for (unsigned int i = 0; i < numpatches; i++) {
        tPatchRecord* patch = patches[i];
        if ((patch->m_sSurfaceFlags & 0x41) != 0x41 || !inttype.IsInBox(patch->m_fvMin, patch->m_fvMax)) {
            continue;
        }

        t2Vector uv;
        t4Vector point;
        t4Vector normal;
        tAIFwdDiff* diff;
        float dist;
        nash->TheAIFwdDiffCache->GetFwdDiff(*patch, &diff);
        if (!inttype.IsPatchInt(patch, diff, point, normal, dist, uv, hint)) {
            continue;
        }
        intersectinfo[numintersectinfo].Init();
        intersectinfo[numintersectinfo].Ipos = point;
        intersectinfo[numintersectinfo].Inorm = normal;
        intersectinfo[numintersectinfo].Stype = patch->m_sSurfaceType;
        intersectinfo[numintersectinfo].Patch = patch;
        intersectinfo[numintersectinfo].Iparam = dist;
        intersectinfo[numintersectinfo].u = uv.Vector.X;
        intersectinfo[numintersectinfo].v = uv.Vector.Y;
        numintersectinfo++;
    }
    for (unsigned int j = 0; j < numinstances; j++) {
        tInstanceRecord* inst = instances[j];
        if (inst->m_pCollideRecord == 0) {
            continue;
        }
        if (inst->m_iFlags & 0x20) {
            if (inttype.IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                numintersectinfo += intersect::instanceIntersect(inttype, inst, &intersectinfo[numintersectinfo], maxintersectinfo - numintersectinfo, 2);
            }
        } else if (inst->m_iFlags & 0x40) {
            if (inst->m_pActiveNode != 0 && inst->m_pActiveNode->hasBoundBox()) {
                const tBoundBox* box = inst->m_pActiveNode->getBoundBox();
                if (inttype.IsInBox(box->MinPoint, box->MaxPoint)) {
                    numintersectinfo += intersect::instanceIntersect(inttype, inst, &intersectinfo[numintersectinfo], maxintersectinfo - numintersectinfo, 2);
                }
            }
        }
    }
    return numintersectinfo;
}
#endif

INCLUDE_ASM("intersect/overlaplist", terrainIntersect__12cOverlapListR19cWorldIntersectTypeR14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
float cOverlapList::terrainIntersect(cWorldIntersectType& w, tIntersectInfo& ti, tIntHint* hint)
{
    tIntersectInfo hits[64];
    int count = terrainIntersect(w, hits, 64, hint);
    if (count == 0) {
        return -1.0f;
    }

    int best = 0;
    float ideal = w.GetIdealParam();
    float bestDist = EA::Math::fAbs(hits[0].Iparam - ideal);
    for (int i = 1; i < count; i++) {
        float dist = EA::Math::fAbs(hits[i].Iparam - ideal);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        } else if (dist == bestDist) {
            if (orderIntersectInfo(hits[i], hits[best])) {
                best = i;
            }
        }
    }
    ti = hits[best];
    return ti.Iparam;
}
#endif

INCLUDE_ASM("intersect/overlaplist", staticObjectIntersect__12cOverlapListR19cWorldIntersectTypeP14tIntersectInfoib);
#ifdef SKIP_ASM
int cOverlapList::staticObjectIntersect(cWorldIntersectType& intersecttype, tIntersectInfo* intersectinfo, int maxintersectinfo, bool includeridable)
{
    int count = 0;
    int flags = 1;
    if (includeridable) {
        flags = 2;
    }
    for (unsigned int i = 0; i < numinstances; i++) {
        tInstanceRecord* inst = instances[i];
        if (inst->m_iFlags & 0x20) {
            if (intersecttype.IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                count += intersect::instanceIntersect(intersecttype, inst, &intersectinfo[count], maxintersectinfo - count, flags);
            }
        } else if (inst->m_iFlags & 0x40) {
            if (inst->m_pActiveNode->hasBoundBox()) {
                const tBoundBox* box = inst->m_pActiveNode->getBoundBox();
                if (intersecttype.IsInBox(box->MinPoint, box->MaxPoint)) {
                    count += intersect::instanceIntersect(intersecttype, inst, &intersectinfo[count], maxintersectinfo - count, flags);
                }
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("intersect/overlaplist", splineIntersect__12cOverlapListRC8t4VectorP14tIntersectInfoUif);
#ifdef SKIP_ASM
int cOverlapList::splineIntersect(const t4Vector& bpos, tIntersectInfo* intInfo, unsigned int splinefiltermask, float testRadius)
{
    bool hit = false;
    float intersectdist = 0.0f;
    tBoundBox box(bpos);
    box.expand(testRadius);
    for (unsigned int i = 0; i < numtyped; i++) {
        cTypedSpaceNode* node = typed[i];
        if (node->type == kSNT_Rail) {
            // Retail passes the box's minimum twice.
            static_cast<cRailSpaceNode*>(node)->Rail->splineIntersect(box.MinPoint, box.MinPoint, bpos, splinefiltermask, hit,
                                                                      intersectdist, intInfo);
        } else if (node->type == kSNT_FlexRail) {
            static_cast<cFlexRailSpaceNode*>(node)->FlexNode->splineIntersect(box.MinPoint, box.MinPoint, bpos,
                                                                              splinefiltermask, hit, intersectdist, intInfo);
        } else if (node->type == kSNT_SplineSegment) {
            // The world data's segment records are their own octree nodes.
            tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(node);
            if (segment->m_Parent->m_iFlags & splinefiltermask) {
                intersect::staticSplineSegmentIntersect(segment, box, bpos, hit, intersectdist, intInfo);
            }
        }
    }
    return hit;
}
#endif
