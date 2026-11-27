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
#ifdef SKIP_ASM
// Reads an event: its type's ID, argument, and the stretch of the path it covers.
void cPath::populateEvent(char* data, tPathEventNode* node)
{
    int uid;
    pathREAD_tInt32(&uid, data);
    data += 4;
    node->Type = PE_Null;
    for (int i = 0; i < PE_Num; i++) {
        if (kEventTypeToUID[i] == uid) {
            node->Type = static_cast<tPathEventType>(i);
            break;
        }
    }
    pathREAD_tInt32(&node->Arg, data);
    data += 4;
    pathREAD_float(&node->ParamStart, data);
    data += 4;
    pathREAD_float(&node->ParamEnd, data);
}
#endif

