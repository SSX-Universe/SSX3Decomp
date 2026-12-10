#include "common.h"
#include "intersect/worldinttypes.h"
#include "vu0micro.h"
#include "world/chunkresolve.h"
#include "intersect/intersectinfo.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("intersect/worldinttypes", gIsPointInsideTri__FRC8t4VectorN30f);
#ifdef SKIP_ASM
// Whether point lies inside the triangle a, b, c (VU0 micro subroutine 0x6E0). epsilon isn't passed to the micro
// code.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon)
{
    return vu0Micro6E0(a, b, c, point) != 0;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfR8t2VectorP8tIntHint);
#ifdef SKIP_ASM
// Sets a cell's bounding box from its four corners (VU0 componentwise max and min).
static inline void SetCellBounds(tAIFwdInfo* cell, const t4Vector* v00, const t4Vector* v10, const t4Vector* v01,
                                 const t4Vector* v11)
{
    asm("lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "lqc2 $vf5, 0x0(%4)\n"
        "vmax.xyzw $vf6, $vf2, $vf3\n"
        "vmini.xyzw $vf7, $vf2, $vf3\n"
        "vmax.xyzw $vf8, $vf4, $vf5\n"
        "vmini.xyzw $vf9, $vf4, $vf5\n"
        "vmax.xyzw $vf6, $vf6, $vf8\n"
        "vmini.xyzw $vf7, $vf7, $vf9\n"
        "sqc2 $vf6, 0x30(%0)\n"
        "sqc2 $vf7, 0x20(%0)"
        :
        : "r"(cell), "r"(v00), "r"(v10), "r"(v01), "r"(v11)
        : "memory");
}

// Stores the unit normal of the triangle a, b, c in out and returns the reciprocal of its length.
// Stores the unit normal of the triangle a, b, c in out and returns the reciprocal of its length.
static inline float TriangleNormal(t4Vector* out, const t4Vector* a, const t4Vector* b, const t4Vector* c)
{
    union {
        int bits;
        float value;
    } inverseLength;
    asm("lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "vsub.xyzw $vf5, $vf2, $vf3\n"
        "vsub.xyzw $vf6, $vf3, $vf4\n"
        "vopmula.xyz ACC, $vf5, $vf6\n"
        "vopmsub.xyz $vf7, $vf6, $vf5\n"
        "vsub.w $vf7, $vf7, $vf7\n"
        "vaddw.x $vf8, $vf0, $vf0w\n"
        "vmul.xyzw $vf9, $vf7, $vf7\n"
        "vadday.x ACC, $vf9, $vf9y\n"
        "vmaddaz.x ACC, $vf8, $vf9z\n"
        "vmaddw.x $vf9, $vf8, $vf9w\n"
        "vrsqrt Q, $vf0w, $vf9x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf7, Q\n"
        "vaddw.x $vf10, $vf0, $vf0w\n"
        "vmulq.xyzw $vf10, $vf10, Q\n"
        "qmfc2.ni %0, $vf10\n"
        "sqc2 $vf5, 0x0(%4)"
        : "=r"(inverseLength.bits)
        : "r"(a), "r"(b), "r"(c), "r"(out)
        : "memory");
    return inverseLength.value;
}

// Builds a cell's triangle normal on first use (1.0e10 = not built); 1.0e11 marks a degenerate triangle.
static inline t4Vector& CellTriNormal(t4Vector& n, const t4Vector* a, const t4Vector* b, const t4Vector* c)
{
    if (n.x == 1.0e10f) {
        if (10.0f < TriangleNormal(&n, a, b, c)) {
            n.x = 1.0e11f;
        }
    }
    return n;
}

// Intersects the test with a patch's cached triangles, trying the hint's triangle first; fills in the hit point,
// normal, distance and the patch's (u, v) at the hit.
// 97.51%: see docs/problematic_functions.md.
// Intersects the test with a patch's cached triangles, trying the hint's cell first; fills in the hit point,
// normal, distance and the patch's (u, v) at the hit.
bool cWorldIntersectType::IsPatchInt(const tPatchRecord* patch, tAIFwdDiff* diff, t4Vector& point, t4Vector& normal,
                                     float& dist, t2Vector& uv, tIntHint* hint)
{
    int rowStep;
    int step;
    int cells;
    int rowSkip;
    float uvScale;
    float uvOffset;
    tAIFwdInfo* cell;
    if (mPrecision == kIntPrecision_Low) {
        step = 3;
        rowStep = 3;
        rowSkip = 21;
        cells = 3;
        uvScale = 0.33333334f;
        uvOffset = 0.16666667f;
        cell = &diff->mLowInfo[0][0];
    } else {
        step = 1;
        rowStep = 1;
        rowSkip = 1;
        cells = 9;
        uvScale = 0.11111111f;
        uvOffset = 0.055555556f;
        cell = &diff->mInfo[0][0];
    }
    if (hint && hint->mPatch == patch && hint->mPrecision == mPrecision) {
        tAIFwdInfo* cachedCell;
        if (hint->mPrecision == kIntPrecision_Low) {
            cachedCell = &diff->mLowInfo[hint->mU][hint->mV];
        } else {
            cachedCell = &diff->mInfo[hint->mU][hint->mV];
        }
        const t4Vector* v00 = &diff->mVertex[hint->mU * rowStep][hint->mV * step];
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        if (cachedCell->mMin.x == 1.0e10f) {
            SetCellBounds(cachedCell, v00, v10, v01, v11);
        }
        if (hint->mFirstTri) {
            t4Vector& norm0 = CellTriNormal(cachedCell->mNorm0, v11, v10, v01);
            if (norm0.x != 1.0e11f) {
                if ((!useRejectNormal || norm0 * rejectNormal <= 0.8f) &&
                    IsTriInt(*v11, *v10, *v01, norm0, point, normal, dist)) {
                    float u = hint->mU * uvScale + uvOffset;
                    float v = hint->mV * uvScale + uvOffset;
                    if (mPrecision == kIntPrecision_High) {
                        IntersectSubPatch(patch, u, v, point, normal, dist);
                    }
                    uv.x = u;
                    uv.y = v;
                    return true;
                }
            }
        } else {
            t4Vector& norm1 = CellTriNormal(cachedCell->mNorm1, v01, v10, v00);
            if (norm1.x != 1.0e11f) {
                if ((!useRejectNormal || norm1 * rejectNormal <= 0.8f) &&
                    IsTriInt(*v01, *v10, *v00, norm1, point, normal, dist)) {
                    float u = hint->mU * uvScale + uvOffset;
                    float v = hint->mV * uvScale + uvOffset;
                    if (mPrecision == kIntPrecision_High) {
                        IntersectSubPatch(patch, u, v, point, normal, dist);
                    }
                    uv.x = u;
                    uv.y = v;
                    return true;
                }
            }
        }
        hint->Clear();
    }
    const t4Vector* v00 = &diff->mVertex[0][0];
    for (int i = 0; i < cells; i++) {
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        for (int j = 0; j < cells; j++) {
            if (cell->mMin.x == 1.0e10f) {
                SetCellBounds(cell, v00, v10, v01, v11);
            }
            if (IsInBox(cell->mMin, cell->mMax)) {
                t4Vector& norm0 = CellTriNormal(cell->mNorm0, v11, v10, v01);
                if (norm0.x != 1.0e11f) {
                    if ((!useRejectNormal || norm0 * rejectNormal <= 0.8f) &&
                        IsTriInt(*v11, *v10, *v01, norm0, point, normal, dist)) {
                        float u = i * uvScale + uvOffset;
                        float v = j * uvScale + uvOffset;
                        if (mPrecision == kIntPrecision_High) {
                            IntersectSubPatch(patch, u, v, point, normal, dist);
                        }
                        uv.x = u;
                        uv.y = v;
                        if (hint) {
                            hint->mPatch = patch;
                            hint->mU = i;
                            hint->mV = j;
                            hint->mFirstTri = true;
                            hint->mPrecision = mPrecision;
                        }
                        return true;
                    }
                }
                t4Vector& norm1 = CellTriNormal(cell->mNorm1, v01, v10, v00);
                if (norm1.x != 1.0e11f) {
                    if ((!useRejectNormal || norm1 * rejectNormal <= 0.8f) &&
                        IsTriInt(*v01, *v10, *v00, norm1, point, normal, dist)) {
                        float u = i * uvScale + uvOffset;
                        float v = j * uvScale + uvOffset;
                        if (mPrecision == kIntPrecision_High) {
                            IntersectSubPatch(patch, u, v, point, normal, dist);
                        }
                        uv.x = u;
                        uv.y = v;
                        if (hint) {
                            hint->mPatch = patch;
                            hint->mU = i;
                            hint->mV = j;
                            hint->mFirstTri = false;
                            hint->mPrecision = mPrecision;
                        }
                        return true;
                    }
                }
            }
            v00 += step;
            v10 += step;
            v01 += step;
            v11 += step;
            cell++;
        }
        v00 += rowSkip;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsMeshInt__19cWorldIntersectTypeP14tPolyModelMeshbP14tIntersectInfoi);
#ifdef SKIP_ASM
// 99.08%: only scheduling and register choice; see docs/problematic_functions.md.
// Tests a mesh's faces (directly up to ten, else by ten-face bound boxes) and records each hit.
int cWorldIntersectType::IsMeshInt(tPolyModelMesh* mesh, bool flag, tIntersectInfo* info, int max)
{
    int numHits = 0;
    float t;
    if (mesh->NumFaces <= 10) {
        tIntersectInfo* out = info;
        for (int i = 0; i < mesh->NumFaces; i++) {
            const t4Vector& normal = mesh->Normal[i];
            if (!useRejectNormal || !(normal * rejectNormal > 0.8f)) {
                const t4Vector& v0 = mesh->Vertex[mesh->Face[i * 3]];
                const t4Vector& v1 = mesh->Vertex[mesh->Face[i * 3 + 1]];
                const t4Vector& v2 = mesh->Vertex[mesh->Face[i * 3 + 2]];
                t4Vector point;
                t4Vector hitNormal;
                bool hit;
                if (flag) {
                    hit = Is2SidedTriInt(v0, v1, v2, normal, point, hitNormal, t);
                } else {
                    hit = IsTriInt(v0, v1, v2, normal, point, hitNormal, t);
                }
                if (hit) {
                    out->Init();
                    out->Ipos = point;
                    out->Inorm = hitNormal;
                    out->Iparam = t;
                    out->Face = i;
                    out->Patch = 0;
                    out++;
                    numHits++;
                }
            }
        }
    } else {
        int numBoxes = (mesh->NumFaces + 9) / 10;
        for (int b = 0; b < numBoxes; b++) {
            const t3Vector* box = reinterpret_cast<const t3Vector*>(reinterpret_cast<const char*>(mesh->Boxes) + b * 0x18);
            if (!IsInBoxTransformed(box[0], box[1])) {
                continue;
            }
            int last = (b + 1) * 10;
            if (mesh->NumFaces < last) {
                last = mesh->NumFaces;
            }
            for (int i = b * 10; i < last; i++) {
                const t4Vector& normal = mesh->Normal[i];
                if (!useRejectNormal || !(normal * rejectNormal > 0.8f)) {
                    const t4Vector& v0 = mesh->Vertex[mesh->Face[i * 3]];
                    const t4Vector& v1 = mesh->Vertex[mesh->Face[i * 3 + 1]];
                    const t4Vector& v2 = mesh->Vertex[mesh->Face[i * 3 + 2]];
                    t4Vector point;
                    t4Vector hitNormal;
                    bool hit;
                    if (flag) {
                        hit = Is2SidedTriInt(v0, v1, v2, normal, point, hitNormal, t);
                    } else {
                        hit = IsTriInt(v0, v1, v2, normal, point, hitNormal, t);
                    }
                    if (hit) {
                        tIntersectInfo* out = &info[numHits];
                        out->Init();
                        out->Ipos = point;
                        out->Inorm = hitNormal;
                        out->Iparam = t;
                        out->Face = i;
                        out->Patch = 0;
                        numHits++;
                    }
                }
            }
        }
    }
    return numHits;
}
#endif

