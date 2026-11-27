#include "common.h"
#include "intersect/tree.h"

INCLUDE_ASM("intersect/tree", __10SphereTree);
#ifdef SKIP_ASM
SphereTree::SphereTree()
{
    treeInfo = 0;
    init();
}
#endif

INCLUDE_ASM("intersect/tree", init__10SphereTree);
#ifdef SKIP_ASM
// The eight starting axes (unnamed; see docs/unnamed_symbols.md).
extern const t4Vector D_004FF640[8];

void SphereTree::init()
{
    for (int i = 0; i < 8; i++) {
        axis[i] = D_004FF640[i];
    }
    transCenter = t4Vector::Origin;
    scale = 1.0f;
}
#endif

INCLUDE_ASM("intersect/tree", GetRadius__C10SphereTree);
#ifdef SKIP_ASM
// The root sphere's radius, scaled.
float SphereTree::GetRadius() const
{
    return treeInfo->levels->radius * scale;
}
#endif

INCLUDE_ASM("intersect/tree", func_0032C5A8);

INCLUDE_ASM("intersect/tree", func_0032C5E0);

INCLUDE_ASM("intersect/tree", func_0032C630);

INCLUDE_ASM("intersect/tree", func_0032C648);

INCLUDE_ASM("intersect/tree", TransformRel__10SphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// 99.32%: f0/f1 swapped in the tail (docs/problematic_functions.md).
// Rotates the first four axes by the matrix, mirrors them into the other four, then moves the centre.
void SphereTree::TransformRel(const t4Matrix& matrix, float s)
{
    for (int i = 0; i < 4; i++) {
        axis[i] = (matrix * axis[i]) * s;
        axis[7 - i] = axis[i] * -1.0f;
    }
    t4Vector result;
    {
        t4Vector center = matrix * transCenter;
        t4Vector factor;
        factor.x = s;
        factor.y = s;
        factor.z = s;
        factor.w = 1.0f;
        result.x = center.x * factor.x;
        result.y = center.y * factor.y;
        result.z = center.z * factor.z;
        result.w = center.w;
    }
    transCenter = result;
    scale *= s;
}
#endif

INCLUDE_ASM("intersect/tree", func_0032C898);

INCLUDE_ASM("intersect/tree", func_0032C928);

INCLUDE_ASM("intersect/tree", func_0032C9B8);

INCLUDE_ASM("intersect/tree", func_0032CA78);

INCLUDE_ASM("intersect/tree", func_0032CB58);

INCLUDE_ASM("intersect/tree", func_0032CBF8);

INCLUDE_ASM("intersect/tree", func_0032CDB0);

INCLUDE_ASM("intersect/tree", func_0032D028);

INCLUDE_ASM("intersect/tree", func_0032D208);

INCLUDE_ASM("intersect/tree", func_0032D440);

INCLUDE_ASM("intersect/tree", func_0032D470);

INCLUDE_ASM("intersect/tree", func_0032DA40);

INCLUDE_ASM("intersect/tree", func_0032DB40);

INCLUDE_ASM("intersect/tree", initCache__10SphereTreeiiii);

INCLUDE_ASM("intersect/tree", purgeCache__10SphereTree);
#ifdef SKIP_ASM
void SphereTree::purgeCache()
{
    if (buffers) {
        for (int i = 0; i < bufNum; i++) {
            if (buffers[i]) {
                delete[] buffers[i];
            }
        }
        delete[] buffers;
        buffers = 0;
    }
    if (bufID) {
        delete[] bufID;
        bufID = 0;
    }
    if (bigBuffers) {
        for (int i = 0; i < bigBufNum; i++) {
            if (bigBuffers[i]) {
                delete[] bigBuffers[i];
            }
        }
        delete[] bigBuffers;
        bigBuffers = 0;
    }
    if (bigBufID) {
        delete[] bigBufID;
        bigBufID = 0;
    }
}
#endif

