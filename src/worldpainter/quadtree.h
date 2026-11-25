#ifndef WORLDPAINTER_QUADTREE_H
#define WORLDPAINTER_QUADTREE_H

#include "common.h"

struct tQuadTreeNode;

// A quad tree loaded from a world painter file; its nodes follow the header. Layout from the PSP debug info.
// Size 0x28.
class cQuadTree {
public:
    // Points the node pointers at the data after the header.
    void resolve();

    /* 0x00 */ float m_scale;
    /* 0x04 */ float m_offsetX;
    /* 0x08 */ float m_offsetY;
    /* 0x0C */ int m_numUsedNodes;
    /* 0x10 */ int m_numNodes;
    /* 0x14 */ unsigned short m_root;
    /* 0x16 */ unsigned short m_pad;
    /* 0x18 */ char Unknown18[0x8]; // tQuadTreeLeafNode m_defaultNode
    /* 0x20 */ tQuadTreeNode* m_nodes;
    /* 0x24 */ tQuadTreeNode* m_freeNodes;
};

#endif /* WORLDPAINTER_QUADTREE_H */
