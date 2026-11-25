#include "common.h"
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

INCLUDE_ASM("worldpainter/quadtree", cQuadTree_getFreeNode);

INCLUDE_ASM("worldpainter/quadtree", func_002C18E8);

INCLUDE_ASM("worldpainter/quadtree", func_002C1950);

INCLUDE_ASM("worldpainter/quadtree", func_002C1A00);

INCLUDE_ASM("worldpainter/quadtree", getLeaf__C9cQuadTreeff);

INCLUDE_ASM("worldpainter/quadtree", cQuadTree_exportTree);

INCLUDE_RODATA("worldpainter/quadtree", D_00485F98);

INCLUDE_RODATA("worldpainter/quadtree", D_00485FB0);

INCLUDE_RODATA("worldpainter/quadtree", D_00485FC8);

