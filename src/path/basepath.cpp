#include "common.h"
#include "path/basepath.h"
#include "path/pathsys.h"

INCLUDE_ASM("path/basepath", initPath__5cPathPc);
#ifdef SKIP_ASM
// The data starts with a list of extra blocks (type, size, contents), then the counts, the start point and
// bounds, and the nodes and events.
int cPath::initPath(char* data)
{
    char* start = data;
    populateDataWithDefaults();
    int numBlocks;
    pathREAD_tInt32(&numBlocks, data);
    data += 4;
    for (int i = 0; i < numBlocks; i++) {
        int type;
        int size;
        pathREAD_tInt32(&type, data);
        data += 4;
        pathREAD_tInt32(&size, data);
        data += 4;
        populateData(data, type, size);
        data += size;
    }
    int value;
    pathREAD_tInt32(&value, data);
    data += 4;
    NumNodes = value;
    pathREAD_tInt32(&value, data);
    data += 4;
    NumEvents = value;
    pathREAD_t3Vector(&Start, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MinBound, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MaxBound, data);
    data += sizeof(t3Vector);
    Nodes = reinterpret_cast<tPathNode*>(data);
    for (int i = 0; i < NumNodes; i++) {
        populateNode(data, &Nodes[i]);
        data += sizeof(tPathNode);
    }
    Events = reinterpret_cast<tPathEventNode*>(data);
    for (int i = 0; i < NumEvents; i++) {
        populateEvent(data, &Events[i]);
        data += sizeof(tPathEventNode);
    }
    return data - start;
}
#endif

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

