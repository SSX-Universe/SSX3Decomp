// Out-of-line copies of the inlines in animnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/movenode_361038.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "animnode.h"
#endif
#include "object/animnode.h"
#include "vector.h"

INCLUDE_ASM("inline/animnode_361060", updateNode__9cAnimNode);

INCLUDE_ASM("inline/animnode_361060", getAnimFrame__C9cAnimNode);

INCLUDE_ASM("inline/animnode_361060", getAnimSpeed__9cAnimNode);

INCLUDE_ASM("inline/animnode_361060", hasAnimMats__C9cAnimNode);

INCLUDE_ASM("inline/animnode_361060", getAnimMats__9cAnimNode);

INCLUDE_ASM("inline/animnode_361060", getAnimMat__9cAnimNodei);

INCLUDE_ASM("inline/animnode_361060", clearFrameEvent__9cAnimNode);
