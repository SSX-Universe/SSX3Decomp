#ifndef BX_BXLIST_H
#define BX_BXLIST_H

#pragma interface

#include "common.h"
#include "bx/bxvector.h" // BXAllocator and placement new
#include "bx/memman.h"

// The game's STL list with BXAllocator (the July 17 prototype has list<..., BXAllocator<...>> symbols). Written in
// the SGI STL's shape, with only the operations decompiled code uses: an unused word (the empty allocator) in front
// of the sentinel node. _List_base::clear is out of line in retail.

template <class T>
struct _List_node {
    /* 0x0 */ _List_node* _M_next;
    /* 0x4 */ _List_node* _M_prev;
    /* 0x8 */ T _M_data;
};

template <class T>
struct _List_iterator {
    _List_iterator(_List_node<T>* node) : _M_node(node) {}
    _List_iterator(const _List_iterator& other) : _M_node(other._M_node) {}
    T& operator*() const { return _M_node->_M_data; }

    _List_node<T>* _M_node;
};

template <class T, class Alloc>
class _List_base {
public:
    _List_base(const Alloc& allocator) : _M_node_allocator(allocator)
    {
        _M_node = _M_get_node();
        _M_node->_M_next = _M_node;
        _M_node->_M_prev = _M_node;
    }
    ~_List_base()
    {
        clear();
        _M_put_node(_M_node);
    }
    void clear();

protected:
    static _List_node<T>* _M_get_node()
    {
        return static_cast<_List_node<T>*>(operator new(sizeof(_List_node<T>), "StlBlock", 0x20000000, 0));
    }
    static void _M_put_node(_List_node<T>* node) { operator delete(static_cast<void*>(node)); }

public:
    /* 0x0 */ Alloc _M_node_allocator;
    /* 0x4 */ _List_node<T>* _M_node;
};

template <class T, class Alloc>
class list : public _List_base<T, Alloc> {
public:
    typedef _List_iterator<T> iterator;

    list(const Alloc& allocator = Alloc()) : _List_base<T, Alloc>(allocator) {}

    iterator begin() const { return this->_M_node->_M_next; }
    iterator end() const { return this->_M_node; }
    bool empty() const { return this->_M_node->_M_next == this->_M_node; }
    T& front() const { return *begin(); }
    iterator insert(iterator position, T value)
    {
        _List_node<T>* node = _M_create_node(value);
        node->_M_next = position._M_node;
        node->_M_prev = position._M_node->_M_prev;
        position._M_node->_M_prev->_M_next = node;
        position._M_node->_M_prev = node;
        return node;
    }
    iterator erase(iterator position)
    {
        _List_node<T>* next = position._M_node->_M_next;
        _List_node<T>* prev = position._M_node->_M_prev;
        prev->_M_next = next;
        next->_M_prev = prev;
        this->_M_put_node(position._M_node);
        return next;
    }
    void push_back(T value) { insert(end(), value); } // by value: retail keeps the element in a register
    void pop_front() { erase(begin()); }

protected:
    // SGI's construct(): one more inline level than a bare placement new (LobbyMan::onauthentication's
    // push_back calls need it for retail's register allocation).
    static void construct(T* place, const T& value) { new (place) T(value); }
    _List_node<T>* _M_create_node(T value)
    {
        _List_node<T>* node = this->_M_get_node();
        construct(&node->_M_data, value);
        return node;
    }
};


// The real build links every function from asm; only the objdiff build instantiates these (an implicit
// instantiation would clash with the asm copies).
#ifdef SKIP_ASM
// Template members; inline/bxlist_1DB718 instantiates the copies.

template <class T, class Alloc>
void _List_base<T, Alloc>::clear()
{
    _List_node<T>* node = _M_node->_M_next;
    while (node != _M_node) {
        _List_node<T>* next = node;
        node = node->_M_next;
        _M_put_node(next);
    }
    _M_node->_M_next = _M_node;
    _M_node->_M_prev = _M_node;
}

#endif

// Stand-ins for _List_base<T, BXAllocator> where T isn't known yet: the out-of-line clear copies
// (func_00212788, func_00242E58, func_002670C8) take one. Same layout as _List_base: the allocator's word, then the
// sentinel node.
struct tListNode {
    /* 0x0 */ tListNode* Next;
    /* 0x4 */ tListNode* Prev;
};

struct tList {
    /* 0x0 */ int Unknown00; // the allocator's word
    /* 0x4 */ tListNode* Head; // the sentinel node
};

#endif /* BX_BXLIST_H */
