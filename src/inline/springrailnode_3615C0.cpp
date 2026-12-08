// Out-of-line copies of the inlines in springrailnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/floatrailnode_3615A8.
#include "common.h"
#include "object/springrailnode.h"

INCLUDE_ASM("inline/springrailnode_3615C0", getMesh__15cSpringRailNodei);
#ifdef SKIP_ASM
int cSpringRailNode::getMesh(int index)
{
    return Nodes[index].Mesh;
}
#endif
