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
void nash::Cell::remnode(NodeType type, Node* node, const CellKey& key, const CellKey& mykey)
{
    if (key.level == mykey.level) {
        nodesinside[type].remove(node);
    } else {
        int shift = mykey.level - key.level - 1;
        int x = (key.x >> shift) - mykey.x * 2;
        int y = (key.y >> shift) - mykey.y * 2;
        int z = (key.z >> shift) - mykey.z * 2;
        CellKey childKey;
        childKey.level = mykey.level - 1;
        childKey.x = mykey.x * 2 + x;
        childKey.y = mykey.y * 2 + y;
        childKey.z = mykey.z * 2 + z;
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
void nash::Cell::addnode(NodeType type, Node* node, const CellKey& key, const CellKey& mykey)
{
    CellKey ikey = mykey;
    Cell* icell = this;
    while (ikey.level != key.level) {
        int shift = ikey.level - key.level - 1;
        int x = (key.x >> shift) - ikey.x * 2;
        int y = (key.y >> shift) - ikey.y * 2;
        int z = (key.z >> shift) - ikey.z * 2;
        ikey.level = ikey.level - 1;
        ikey.x = ikey.x * 2 + x;
        ikey.y = ikey.y * 2 + y;
        ikey.z = ikey.z * 2 + z;
        Cell*& child = icell->children[x][y][z];
        if (!child) {
            child = new ("Cell", 0x20000000, 0) Cell;
        }
        icell = child;
    }
    icell->nodesinside[type].add(node);
}
#endif

INCLUDE_ASM("intersect/nash", movenode__Q24nash4CellQ24nash8NodeTypePQ24nash4NodeRCQ24nash7CellKeyN23);
#ifdef SKIP_ASM
// Moves a node from the cell at oldKey to the one at newKey (this cell is at cellKey), freeing child cells that
// end up empty and creating those that are missing.
void nash::Cell::movenode(NodeType type, Node* node, const CellKey& oldkey, const CellKey& newkey,
                          const CellKey& mykey)
{
    if (newkey.level == mykey.level) {
        remnode(type, node, oldkey, mykey);
        nodesinside[type].add(node);
    } else if (oldkey.level == mykey.level) {
        nodesinside[type].remove(node);
        addnode(type, node, newkey, mykey);
    } else {
        int oldShift = mykey.level - oldkey.level - 1;
        int newShift = mykey.level - newkey.level - 1;
        int oldX = (oldkey.x >> oldShift) - mykey.x * 2;
        int oldY = (oldkey.y >> oldShift) - mykey.y * 2;
        int oldZ = (oldkey.z >> oldShift) - mykey.z * 2;
        int newX = (newkey.x >> newShift) - mykey.x * 2;
        int newY = (newkey.y >> newShift) - mykey.y * 2;
        int newZ = (newkey.z >> newShift) - mykey.z * 2;
        if (oldX == newX && oldY == newY && oldZ == newZ) {
            CellKey childKey;
            childKey.level = mykey.level - 1;
            childKey.x = mykey.x * 2 + newX;
            childKey.y = mykey.y * 2 + newY;
            childKey.z = mykey.z * 2 + newZ;
            Cell*& child = children[newX][newY][newZ];
            child->movenode(type, node, oldkey, newkey, childKey);
        } else {
            CellKey oldChildKey;
            oldChildKey.level = mykey.level - 1;
            oldChildKey.x = mykey.x * 2 + oldX;
            oldChildKey.y = mykey.y * 2 + oldY;
            oldChildKey.z = mykey.z * 2 + oldZ;
            Cell*& oldChild = children[oldX][oldY][oldZ];
            oldChild->remnode(type, node, oldkey, oldChildKey);
            if (oldChild->empty()) {
                delete oldChild;
                oldChild = 0;
            }
            CellKey newChildKey;
            newChildKey.level = mykey.level - 1;
            newChildKey.x = mykey.x * 2 + newX;
            newChildKey.y = mykey.y * 2 + newY;
            newChildKey.z = mykey.z * 2 + newZ;
            Cell*& newChild = children[newX][newY][newZ];
            if (!newChild) {
                newChild = new ("Cell", 0x20000000, 0) Cell;
            }
            newChild->addnode(type, node, newkey, newChildKey);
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
// Starts at the cell around the box's centre whose level matches the box's largest side (at least level 11), then
// moves up a level until the cell holds the box.
// Rounds down to an int (the PSP build calls EA::Math::fFloor here; this int form is file-local): the conversion and
// its float copy stay in the FPU.
static inline int floorToInt(float f)
{
    float t;
    int n;
    asm("cvt.w.s %0, %2\n\tmfc1 %1, %0\n\tcvt.s.w %0, %0" : "=&f"(t), "=r"(n) : "f"(f));
    if (f < t) {
        n--;
    }
    return n;
}

void nash::Nash::findkey(CellKey& key, const tBoundBox& box)
{
    t4Vector size = box.MaxPoint - box.MinPoint;
    t4Vector centre = box.MinPoint + 0.5f * size;
    float m = size.Vector.X;
    if (m < size.Vector.Y) {
        m = size.Vector.Y;
    }
    if (m < size.Vector.Z) {
        m = size.Vector.Z;
    }
    float scaled = m * 0.71428573f;
    key.level = ((*(int*)&scaled >> 23) & 0xFF) - 127;
    if (key.level < 11) {
        key.level = 11;
    }
    float cell = ipow2f(key.level);
    key.x = floorToInt(centre.Vector.X / cell);
    key.y = floorToInt(centre.Vector.Y / cell);
    key.z = floorToInt(centre.Vector.Z / cell);
    while (!key.isboxinside(box)) {
        key = key.parent();
    }
}
#endif

INCLUDE_ASM("intersect/nash", movenode__Q24nash4NashQ24nash8NodeTypePQ24nash4NodeRC9tBoundBoxT3);
#ifdef SKIP_ASM
// Moves a node to the cell for its new bounds, going from one octant to another when the key changes sign.
void nash::Nash::movenode(NodeType type, Node* node, const tBoundBox& newbox, const tBoundBox& oldbox)
{
    CellKey oldKey;
    findkey(oldKey, oldbox);
    CellKey newKey;
    findkey(newKey, newbox);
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
