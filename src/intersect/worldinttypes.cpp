#include "common.h"
#include "intersect/worldinttypes.h"
#include "vu0micro.h"
#include "world/chunkresolve.h"
#include "intersect/intersectinfo.h"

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

INCLUDE_ASM("intersect/worldinttypes", IsMeshInt__19cWorldIntersectTypeP14tPolyModelMeshbP14tIntersectInfoi);
#ifdef SKIP_ASM
// 72.80%: see docs/problematic_functions.md. The loop body appears twice in retail.
int cWorldIntersectType::IsMeshInt(tPolyModelMesh* mesh, bool flag, tIntersectInfo* info, int max)
{
    int numHits = 0;
    tIntersectInfo* out = info;
    if (mesh->NumFaces <= 10) {
        for (int i = 0; i < mesh->NumFaces; i++) {
            if (!useRejectNormal || !(mesh->Normal[i] * rejectNormal > 0.01f)) {
                                const t4Vector& v0 = mesh->Vertex[mesh->Face[i * 3]];
                const t4Vector& v1 = mesh->Vertex[mesh->Face[i * 3 + 1]];
                const t4Vector& v2 = mesh->Vertex[mesh->Face[i * 3 + 2]];
                t4Vector point;
                t4Vector hitNormal;
                float t;
                bool hit;
                if (flag) {
                    hit = Is2SidedTriInt(v0, v1, v2, mesh->Normal[i], point, hitNormal, t);
                } else {
                    hit = IsTriInt(v0, v1, v2, mesh->Normal[i], point, hitNormal, t);
                }
                if (hit) {
                    out->Patch = 0;
                    out->HitType = 2;
                    numHits++;
                    out->Face = -1;
                    out->Inst = 0;
                    out->Spline = 0;
                    out->Mesh = -1;
                    out->Seg = -1;
                    out->Stype = -1;
                    out->Ivel = t4Vector::Zero;
                    out->Ipos = point;
                    out->Iangvel = t4Vector::Zero;
                    out->Inorm = hitNormal;
                    out->Iparam = t;
                    out->T = 0.0f;
                    out->u = 0.0f;
                    out->v = 0.0f;
                    out->Face = i;
                    out->Patch = 0;
                    out++;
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
            out = info + numHits;
            int last = (b + 1) * 10;
            if (mesh->NumFaces < last) {
                last = mesh->NumFaces;
            }
            for (int i = b * 10; i < last; i++) {
                if (!useRejectNormal || !(mesh->Normal[i] * rejectNormal > 0.01f)) {
                                        const t4Vector& v0 = mesh->Vertex[mesh->Face[i * 3]];
                    const t4Vector& v1 = mesh->Vertex[mesh->Face[i * 3 + 1]];
                    const t4Vector& v2 = mesh->Vertex[mesh->Face[i * 3 + 2]];
                    t4Vector point;
                    t4Vector hitNormal;
                    float t;
                    bool hit;
                    if (flag) {
                        hit = Is2SidedTriInt(v0, v1, v2, mesh->Normal[i], point, hitNormal, t);
                    } else {
                        hit = IsTriInt(v0, v1, v2, mesh->Normal[i], point, hitNormal, t);
                    }
                    if (hit) {
                        out->Patch = 0;
                        out->HitType = 2;
                        numHits++;
                        out->Face = -1;
                        out->Inst = 0;
                        out->Spline = 0;
                        out->Mesh = -1;
                        out->Seg = -1;
                        out->Stype = -1;
                        out->Ivel = t4Vector::Zero;
                        out->Ipos = point;
                        out->Iangvel = t4Vector::Zero;
                        out->Inorm = hitNormal;
                        out->Iparam = t;
                        out->T = 0.0f;
                        out->u = 0.0f;
                        out->v = 0.0f;
                        out->Face = i;
                        out->Patch = 0;
                        out++;
                    }
                }
            }
        }
    }
    return numHits;
}
#endif

