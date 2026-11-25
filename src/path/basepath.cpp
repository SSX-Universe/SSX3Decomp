#include "common.h"
#include "path/basepath.h"
#include "path/pathsys.h"

INCLUDE_ASM("path/basepath", initPath__5cPathPc);

INCLUDE_ASM("path/basepath", populateNode__5cPathPcPQ25cPath9tPathNode);
#ifdef SKIP_ASM
void cPath::populateNode(char* data, tPathNode* node)
{
    pathREAD_t3Vector(&node->Dir, data);
    pathREAD_float(&node->Len, data + 0xC);
}
#endif

INCLUDE_ASM("path/basepath", populateEvent__5cPathPcP14tPathEventNode);

