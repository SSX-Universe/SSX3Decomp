#include "common.h"
#include <string.h>
#include "bx/memman.h"
#include "worldpainter/quadtree.h"

INCLUDE_ASM("worldpainter/quadtree", func_002C16A8);

INCLUDE_ASM("worldpainter/quadtree", func_002C16B8);

INCLUDE_ASM("worldpainter/quadtree", func_002C1718);

INCLUDE_ASM("worldpainter/quadtree", func_002C1728);

INCLUDE_ASM("worldpainter/quadtree", resolve__9cQuadTree);
#ifdef SKIP_ASM
void cQuadTree::resolve()
{
    m_nodes = reinterpret_cast<tQuadTreeNode*>(this + 1);
    m_freeNodes = m_nodes;
}
#endif

INCLUDE_ASM("worldpainter/quadtree", func_002C17D0__9cQuadTree);
#ifdef SKIP_ASM
// 92.97% (same behaviour): see docs/problematic_functions.md.
// A free node's first word is the index of the next free one; node 0 ends the list.
unsigned short cQuadTree::func_002C17D0()
{
    if (m_freeNodes == m_nodes) {
        tQuadTreeNode* nodes = reinterpret_cast<tQuadTreeNode*>(
            new ("QuadTreeNodeList", 0, 0) char[(m_numNodes + 0x400) * sizeof(tQuadTreeNode)]);
        if (m_nodes) {
            memcpy(nodes, m_nodes, m_numNodes * sizeof(tQuadTreeNode));
        }
        for (int i = m_numNodes; i < m_numNodes + 0x3FF; i++) {
            nodes[i].m_subNode.m_children[0] = i + 1;
        }
        m_freeNodes = &nodes[m_numNodes];
        nodes[m_numNodes + 0x3FF].m_subNode.m_children[0] = 0;
        m_numNodes += 0x400;
        if (m_nodes) {
            delete[] m_nodes;
        }
        m_nodes = nodes;
    }
    unsigned short index = static_cast<unsigned int>(reinterpret_cast<char*>(m_freeNodes)
                                                     - reinterpret_cast<char*>(m_nodes)) / sizeof(tQuadTreeNode);
    m_freeNodes = &m_nodes[m_freeNodes->m_subNode.m_children[0]];
    m_numUsedNodes++;
    return index;
}
#endif

INCLUDE_ASM("worldpainter/quadtree", func_002C18E8);

INCLUDE_ASM("worldpainter/quadtree", func_002C1950);

INCLUDE_ASM("worldpainter/quadtree", func_002C1A00);

INCLUDE_ASM("worldpainter/quadtree", getLeaf__C9cQuadTreeff);
#ifdef SKIP_ASM
// Walks down from the root, one bit of each 15-bit coordinate per level.
const tQuadTreeLeafNode* cQuadTree::getLeaf(float x, float y) const
{
    int cellX = convertX(x);
    int cellY = convertY(y);
    if (static_cast<unsigned int>(cellX) > 0x7FFF || static_cast<unsigned int>(cellY) > 0x7FFF) {
        return &m_defaultNode;
    }
    unsigned short bitsX = static_cast<unsigned short>(cellX) << 1;
    unsigned short bitsY = static_cast<unsigned short>(cellY) << 1;
    const tQuadTreeNode* node = &m_nodes[m_root];
    while (node->isSubNode()) {
        node = &m_nodes[node->getSubNode(bitsX >> 15, bitsY >> 15)];
        bitsX <<= 1;
        bitsY <<= 1;
    }
    return node->getLeaf();
}
#endif

INCLUDE_ASM("worldpainter/quadtree", cQuadTree_exportTree);

INCLUDE_RODATA("worldpainter/quadtree", D_00485F98);

INCLUDE_RODATA("worldpainter/quadtree", D_00485FB0);

INCLUDE_RODATA("worldpainter/quadtree", D_00485FC8);

