// Out-of-line copies of the inlines in debouncenode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/physicsmodifier_361488.
#include "common.h"
#include "object/debouncenode.h"

INCLUDE_ASM("inline/debouncenode_3614D0", _$_13cDebounceNode);
#ifdef SKIP_ASM
cDebounceNode::~cDebounceNode()
{
}
#endif

INCLUDE_ASM("inline/debouncenode_3614D0", onCollide__13cDebounceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
// Empty on the PS2 (slot name from the PSP vtable).
void cDebounceNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
}
#endif
