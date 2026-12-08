// Out-of-line copies of the inlines in animdelta.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00361D90.
#include "common.h"
#include "object/animdelta.h"

INCLUDE_ASM("inline/animdelta_361DE0", _$_14cAnimDeltaNode);
#ifdef SKIP_ASM
cAnimDeltaNode::~cAnimDeltaNode()
{
}
#endif

INCLUDE_ASM("inline/animdelta_361DE0", getNodeState__14cAnimDeltaNode);
#ifdef SKIP_ASM
void* cAnimDeltaNode::getNodeState()
{
    return static_cast<cAnimObjectNodeState*>(this);
}
#endif
