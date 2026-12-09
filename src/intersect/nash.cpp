#include "common.h"
#include "intersect/nash.h"
#include "bx/memman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3FC0[] = "Cell";
#endif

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
#ifdef SKIP_ASM
// Moves a node from the cell at oldKey to the one at newKey (this cell is at cellKey), freeing child cells that
// end up empty and creating those that are missing.
void nash::Cell::movenode(NodeType type, Node* node, const CellKey& oldKey, const CellKey& newKey,
                          const CellKey& cellKey)
{
    if (newKey.level == cellKey.level) {
        remnode(type, node, oldKey, cellKey);
        nodesinside[type].add(node);
    } else if (oldKey.level == cellKey.level) {
        nodesinside[type].remove(node);
        addnode(type, node, newKey, cellKey);
    } else {
        int oldShift = cellKey.level - oldKey.level - 1;
        int newShift = cellKey.level - newKey.level - 1;
        int oldX = (oldKey.x >> oldShift) - cellKey.x * 2;
        int oldY = (oldKey.y >> oldShift) - cellKey.y * 2;
        int oldZ = (oldKey.z >> oldShift) - cellKey.z * 2;
        int newX = (newKey.x >> newShift) - cellKey.x * 2;
        int newY = (newKey.y >> newShift) - cellKey.y * 2;
        int newZ = (newKey.z >> newShift) - cellKey.z * 2;
        if (oldX == newX && oldY == newY && oldZ == newZ) {
            CellKey childKey;
            childKey.level = cellKey.level - 1;
            childKey.x = cellKey.x * 2 + newX;
            childKey.y = cellKey.y * 2 + newY;
            childKey.z = cellKey.z * 2 + newZ;
            Cell*& child = children[newX][newY][newZ];
            child->movenode(type, node, oldKey, newKey, childKey);
        } else {
            CellKey oldChildKey;
            oldChildKey.level = cellKey.level - 1;
            oldChildKey.x = cellKey.x * 2 + oldX;
            oldChildKey.y = cellKey.y * 2 + oldY;
            oldChildKey.z = cellKey.z * 2 + oldZ;
            Cell*& oldChild = children[oldX][oldY][oldZ];
            oldChild->remnode(type, node, oldKey, oldChildKey);
            if (oldChild->empty()) {
                delete oldChild;
                oldChild = 0;
            }
            CellKey newChildKey;
            newChildKey.level = cellKey.level - 1;
            newChildKey.x = cellKey.x * 2 + newX;
            newChildKey.y = cellKey.y * 2 + newY;
            newChildKey.z = cellKey.z * 2 + newZ;
            Cell*& newChild = children[newX][newY][newZ];
            if (!newChild) {
                newChild = new ("Cell", 0x20000000, 0) Cell;
            }
            newChild->addnode(type, node, newKey, newChildKey);
        }
    }
}
#endif

INCLUDE_ASM("intersect/nash", addnode__Q24nash6OctantQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKey);
#ifdef SKIP_ASM
// Adds a node to the cell at key, first growing the tree upwards until its root holds that cell.
void nash::Octant::addnode(NodeType type, Node* node, const CellKey& key)
{
    if (!rootcell) {
        rootkey = key;
        rootcell = new ("Cell", 0x20000000, 0) Cell;
        rootcell->nodesinside[type].add(node);
    } else {
        while (!rootkey.ischildorself(key)) {
            CellKey parent = rootkey.parent();
            Cell* cell = new ("Cell", 0x20000000, 0) Cell(rootkey, rootcell, parent);
            rootkey = parent;
            rootcell = cell;
        }
        rootcell->addnode(type, node, key, rootkey);
    }
}
#endif

INCLUDE_ASM("intersect/nash", findkey__Q24nash4NashRQ24nash7CellKeyRC9tBoundBox);
#ifdef SKIP_ASM
// 97.11%: see docs/problematic_functions.md (an int is moved into fv1 again where retail reuses it).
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
#ifdef SKIP_ASM
// Moves a node to the cell for its new bounds, going from one octant to another when the key changes sign.
void nash::Nash::movenode(NodeType type, Node* node, const tBoundBox& newBox, const tBoundBox& oldBox)
{
    CellKey oldKey;
    findkey(oldKey, oldBox);
    CellKey newKey;
    findkey(newKey, newBox);
    if (!(newKey == oldKey)) {
        int newX = newKey.x < 0;
        int newY = newKey.y < 0;
        int newZ = newKey.z < 0;
        int oldX = oldKey.x < 0;
        int oldY = oldKey.y < 0;
        int oldZ = oldKey.z < 0;
        if (newX != oldX || newY != oldY || newZ != oldZ) {
            octant[oldX][oldY][oldZ].remnode(type, node, oldKey);
            octant[newX][newY][newZ].addnode(type, node, newKey);
        } else {
            octant[newX][newY][newZ].movenode(type, node, oldKey, newKey);
        }
    }
}
#endif
