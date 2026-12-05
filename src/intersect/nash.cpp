#include "common.h"
#include "intersect/nash.h"
#include "bx/memman.h"

INCLUDE_ASM("intersect/nash", remnode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyT3);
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

INCLUDE_ASM("intersect/nash", addnode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyT3);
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

INCLUDE_ASM("intersect/nash", movenode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyN23);

INCLUDE_ASM("intersect/nash", addnode__Q24nash6OctantQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKey);

INCLUDE_ASM("intersect/nash", findkey__Q24nash4NashRQ24nash7CellKeyRC9tBoundBox);
#ifdef SKIP_ASM
// Starts at the cell around the box's centre whose level matches the box's largest side (at least level 11), then
// moves up a level until the cell holds the box.
void nash::Nash::findkey(CellKey& key, const tBoundBox& box)
{
    t4Vector size = box.MaxPoint - box.MinPoint;
    t4Vector centre = box.MinPoint + 0.5f * size;
    float m = size.x;
    if (m < size.y) {
        m = size.y;
    }
    if (m < size.z) {
        m = size.z;
    }
    float scaled = m * 0.71428573f;
    key.level = ((*(int*)&scaled >> 23) & 0xFF) - 127;
    if (key.level < 11) {
        key.level = 11;
    }
    float cell = ipow2f(key.level);
    // Each coordinate rounds down (the PSP build calls EA::Math::fFloor).
    float f = centre.x / cell;
    float t = (float)(int)f;
    int n = (int)f;
    if (f < t) {
        n--;
    }
    key.x = n;
    f = centre.y / cell;
    t = (float)(int)f;
    n = (int)f;
    if (f < t) {
        n--;
    }
    key.y = n;
    f = centre.z / cell;
    t = (float)(int)f;
    n = (int)f;
    if (f < t) {
        n--;
    }
    key.z = n;
    while (!key.isboxinside(box)) {
        key = key.parent();
    }
}
#endif

INCLUDE_ASM("intersect/nash", movenode__Q24nash4NashQ24nash8NodeTypePQ24nash4NodeRC9tBoundBoxT3);
