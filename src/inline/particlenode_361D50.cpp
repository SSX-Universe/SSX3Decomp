// Out-of-line copies of the inlines in particlenode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00361D48.
#include "common.h"
#include "object/particlenode.h"

INCLUDE_ASM("inline/particlenode_361D50", _$_13cParticleNode);
#ifdef SKIP_ASM
cParticleNode::~cParticleNode()
{
}
#endif
