#include "common.h"
#include "intersect/nashquery.h"
#include "world/chunkresolve.h"
#include "bx/memman.h"
#include "intersect/bxnash.h"
#include "intersect/nashcallbacks.h"
#include "eamath.h"
#include "intersect/intersectinfo.h"
#include "intersect/worldinttypes.h"
#include "object/instancenode.h"
#include "object/spline3d.h"
#include "world/worldcache.h"
#include "intersect/intersectorder.h"
#include "util/surfprop.h"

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
#ifdef SKIP_ASM
// An instance whose node does its own intersection hands the test to the node. Otherwise each mesh is tested in its
// own space: by its box (method 2), its sphere tree (3) or its polygon mesh (1). flags 2 tests only the meshes with
// a surface type, 1 only those without one.
int intersect::instanceIntersect(cWorldIntersectType& w, tInstanceRecord* inst, tIntersectInfo* intInfo, int max,
                                 int flags)
{
    if (inst->m_pActiveNode != 0 && inst->m_pActiveNode->hasIntersect()) {
        return inst->m_pActiveNode->intersect(w, intInfo, max, flags);
    }
    int method = inst->m_pCollideRecord->Method;
    if (method != 3 && method != 1 && method != 2) {
        return 0;
    }
    cInstanceNode* node = inst->m_pActiveNode;
    t4Matrix mats[24];
    const t4Matrix* root = &inst->m_fmTransform;
    int buildMats = true;
    const t4Matrix* meshMats = mats;
    if (node != 0) {
        if (node->hasAnimMats()) {
            buildMats = false;
            meshMats = node->getInstAnimMats(inst);
        } else {
            root = node->getRootTransform(inst);
        }
    }
    tModelRecord* model = inst->m_Model.m_pModel;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    float s = inst->m_fScale;
    t4Vector scale;
    scale.Vector.X = s;
    scale.Vector.Y = s;
    scale.Vector.Z = s;
    scale.Vector.W = 1.0f;
    int num = 0;
    const t4Matrix* meshMat = meshMats;
    int i = 0;
    int collideMesh = 0;
    for (; i < model->m_iNumMeshes; i++, mesh++, meshMat++) {
        if (buildMats) {
            if (mesh->m_iParentID != -1) {
                mats[i] = animscalemult(mats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                mats[i] = animscalemult(*root, *mesh->m_MeshMatrix.m_pMatrix, scale);
            }
        }
        if (mesh->m_Mesh.m_pMesh == 0) {
            continue;
        }
        if (flags == 2) {
            if (inst->m_pCollideRecord->meshCollide(i).SurfaceType == eST_Undefined) {
                if (method != 2) {
                    collideMesh++;
                }
                continue;
            }
        } else if (flags == 1) {
            if (inst->m_pCollideRecord->meshCollide(i).SurfaceType != eST_Undefined) {
                if (method != 2) {
                    collideMesh++;
                }
                continue;
            }
        }
        tIntersectInfo hits[64];
        t4Matrix inverse = *meshMat;
        inverse.transposeInverse();
        int numHits = 0;
        bxSphereTree* tree = 0;
        w.Transform(inverse, 1.0f / inst->m_fScale);
        if (method == 2) {
            numHits = w.IsBoxInt(mesh->m_Mesh.m_pMesh->m_fvMin, mesh->m_Mesh.m_pMesh->m_fvMax, hits, 64);
        } else {
            if (w.IsInBoxTransformed(mesh->m_Mesh.m_pMesh->m_fvMin, mesh->m_Mesh.m_pMesh->m_fvMax)) {
                if (method == 3) {
                    tree = cWorld::getTheWorld()->getSphereTreeInfo(inst)->getMeshTree(collideMesh);
                    numHits = w.IsSphTreeInt(tree, hits, 64);
                } else {
                    numHits = w.IsMeshInt(cWorld::getTheWorld()->getPolyModelInfo(inst)->getMeshPolyModel(collideMesh),
                                             mesh->m_Mesh.m_pMesh->m_iFlags & 1, hits, 64);
                }
            }
            collideMesh++;
        }
        w.UnTransform();
        for (int j = 0; j < numHits; j++) {
            hits[j].Inorm = *meshMat * hits[j].Inorm;
            intInfo[num] = hits[j];
            intInfo[num].Ipos = *meshMat * intInfo[num].Ipos.scale(scale);
            intInfo[num].HitType = kHITTYPE_MODEL;
            intInfo[num].Inst = inst;
            intInfo[num].Mesh = i;
            intInfo[num].Stype = eST_Undefined;
            intInfo[num].SphTree = tree;
            intInfo[num].Ivel = t4Vector::Zero;
            intInfo[num].Iangvel = t4Vector::Zero;
            intInfo[num].Patch = 0;
            if (inst->m_pCollideRecord->meshCollide(i).SurfaceType != eST_Undefined) {
                intInfo[num].Stype = inst->m_pCollideRecord->meshCollide(i).SurfaceType;
            }
            num++;
        }
    }
    return num;
}
#endif

INCLUDE_ASM("intersect/intersect", staticSplineSegmentIntersect__9intersectP20tSplineSegmentRecordRC9tBoundBoxRC8t4VectorRbRfP14tIntersectInfo);
#ifdef SKIP_ASM
// Samples the segment at w = 0, 0.25 .. 1 and finds the chord nearest pos, then narrows the parameter range around it
// with a golden-section search (at most 24 steps).
void intersect::staticSplineSegmentIntersect(tSplineSegmentRecord* pSplineSeg, const tBoundBox& box, const t4Vector& intersectpos,
                                             bool& hit, float& intersectdist, tIntersectInfo* intersectinfo)
{
    if (box.MaxPoint.Vector.X < pSplineSeg->m_fvMin.Vector.X || box.MinPoint.Vector.X > pSplineSeg->m_fvMax.Vector.X ||
        box.MaxPoint.Vector.Y < pSplineSeg->m_fvMin.Vector.Y || box.MinPoint.Vector.Y > pSplineSeg->m_fvMax.Vector.Y ||
        box.MaxPoint.Vector.Z < pSplineSeg->m_fvMin.Vector.Z || box.MinPoint.Vector.Z > pSplineSeg->m_fvMax.Vector.Z) {
        return;
    }
    int i;
    t4Vector lastp;
    const float kTopSplit = 0.618034f;
    const float kBottomSplit = 1.0f - kTopSplit;
    float dist0, dist1, dist2, dist3;
    float x0 = 0.0f;
    float x3 = 1.0f;
    t4Vector nextp;
    t4Vector chord;
    lastp = splineEval(pSplineSeg->m_fmBasisMat, x0);
    float closestDist = ~(intersectpos - lastp);
    int closest = 0;
    for (i = 1; i < 5; i++) {
        nextp = splineEval(pSplineSeg->m_fmBasisMat, i * 0.25f);
        chord = nextp - lastp;
        float t = ((intersectpos - lastp) * chord) / (chord * chord);
        t = bracket(0.0f, t, 1.0f);
        chord = lastp + chord * t;
        float chordDist = ~(intersectpos - chord);
        if (chordDist < closestDist) {
            closest = i;
            closestDist = chordDist;
        }
        lastp = nextp;
    }
    const float minx[5] = {0.0f, 0.0f, 0.0f, 0.25f, 0.25f};
    const float maxx[5] = {0.75f, 0.75f, 1.0f, 1.0f, 1.0f};
    x0 = minx[closest];
    x3 = maxx[closest];
    float x1 = x0 + (x3 - x0) * kBottomSplit;
    float x2 = x0 + (x3 - x0) * kTopSplit;
    lastp = splineEval(pSplineSeg->m_fmBasisMat, x0);
    dist0 = ~(lastp - intersectpos);
    lastp = splineEval(pSplineSeg->m_fmBasisMat, x1);
    dist1 = ~(lastp - intersectpos);
    lastp = splineEval(pSplineSeg->m_fmBasisMat, x2);
    dist2 = ~(lastp - intersectpos);
    lastp = splineEval(pSplineSeg->m_fmBasisMat, x3);
    dist3 = ~(lastp - intersectpos);
    float lastd = dist2;
    float lastt = x2;
    for (i = 0; i < 24 && !(EA::Math::fAbs(x3 - x0) <= 0.0005f); i++) {
        if (dist2 < dist1) {
            x0 = x1;
            x1 = x2;
            x2 = x1 * kTopSplit + x3 * kBottomSplit;
            lastp = splineEval(pSplineSeg->m_fmBasisMat, x2);
            float probe = ~(lastp - intersectpos);
            dist0 = dist1;
            dist1 = dist2;
            dist2 = probe;
            lastt = x2;
            lastd = dist2;
        } else {
            x3 = x2;
            x2 = x1;
            x1 = x2 * kTopSplit + x0 * kBottomSplit;
            lastp = splineEval(pSplineSeg->m_fmBasisMat, x1);
            float probe = ~(lastp - intersectpos);
            dist3 = dist2;
            dist2 = dist1;
            dist1 = probe;
            lastt = x1;
            lastd = dist1;
        }
    }
    if (!hit || lastd < intersectdist) {
        hit = true;
        intersectdist = lastd;
        intersectinfo->Init();
        intersectinfo->Ipos = lastp;
        intersectinfo->Inorm = !splineSlope(pSplineSeg->m_fmBasisMat, lastt);
        intersectinfo->Stype = pSplineSeg->m_Parent->m_eSurfaceType;
        intersectinfo->Inst = 0;
        intersectinfo->Mesh = -1;
        intersectinfo->Spline = pSplineSeg->m_Parent;
        intersectinfo->T = lastt;
        intersectinfo->Seg = -1;
        intersectinfo->Patch = 0;
    }
}
#endif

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
    intersectinfo[numintersectinfo].u = uv.Vector.X;
    intersectinfo[numintersectinfo].v = uv.Vector.Y;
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
bool cBXNash::getGroundHeight(const t4Vector& pos, t4Vector& ipos, t4Vector& inorm)
{
    float bottom = pos.Vector.Z - 100000.0f;
    float top = pos.Vector.Z + 100000.0f;
    float ideal = bracket(0.0f, (pos.Vector.Z + 20.0f - bottom) / (top - bottom), 1.0f);
    cWorldLine line(t4Vector(pos.Vector.X, pos.Vector.Y, bottom, 1.0f), t4Vector(pos.Vector.X, pos.Vector.Y, top, 1.0f), ideal,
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

    float height = pos.Vector.Z;
    int best = 0;
    float bestDist = EA::Math::fAbs(hits[0].Ipos.Vector.Z - height);
    for (int i = 1; i < count; i++) {
        float dist = EA::Math::fAbs((hits + i)->Ipos.Vector.Z - height);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        } else if (dist == bestDist) {
            if (orderIntersectInfo(*(hits + i), *(hits + best))) {
                best = i;
            }
        }
    }
    ipos = (hits + best)->Ipos;
    inorm = (hits + best)->Inorm;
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

INCLUDE_ASM("intersect/intersect", staticObjectIntersect__7cBXNashR19cWorldIntersectTypeR14tIntersectInfob);
#ifdef SKIP_ASM
// The static-object hit nearest the test's ideal parameter (ties go to orderIntersectInfo); -1 when nothing is hit.
float cBXNash::staticObjectIntersect(cWorldIntersectType& test, tIntersectInfo& info, bool includeridable)
{
    tIntersectInfo hits[128];
    int count = staticObjectIntersect(test, hits, 128, includeridable);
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

INCLUDE_ASM("intersect/intersect", splineIntersect__7cBXNashRC8t4VectorP14tIntersectInfoUif);
#ifdef SKIP_ASM
// The nearest rail, flex rail or spline segment hit within radius of point over the whole octree (the
// cOverlapList::splineIntersect test run as a nash query; DevvyDont cBXNash_splineIntersect). Nothing in retail
// calls it.
int cBXNash::splineIntersect(const t4Vector& point, tIntersectInfo* info, unsigned int flags, float radius)
{
    bool hit;
    float dist;
    tBoundBox box(point);
    box.expand(radius);
    SplineCallback callback(point, info, flags, hit, dist, box);
    dist = 0.0f;
    hit = false;
    intersect(callback, box);
    return hit;
}
#endif
