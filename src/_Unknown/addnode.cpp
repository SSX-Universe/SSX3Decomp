#include "common.h"
#include "intersect/nash.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/addnode", addnode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyT3);
#ifdef SKIP_ASM
// Adds a node to the cell at key (this cell is at cellKey), creating the cells on the way down.
void nash::Cell::addnode(NodeType type, Node* node, const CellKey& key, const CellKey& cellKey)
{
    CellKey current = cellKey;
    Cell* cell = this;
    while (current.level != key.level) {
        int shift = current.level - key.level - 1;
        int x = (key.x >> shift) - current.x * 2;
        int y = (key.y >> shift) - current.y * 2;
        int z = (key.z >> shift) - current.z * 2;
        current.level = current.level - 1;
        current.x = current.x * 2 + x;
        current.y = current.y * 2 + y;
        current.z = current.z * 2 + z;
        Cell*& child = cell->children[x][y][z];
        if (!child) {
            child = new ("Cell", 0x20000000, 0) Cell;
        }
        cell = child;
    }
    cell->nodesinside[type].add(node);
}
#endif
