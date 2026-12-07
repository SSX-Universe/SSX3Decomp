#include "common.h"
#include "object/flexrailnode.h"

INCLUDE_ASM("_Unknown/func_00361598", getMesh__13cFlexRailNodei);
#ifdef SKIP_ASM
// A flex rail node has no mesh of its own.
int cFlexRailNode::getMesh(int index)
{
    return 0;
}
#endif
