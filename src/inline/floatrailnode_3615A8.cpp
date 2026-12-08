// Out-of-line copies of the inlines in floatrailnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/flexrailnode_361578.
#include "common.h"
#include "object/floatrailnode.h"

INCLUDE_ASM("inline/floatrailnode_3615A8", getMesh__14cFloatRailNodei);
#ifdef SKIP_ASM
int cFloatRailNode::getMesh(int index)
{
    return Nodes[index].Mesh;
}
#endif
