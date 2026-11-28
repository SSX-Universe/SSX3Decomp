#include "common.h"
#include "object/springrailnode.h"

INCLUDE_ASM("_Unknown/cSpringRailNode_getMesh", getMesh__15cSpringRailNodei);
#ifdef SKIP_ASM
int cSpringRailNode::getMesh(int index)
{
    return Nodes[index].Mesh;
}
#endif
