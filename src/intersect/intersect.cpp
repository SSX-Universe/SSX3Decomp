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

INCLUDE_ASM("intersect/intersect", func_00335128);

INCLUDE_ASM("intersect/intersect", func_00335960);

INCLUDE_ASM("intersect/intersect", func_00335B90);

INCLUDE_ASM("intersect/intersect", func_00335D78);

INCLUDE_ASM("intersect/intersect", func_00336850);

INCLUDE_ASM("intersect/intersect", getGroundHeight__7cBXNashRC8t4VectorR8t4VectorT2);

INCLUDE_ASM("intersect/intersect", func_00336D40);

INCLUDE_ASM("intersect/intersect", func_00336F30);

