// Out-of-line copies of the inlines in animcombo.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/railmannode_361D78.
#include "common.h"
#include "object/animcombo.h"

INCLUDE_ASM("inline/animcombo_361D88", getNodeState__14cAnimComboNode);
#ifdef SKIP_ASM
void* cAnimComboNode::getNodeState()
{
    return static_cast<cAnimComboNodeState*>(this);
}
#endif
