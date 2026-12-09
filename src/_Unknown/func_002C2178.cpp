#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2178", func_002C2178);
#ifdef SKIP_ASM
// A node of the unnamed quadtree: four child links, each a node index shifted up by one with bit 0 set when the
// node has children. Size 0x8.
struct tUnknownQuadNode {
    unsigned short Children[4];
};
struct tUnknownQuadTree {
    char Unknown00[0x20];
    /* 0x20 */ tUnknownQuadNode* Nodes;
};

// Counts the node and the nodes below it (unnamed).
extern "C" int func_002C2178(tUnknownQuadTree* tree, tUnknownQuadNode* node)
{
    int count = 1;
    if (node && (node->Children[0] & 1)) {
        for (int i = 0; i < 4; i++) {
            count += func_002C2178(tree, &tree->Nodes[node->Children[i] >> 1]);
        }
    }
    return count;
}
#endif
