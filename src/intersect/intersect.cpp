#include "common.h"
#include "bx/memman.h"
#include "intersect/bxnash.h"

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

INCLUDE_ASM("intersect/intersect", func_00334888);

INCLUDE_ASM("intersect/intersect", staticSplineSegmentIntersect__9intersectP20tSplineSegmentRecordRC9tBoundBoxRC8t4VectorRbRfP14tIntersectInfo);

INCLUDE_ASM("intersect/intersect", intersectpatch__C15TerrainCallbackP12tPatchRecord);

INCLUDE_ASM("intersect/intersect", intersectinstance__C15TerrainCallbackP15tInstanceRecord);

INCLUDE_ASM("intersect/intersect", func_00335D78);

INCLUDE_ASM("intersect/intersect", terrainIntersect__7cBXNashR19cWorldIntersectTypeR14tIntersectInfoP8tIntHint);

INCLUDE_ASM("intersect/intersect", getGroundHeight__7cBXNashRC8t4VectorR8t4VectorT2);

INCLUDE_ASM("intersect/intersect", intersectinstance__C20StaticObjectCallbackP15tInstanceRecord);

INCLUDE_ASM("intersect/intersect", func_00336F30);

