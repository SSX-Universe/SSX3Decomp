#ifndef INTERSECT_NASH_H
#define INTERSECT_NASH_H

#include "common.h"
#include "vector.h"

// The collision octree library. Only the declarations used by decompiled code are here.
namespace nash {

// What a node in the octree belongs to. Only the values used by decompiled code are listed.
enum NodeType {
    instance = 0, // PSP name (nash::instance): a world instance
    kNodeType2 = 2, // what rail modifiers use
};

// A node in the octree's lists (PSP layout). Size 0x8.
class Node {
public:
    /* 0x0 */ char Unknown0[0x8];
};

struct CellKey {
    /* 0x0 */ int level;
    /* 0x4 */ int x;
    /* 0x8 */ int y;
    /* 0xC */ int z;
};

class Cell;

// One of the eight trees around the origin. Size 0x14.
class Octant {
public:
    void addnode(NodeType type, Node* node, const CellKey& key);

    /* 0x00 */ CellKey rootkey;
    /* 0x10 */ Cell* rootcell;
};

class Nash {
public:
    // Moves a node from the cells its old bounds covered to those of its new bounds.
    void movenode(NodeType type, Node* node, const tBoundBox& newBox, const tBoundBox& oldBox);

    // Finds the cell that holds a box.
    static void findkey(CellKey& key, const tBoundBox& box);

    // Adds a node to the octant on the box's side of the origin.
    void addnode(NodeType type, Node* node, const tBoundBox& box)
    {
        CellKey key;
        findkey(key, box);
        octant[key.x < 0][key.y < 0][key.z < 0].addnode(type, node, key);
    }

    /* 0x00 */ Octant octant[2][2][2];
    /* 0xA0 */ unsigned int deletecount;
};

}

#endif /* INTERSECT_NASH_H */
