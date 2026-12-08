// Out-of-line copies of the inlines in railmannode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/particlenode_361D50.
#include "common.h"
#include "object/railmannode.h"

INCLUDE_ASM("inline/railmannode_361D78", getSectionId__12cRailManNode);
#ifdef SKIP_ASM
unsigned int cRailManNode::getSectionId()
{
    return 0xFFFFFFFF;
}
#endif
