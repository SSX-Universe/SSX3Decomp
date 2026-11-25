#ifndef PATH_BASEPATH_H
#define PATH_BASEPATH_H

#include "common.h"
#include "vector.h"

// A path through the track. Only the members used by decompiled code are declared.
class cPath {
public:
    // One segment of the path: its direction and length. Size 0x10.
    struct tPathNode {
        /* 0x00 */ t3Vector Dir;
        /* 0x0C */ float Len;
    };

    void populateNode(char* data, tPathNode* node);
};

#endif /* PATH_BASEPATH_H */
