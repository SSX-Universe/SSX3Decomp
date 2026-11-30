#include "common.h"
#include "bx/memman.h"
#include "intersect/bxnash.h"
#include "eamath.h"
#include "intersect/intersectinfo.h"
#include "intersect/worldinttypes.h"
#include "object/instancenode.h"
#include "world/worldcache.h"

// The nash query callback for terrain tests: collects patch and instance hits (PSP names and layout). Size 0x18.
struct TerrainCallback {
    TerrainCallback(cWorldIntersectType& test, tIntersectInfo* info, int max, int& num, tIntHint* hintIn,
                    cAIFwdDiffCache* cache)
        : intersecttype(test), intersectinfo(info), maxintersectinfo(max), numintersectinfo(num), hint(hintIn),
          fwddiffcache(cache)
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

// The nash query callback for static object tests: collects instance hits (PSP names and layout). Size 0x14.
struct StaticObjectCallback {
    StaticObjectCallback(cWorldIntersectType& test, tIntersectInfo* info, int max, int& num, bool ridable)
        : intersecttype(test), intersectinfo(info), maxintersectinfo(max), numintersectinfo(num),
          includeridable(ridable)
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

// The nash test for cells near the vertical line through a point (PSP name and layout). Size 0x4. Its
// operator() isn't decompiled yet.
struct VerticalLineProximityTest {
    VerticalLineProximityTest(const t4Vector& pos) : position(pos)
    {
    }

    /* 0x0 */ const t4Vector& position;
};

// True when hit a should be preferred over hit b at an equal distance: instance hits beat patch hits, then the
// lower resource ID wins (PSP name; inlined on the PS2).
static inline bool orderIntersectInfo(const tIntersectInfo& a, const tIntersectInfo& b)
{
    if (a.Inst != 0) {
        if (b.Inst == 0) {
            return true;
        }
        return a.Inst->m_RID.m_ID < b.Inst->m_RID.m_ID;
    }
    if (b.Inst != 0) {
        return false;
    }
    return a.Patch->m_RID.m_ID < b.Patch->m_RID.m_ID;
}

INCLUDE_ASM("intersect/intersect", initTheAIFwdDiffCache__7cBXNash);
#ifdef SKIP_ASM
void cBXNash::initTheAIFwdDiffCache()
{
    TheAIFwdDiffCache = new ("AIFwdDiffCache", 0, 0) cAIFwdDiffCache;
    TheAIFwdDiffCache->Init(40);
}
#endif

INCLUDE_ASM("intersect/intersect", purgeTheAIFwdDiffCache__7cBXNash);
#ifdef SKIP_ASM
void cBXNash::purgeTheAIFwdDiffCache()
{
    delete TheAIFwdDiffCache;
    TheAIFwdDiffCache = 0;
}
#endif

INCLUDE_ASM("intersect/intersect", instanceIntersect__9intersectR19cWorldIntersectTypeP15tInstanceRecordP14tIntersectInfoii);

INCLUDE_ASM("intersect/intersect", staticSplineSegmentIntersect__9intersectP20tSplineSegmentRecordRC9tBoundBoxRC8t4VectorRbRfP14tIntersectInfo);

INCLUDE_ASM("intersect/intersect", intersectpatch__C15TerrainCallbackP12tPatchRecord);
#ifdef SKIP_ASM
void TerrainCallback::intersectpatch(tPatchRecord* patch) const
{
    if ((patch->m_sSurfaceFlags & 0x41) != 0x41) {
        return;
    }
    if (!intersecttype.IsInBox(patch->m_fvMin, patch->m_fvMax)) {
        return;
    }

    t4Vector point;
    t4Vector normal;
    t2Vector uv;
    tAIFwdDiff* diff;
    float dist;
    fwddiffcache->GetFwdDiff(*patch, &diff);
    if (!intersecttype.IsPatchInt(patch, diff, point, normal, dist, uv, hint)) {
        return;
    }
    intersectinfo[numintersectinfo].Init();
    intersectinfo[numintersectinfo].Ipos = point;
    intersectinfo[numintersectinfo].Inorm = normal;
    intersectinfo[numintersectinfo].Stype = patch->m_sSurfaceType;
    intersectinfo[numintersectinfo].Patch = patch;
    intersectinfo[numintersectinfo].Iparam = dist;
    intersectinfo[numintersectinfo].u = uv.x;
    intersectinfo[numintersectinfo].v = uv.y;
    numintersectinfo++;
}
#endif

INCLUDE_ASM("intersect/intersect", intersectinstance__C15TerrainCallbackP15tInstanceRecord);
#ifdef SKIP_ASM
void TerrainCallback::intersectinstance(tInstanceRecord* inst) const
{
    if (inst->m_pCollideRecord == 0) {
        return;
    }
    if (inst->m_iFlags & 0x20) {
        if (!intersecttype.IsInBox(inst->m_fvMin, inst->m_fvMax)) {
            return;
        }
    } else {
        if (!(inst->m_iFlags & 0x40)) {
            return;
        }
        if (inst->m_pActiveNode == 0 || !inst->m_pActiveNode->hasBoundBox()) {
            return;
        }
        const tBoundBox* box = inst->m_pActiveNode->getBoundBox();
        if (!intersecttype.IsInBox(box->MinPoint, box->MaxPoint)) {
            return;
        }
    }
    numintersectinfo += intersect::instanceIntersect(intersecttype, inst, &intersectinfo[numintersectinfo],
                                                     maxintersectinfo - numintersectinfo, 2);
}
#endif

INCLUDE_ASM("intersect/intersect", terrainIntersect__7cBXNashR19cWorldIntersectTypeP14tIntersectInfoiP8tIntHint);
#ifdef SKIP_ASM
int cBXNash::terrainIntersect(cWorldIntersectType& test, tIntersectInfo* info, int max, tIntHint* hint)
{
    int count;
    TerrainCallback callback(test, info, max, count, hint, TheAIFwdDiffCache);
    count = 0;
    tBoundBox box;
    box.MinPoint = test.boxMin;
    box.MaxPoint = test.boxMax;
    intersect(callback, box);
    return count;
}
#endif

INCLUDE_ASM("intersect/intersect", terrainIntersect__7cBXNashR19cWorldIntersectTypeR14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
float cBXNash::terrainIntersect(cWorldIntersectType& test, tIntersectInfo& info, tIntHint* hint)
{
    tIntersectInfo hits[64];
    int count = terrainIntersect(test, hits, 64, hint);
    if (count == 0) {
        return -1.0f;
    }

    int best = 0;
    float ideal = test.GetIdealParam();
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
    info = hits[best];
    return info.Iparam;
}
#endif

INCLUDE_ASM("intersect/intersect", getGroundHeight__7cBXNashRC8t4VectorR8t4VectorT2);
#ifdef SKIP_ASM
bool cBXNash::getGroundHeight(const t4Vector& pos, t4Vector& groundPos, t4Vector& groundNormal)
{
    float bottom = pos.z - 100000.0f;
    float top = pos.z + 100000.0f;
    float ideal = bracket(0.0f, (pos.z + 20.0f - bottom) / (top - bottom), 1.0f);
    cWorldLine line(t4Vector(pos.x, pos.y, bottom, 1.0f), t4Vector(pos.x, pos.y, top, 1.0f), ideal,
                    kIntPrecision_High);
    tIntersectInfo hits[64];
    int count;
    TerrainCallback callback(line, hits, 64, count, 0, TheAIFwdDiffCache);
    count = 0;
    VerticalLineProximityTest test(pos);
    intersect(callback, test);
    if (count == 0) {
        return false;
    }

    float height = pos.z;
    int best = 0;
    float bestDist = EA::Math::fAbs(hits[0].Ipos.z - height);
    for (int i = 1; i < count; i++) {
        float dist = EA::Math::fAbs((hits + i)->Ipos.z - height);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        } else if (dist == bestDist) {
            if (orderIntersectInfo(*(hits + i), *(hits + best))) {
                best = i;
            }
        }
    }
    groundPos = (hits + best)->Ipos;
    groundNormal = (hits + best)->Inorm;
    return true;
}
#endif

INCLUDE_ASM("intersect/intersect", intersectinstance__C20StaticObjectCallbackP15tInstanceRecord);
#ifdef SKIP_ASM
void StaticObjectCallback::intersectinstance(tInstanceRecord* inst) const
{
    int flags = 1;
    if (includeridable) {
        flags = 3;
    }
    if (inst->m_iFlags & 0x20) {
        if (!intersecttype.IsInBox(inst->m_fvMin, inst->m_fvMax)) {
            return;
        }
    } else {
        if (!(inst->m_iFlags & 0x40)) {
            return;
        }
        if (!inst->m_pActiveNode->hasBoundBox()) {
            return;
        }
        const tBoundBox* box = inst->m_pActiveNode->getBoundBox();
        if (!intersecttype.IsInBox(box->MinPoint, box->MaxPoint)) {
            return;
        }
    }
    numintersectinfo += intersect::instanceIntersect(intersecttype, inst, &intersectinfo[numintersectinfo],
                                                     maxintersectinfo - numintersectinfo, flags);
}
#endif

INCLUDE_ASM("intersect/intersect", staticObjectIntersect__7cBXNashR19cWorldIntersectTypeP14tIntersectInfoib);
#ifdef SKIP_ASM
int cBXNash::staticObjectIntersect(cWorldIntersectType& test, tIntersectInfo* info, int max, bool includeridable)
{
    int count;
    StaticObjectCallback callback(test, info, max, count, includeridable);
    count = 0;
    tBoundBox box;
    box.MinPoint = test.boxMin;
    box.MaxPoint = test.boxMax;
    intersect(callback, box);
    return count;
}
#endif

