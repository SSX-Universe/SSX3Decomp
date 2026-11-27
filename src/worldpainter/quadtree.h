#ifndef WORLDPAINTER_QUADTREE_H
#define WORLDPAINTER_QUADTREE_H

#include "common.h"

// A leaf of the quad tree. Size 0x8.
struct tQuadTreeLeafNode {
    unsigned int getKey() const { return m_key; }

    /* 0x0 */ void* m_data;
    /* 0x4 */ unsigned int m_key;
};

// A branch node: the four children, each a node index shifted up by one (bit 0 is the flags' sub-node bit).
struct tQuadTreeSubNode {
    unsigned short getSubNode(unsigned short x, unsigned short y) const { return m_children[(x << 1) | y] >> 1; }

    /* 0x0 */ unsigned short m_children[4];
};

struct tQuadTreeNodeFlags {
    bool isSubNode() const { return m_flags[0] & 1; }

    /* 0x0 */ unsigned short m_flags[4];
};

// One node of the tree: a branch or a leaf. Size 0x8.
union tQuadTreeNode {
    bool isSubNode() const { return m_flags.isSubNode(); }
    unsigned short getSubNode(unsigned short x, unsigned short y) const { return m_subNode.getSubNode(x, y); }
    const tQuadTreeLeafNode* getLeaf() const
    {
        const tQuadTreeLeafNode* leaf = 0;
        if (!isSubNode()) {
            leaf = &m_leaf;
        }
        return leaf;
    }

    tQuadTreeNodeFlags m_flags;
    tQuadTreeSubNode m_subNode;
    tQuadTreeLeafNode m_leaf;
};

// A quad tree loaded from a world painter file; its nodes follow the header. Layout from the PSP debug info.
// Size 0x28.
class cQuadTree {
public:
    // Points the node pointers at the data after the header.
    void resolve();
    // Takes a node off the free list, adding 1024 nodes when it is empty, and returns its index.
    unsigned short func_002C17D0();
    const tQuadTreeLeafNode* getLeaf(float x, float y) const;
    int convertX(float x) const { return static_cast<int>((x - m_offsetX) * m_scale); }
    int convertY(float y) const { return static_cast<int>((y - m_offsetY) * m_scale); }

    /* 0x00 */ float m_scale;
    /* 0x04 */ float m_offsetX;
    /* 0x08 */ float m_offsetY;
    /* 0x0C */ int m_numUsedNodes;
    /* 0x10 */ int m_numNodes;
    /* 0x14 */ unsigned short m_root;
    /* 0x16 */ unsigned short m_pad;
    /* 0x18 */ tQuadTreeLeafNode m_defaultNode; // returned for positions outside the tree
    /* 0x20 */ tQuadTreeNode* m_nodes;
    /* 0x24 */ tQuadTreeNode* m_freeNodes;
};

#endif /* WORLDPAINTER_QUADTREE_H */
