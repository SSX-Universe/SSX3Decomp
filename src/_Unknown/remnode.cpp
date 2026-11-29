#include "common.h"
#include "intersect/nash.h"

INCLUDE_ASM("_Unknown/remnode", remnode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyT3);
#ifdef SKIP_ASM
// Takes a node out of the cell at key (this cell is at cellKey), freeing child cells that end up empty.
void nash::Cell::remnode(NodeType type, Node* node, const CellKey& key, const CellKey& cellKey)
{
    if (key.level == cellKey.level) {
        nodesinside[type].remove(node);
    } else {
        int shift = cellKey.level - key.level - 1;
        int x = (key.x >> shift) - cellKey.x * 2;
        int y = (key.y >> shift) - cellKey.y * 2;
        int z = (key.z >> shift) - cellKey.z * 2;
        CellKey childKey;
        childKey.level = cellKey.level - 1;
        childKey.x = cellKey.x * 2 + x;
        childKey.y = cellKey.y * 2 + y;
        childKey.z = cellKey.z * 2 + z;
        Cell*& child = children[x][y][z];
        child->remnode(type, node, key, childKey);
        if (child->empty()) {
            delete child;
            child = 0;
        }
    }
}
#endif
