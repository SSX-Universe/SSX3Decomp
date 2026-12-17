#ifndef INTERSECT_NASHCALLBACKS_H
#define INTERSECT_NASHCALLBACKS_H

#include "common.h"
#include "vector.h"
#include "intersect/nash.h"
#include "world/worldcache.h"
#include "object/flexrailnode.h"
#include "object/railmodifier.h"
#include "object/spline3d.h"
#include "intersect/bxnash.h"

// The callbacks and tests the world's nash queries use (PSP names and layouts). The PSP file they come from isn't
// known; cBXNash (intersect.cpp) and cOverlapList (overlaplist.cpp) run the queries, and intersect/nash holds the
// query templates instantiated for them.
class cWorldIntersectType;
struct tIntersectInfo;
struct tIntHint;
class cAIFwdDiffCache;

// Collects the instances in a cell that overlap the box (PSP names and layout). Size 0x10.
struct OverlapInstancesCallback {
    // Starts the list empty (PSP name and signature).
    OverlapInstancesCallback(const tBoundBox& b, tInstanceRecord** i, unsigned int& n,
                             unsigned int m)
        : instances(i), number(n), maximum(m), box(b)
    {
        number = 0;
    }
    void operator()(const nash::Cell& cell) const;

    /* 0x0 */ tInstanceRecord** instances;
    /* 0x4 */ unsigned int& number;
    /* 0x8 */ unsigned int maximum;
    /* 0xC */ const tBoundBox& box;
};

// Collects the patches in a cell whose bounds overlap the box (PSP names and layout). Size 0x10.
struct OverlapPatchesCallback {
    // Starts the list empty (PSP name and signature).
    OverlapPatchesCallback(const tBoundBox& b, tPatchRecord** p, unsigned int& n,
                           unsigned int m)
        : patches(p), number(n), maximum(m), box(b)
    {
        number = 0;
    }
    // Each patch record starts with its nash::Node. The PSP asserts number < maximum.
    void operator()(const nash::Cell& cell) const
    {
        for (nash::Node* node = cell.getinsidehead(nash::kNodeType1); node; node = node->getnextnode()) {
            tPatchRecord* patch = reinterpret_cast<tPatchRecord*>(node);
            if (box.isOverlaping(patch->m_fvMin, patch->m_fvMax)) {
                patches[number++] = patch;
            }
        }
    }

    /* 0x0 */ tPatchRecord** patches;
    /* 0x4 */ unsigned int& number;
    /* 0x8 */ unsigned int maximum;
    /* 0xC */ const tBoundBox& box;
};

// Collects every typed space node in a cell (PSP names and layout). Size 0x10.
struct OverlapTypedCallback {
    // Starts the list empty (PSP name and signature).
    OverlapTypedCallback(const tBoundBox& b, cTypedSpaceNode** t, unsigned int& n,
                         unsigned int m)
        : typed(t), number(n), maximum(m), box(b)
    {
        number = 0;
    }
    // The PSP asserts number < maximum.
    void operator()(const nash::Cell& cell) const
    {
        for (nash::Node* node = cell.getinsidehead(nash::kNodeType2); node; node = node->getnextnode()) {
            typed[number++] = static_cast<cTypedSpaceNode*>(node);
        }
    }

    /* 0x0 */ cTypedSpaceNode** typed;
    /* 0x4 */ unsigned int& number;
    /* 0x8 */ unsigned int maximum;
    /* 0xC */ const tBoundBox& box;
};

// Collects the instances, patches and typed space nodes in a cell (PSP names and layout). Size 0x30.
struct OverlapEverythingCallback {
    // PSP name and signature.
    OverlapEverythingCallback(const tBoundBox& b, tInstanceRecord** i, unsigned int& ni,
                              unsigned int mi, tPatchRecord** p, unsigned int& np,
                              unsigned int mp, cTypedSpaceNode** t, unsigned int& nt,
                              unsigned int mt)
        : instancecallback(b, i, ni, mi),
          patchescallback(b, p, np, mp), typedcallback(b, t, nt, mt)
    {
    }
    void operator()(const nash::Cell& cell) const
    {
        instancecallback(cell);
        patchescallback(cell);
        typedcallback(cell);
    }

    /* 0x00 */ OverlapInstancesCallback instancecallback;
    /* 0x10 */ OverlapPatchesCallback patchescallback;
    /* 0x20 */ OverlapTypedCallback typedcallback;
};

// Collects the instances and patches in a cell (PSP names and layout). Size 0x20.
struct OverlapPatchesAndInstancesCallback {
    OverlapPatchesAndInstancesCallback(const tBoundBox& box, tInstanceRecord** instances, unsigned int& numinstances,
                                       unsigned int maxinstances, tPatchRecord** patches, unsigned int& numpatches,
                                       unsigned int maxpatches)
        : instancecallback(box, instances, numinstances, maxinstances),
          patchescallback(box, patches, numpatches, maxpatches)
    {
    }
    void operator()(const nash::Cell& cell) const
    {
        instancecallback(cell);
        patchescallback(cell);
    }

    /* 0x00 */ OverlapInstancesCallback instancecallback;
    /* 0x10 */ OverlapPatchesCallback patchescallback;
};

// The nash query callback for terrain tests: collects patch and instance hits (PSP names and layout). Size 0x18.
struct TerrainCallback {
    TerrainCallback(cWorldIntersectType& it, tIntersectInfo* ii, int m, int& n, tIntHint* h,
                    cAIFwdDiffCache* f)
        : intersecttype(it), intersectinfo(ii), maxintersectinfo(m), numintersectinfo(n), hint(h),
          fwddiffcache(f)
    {
    }
    // Tests every patch, then every instance, in the cell (PSP name). Each record starts with its nash::Node.
    void operator()(const nash::Cell& cell) const
    {
        nash::Node* node;
        for (node = cell.nodesinside[1].head; node; node = node->next) { // 1: patches
            intersectpatch(reinterpret_cast<tPatchRecord*>(node));
        }
        for (node = cell.nodesinside[nash::instance].head; node; node = node->next) {
            intersectinstance(reinterpret_cast<tInstanceRecord*>(node));
        }
    }
    void intersectpatch(tPatchRecord* patch) const;
    void intersectinstance(tInstanceRecord* inst) const;

    /* 0x00 */ cWorldIntersectType& intersecttype;
    /* 0x04 */ tIntersectInfo* intersectinfo;
    /* 0x08 */ int maxintersectinfo;
    /* 0x0C */ int& numintersectinfo;
    /* 0x10 */ tIntHint* hint;
    /* 0x14 */ cAIFwdDiffCache* fwddiffcache;
};

// The nash query callback for spline tests: finds the nearest rail or spline segment hit (PSP names and layout).
// Size 0x18.
struct SplineCallback {
    SplineCallback(const t4Vector& pos, tIntersectInfo* info, unsigned int mask, bool& h, float& dist,
                   const tBoundBox& b)
        : intersectpos(pos), intersectinfo(info), splinefiltermask(mask), hit(h), intersectdist(dist), box(b)
    {
    }
    // Tests every rail, flex rail and spline segment node in the cell (defined below).
    void operator()(const nash::Cell& cell) const;

    /* 0x00 */ const t4Vector& intersectpos;
    /* 0x04 */ tIntersectInfo* intersectinfo;
    /* 0x08 */ unsigned int splinefiltermask;
    /* 0x0C */ bool& hit;
    /* 0x10 */ float& intersectdist;
    /* 0x14 */ const tBoundBox& box;
};

// The nash query callback for static object tests: collects instance hits (PSP names and layout). Size 0x14.
struct StaticObjectCallback {
    StaticObjectCallback(cWorldIntersectType& it, tIntersectInfo* ii, int m, int& n, bool r)
        : intersecttype(it), intersectinfo(ii), maxintersectinfo(m), numintersectinfo(n),
          includeridable(r)
    {
    }
    // Tests every instance in the cell (PSP name). Each record starts with its nash::Node.
    void operator()(const nash::Cell& cell) const
    {
        for (nash::Node* node = cell.nodesinside[nash::instance].head; node; node = node->next) {
            intersectinstance(reinterpret_cast<tInstanceRecord*>(node));
        }
    }
    void intersectinstance(tInstanceRecord* inst) const;

    /* 0x00 */ cWorldIntersectType& intersecttype;
    /* 0x04 */ tIntersectInfo* intersectinfo;
    /* 0x08 */ int maxintersectinfo;
    /* 0x0C */ int& numintersectinfo;
    /* 0x10 */ bool includeridable;
};

// The nash test for cells near the vertical line through a point (PSP name and layout). Size 0x4.
struct VerticalLineProximityTest {
    VerticalLineProximityTest(const t4Vector& p) : position(p)
    {
    }

    // Whether the line passes through the key's cell, grown by 0.2 of a cell on each side (PSP name). It never
    // reports the cell as inside.
    nash::ProximityResult operator()(const nash::CellKey& key) const
    {
        float size = ipow2f(key.level);
        if (position.Vector.X < (key.x - 0.2f) * size) {
            return nash::outside;
        }
        if (position.Vector.X > (key.x + 1 + 0.2f) * size) {
            return nash::outside;
        }
        if (position.Vector.Y < (key.y - 0.2f) * size) {
            return nash::outside;
        }
        if (position.Vector.Y > (key.y + 1 + 0.2f) * size) {
            return nash::outside;
        }
        return nash::crossing;
    }

    /* 0x0 */ const t4Vector& position;
};

// Tests every rail, flex rail and spline segment node in the cell (inlined into its callers: descend and
// cBXNash::splineIntersect).
inline void SplineCallback::operator()(const nash::Cell& cell) const
{
    for (nash::Node* node = cell.nodesinside[2].head; node; node = node->next) { // 2: typed space nodes
        cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
        if (typed->type == kSNT_Rail) {
            // Retail passes the box's minimum twice (as cOverlapList::splineIntersect does).
            static_cast<cRailSpaceNode*>(typed)->Rail->splineIntersect(box.MinPoint, box.MinPoint, intersectpos,
                                                                       splinefiltermask, hit, intersectdist,
                                                                       intersectinfo);
        } else if (typed->type == kSNT_FlexRail) {
            static_cast<cFlexRailSpaceNode*>(typed)->FlexNode->splineIntersect(box.MinPoint, box.MinPoint,
                                                                               intersectpos, splinefiltermask, hit,
                                                                               intersectdist, intersectinfo);
        } else if (typed->type == kSNT_SplineSegment) {
            // The world data's segment records are their own octree nodes.
            tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(typed);
            if (segment->m_Parent->m_iFlags & splinefiltermask) {
                intersect::staticSplineSegmentIntersect(segment, box, intersectpos, hit, intersectdist,
                                                        intersectinfo);
            }
        }
    }
}


#endif /* INTERSECT_NASHCALLBACKS_H */
