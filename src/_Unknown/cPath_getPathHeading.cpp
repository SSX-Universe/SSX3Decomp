#include "common.h"
#include "path/basepath.h"

INCLUDE_ASM("_Unknown/cPath_getPathHeading", getPathHeading__5cPathf);
#ifdef SKIP_ASM
// The direction of the segment that holds the distance (the last one past the end).
t4Vector cPath::getPathHeading(float distance) return heading;
{
    for (int i = 0;; i++) {
        tPathNode* node = &Nodes[i];
        if (i == NumNodes - 1 || distance <= node->Len) {
            heading.x = node->Dir.x;
            heading.y = node->Dir.y;
            heading.z = node->Dir.z;
            heading.w = 0.0f;
            return;
        }
        distance -= node->Len;
    }
}
#endif
