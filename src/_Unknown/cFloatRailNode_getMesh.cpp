#include "common.h"
#include "object/floatrailnode.h"

INCLUDE_ASM("_Unknown/cFloatRailNode_getMesh", getMesh__14cFloatRailNodei);
#ifdef SKIP_ASM
int cFloatRailNode::getMesh(int index)
{
    return Nodes[index].Mesh;
}
#endif
