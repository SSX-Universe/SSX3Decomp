#ifndef INTERSECT_NASH_H
#define INTERSECT_NASH_H

#include "common.h"
#include "vector.h"

// The collision octree library. Only the declarations used by decompiled code are here.
namespace nash {

// What a node in the octree belongs to. Only the values used by decompiled code are listed.
enum NodeType {
    kNodeType2 = 2, // what rail modifiers use
};

class Node;

class Nash {
public:
    // Moves a node from the cells its old bounds covered to those of its new bounds.
    void movenode(NodeType type, Node* node, const tBoundBox& newBox, const tBoundBox& oldBox);

    /* 0x00 */ char Unknown00[0xA4];
};

}

#endif /* INTERSECT_NASH_H */
