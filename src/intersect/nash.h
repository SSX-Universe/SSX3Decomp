#ifndef INTERSECT_NASH_H
#define INTERSECT_NASH_H

#include "common.h"
#include "vector.h"
#include "realmem.h"

// The collision octree library. Only the declarations used by decompiled code are here.
namespace nash {

// What a node in the octree belongs to. Only the values used by decompiled code are listed.
enum NodeType {
    instance = 0, // PSP name (nash::instance): a world instance
    kNodeType2 = 2, // what rail modifiers use
};

// A node in the octree's lists (PSP layout). Size 0x8.
class Node {
public:
    /* 0x0 */ Node* next;
    /* 0x4 */ Node* prev;
};

struct CellKey {
    // Whether the box overlaps this key's cell (PSP name).
    bool iscrossingbox(const tBoundBox& box) const;

    /* 0x0 */ int level;
    /* 0x4 */ int x;
    /* 0x8 */ int y;
    /* 0xC */ int z;
};

// A singly linked list of nodes (PSP layout). Size 0x4.
class NodeList {
public:
    NodeList() : head(0) {}

    bool empty() const
    {
        return head == 0;
    }

    void add(Node* node)
    {
        if (head) {
            head->prev = node;
        }
        node->next = head;
        node->prev = 0;
        head = node;
    }

    void remove(Node* node)
    {
        if (node->next) {
            node->next->prev = node->prev;
        }
        if (node->prev) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }
    }

    /* 0x0 */ Node* head;
};

// A cell of the octree (PSP layout). Size 0x2C.
class Cell {
public:
    Cell() { MEM_fill(children, 0, sizeof(children)); }

    void addnode(NodeType type, Node* node, const CellKey& key, const CellKey& cellKey);
    void remnode(NodeType type, Node* node, const CellKey& key, const CellKey& cellKey);

    // Calls the callback on this cell and on the cells below it.
    template <class T> void descend(const T& callback) const;

    bool empty()
    {
        if (children[0][0][0] || children[0][0][1] || children[0][1][0] || children[0][1][1]
            || children[1][0][0] || children[1][0][1] || children[1][1][0] || children[1][1][1]) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            if (!nodesinside[i].empty()) {
                return false;
            }
        }
        return true;
    }

    /* 0x00 */ Cell* children[2][2][2];
    /* 0x20 */ NodeList nodesinside[3];
};

template <class T> void Cell::descend(const T& callback) const
{
    callback(*this);
    if (children[0][0][0]) {
        children[0][0][0]->descend(callback);
    }
    if (children[0][0][1]) {
        children[0][0][1]->descend(callback);
    }
    if (children[0][1][0]) {
        children[0][1][0]->descend(callback);
    }
    if (children[0][1][1]) {
        children[0][1][1]->descend(callback);
    }
    if (children[1][0][0]) {
        children[1][0][0]->descend(callback);
    }
    if (children[1][0][1]) {
        children[1][0][1]->descend(callback);
    }
    if (children[1][1][0]) {
        children[1][1][0]->descend(callback);
    }
    if (children[1][1][1]) {
        children[1][1][1]->descend(callback);
    }
}

// One of the eight trees around the origin. Size 0x14.
class Octant {
public:
    void addnode(NodeType type, Node* node, const CellKey& key);

    // Takes a node out of the tree, freeing the root cell once nothing is left in it.
    void remnode(NodeType type, Node* node, const CellKey& key)
    {
        rootcell->remnode(type, node, key, rootkey);
        if (rootcell->empty()) {
            delete rootcell;
            rootcell = 0;
        }
    }

    /* 0x00 */ CellKey rootkey;
    /* 0x10 */ Cell* rootcell;
};

class Nash {
public:
    // Moves a node from the cells its old bounds covered to those of its new bounds.
    void movenode(NodeType type, Node* node, const tBoundBox& newBox, const tBoundBox& oldBox);

    // Finds the cell that holds a box.
    static void findkey(CellKey& key, const tBoundBox& box);

    // Adds a node to the octant on the box's side of the origin.
    void addnode(NodeType type, Node* node, const tBoundBox& box)
    {
        CellKey key;
        findkey(key, box);
        octant[key.x < 0][key.y < 0][key.z < 0].addnode(type, node, key);
    }

    // Removes a node from the octant on the box's side of the origin.
    void remnode(NodeType type, Node* node, const tBoundBox& box)
    {
        deletecount++;
        CellKey key;
        findkey(key, box);
        octant[key.x < 0][key.y < 0][key.z < 0].remnode(type, node, key);
    }

    unsigned int getdeletecount() { return deletecount; } // PSP name

    /* 0x00 */ Octant octant[2][2][2];
    /* 0xA0 */ unsigned int deletecount;
};

}

#endif /* INTERSECT_NASH_H */
