// Out-of-line copies of the inlines in conveyornode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/debouncenode_3614D0.
#include "common.h"
#include "object/conveyornode.h"

INCLUDE_ASM("inline/conveyornode_361500", _$_13cConveyorNode);
#ifdef SKIP_ASM
cConveyorNode::~cConveyorNode()
{
}
#endif

INCLUDE_ASM("inline/conveyornode_361500", getNodeState__13cConveyorNode);
#ifdef SKIP_ASM
void* cConveyorNode::getNodeState()
{
    return static_cast<cConveyorNodeState*>(this);
}
#endif
