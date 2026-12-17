#ifndef BX_BXVECTOR_H
#define BX_BXVECTOR_H

#include "common.h"
#include <string.h>
#include "bx/memman.h"

// The game's STL vector with BXAllocator. The names are the July 17 prototype's (its symbols have
// vector<..., BXAllocator<...>>::_M_insert_aux). Only the operations decompiled code uses are written out, in the
// SGI STL's shape: an unused word (the empty allocator) in front of the start, finish and end-of-storage
// pointers. _M_insert_aux is out of line in retail (one _Unknown unit each).

// The allocation tag is the literal "StlBlock" in these template inlines (and in _List_base's, bx/bxlist.h), so an
// object gets a copy only when it instantiates one. Retail has four, each right after online/event.h's "NetEvent"
// and "ChatEvent": 0x45CDE8 (festatenetaccount's), 0x4804A8 (the one lobbyman and setupman share), and two
// that nothing references (0x46EDB0, 0x479908).

template <class T>
class BXAllocator {
public:
    BXAllocator() {}
    BXAllocator(const BXAllocator&) {}
    ~BXAllocator() {}
};

// throw() as in the SGI STL: GCC then keeps its null check around placement new.
inline void* operator new(unsigned int, void* place) throw() { return place; }

template <class T, class Alloc>
class _Vector_base {
public:
    _Vector_base(const Alloc&) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~_Vector_base() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }

    static void _M_deallocate(T* p, unsigned int count)
    {
        if (p) {
            if (count == 1) {
                operator delete(static_cast<void*>(p));
            } else {
                operator delete[](static_cast<void*>(p));
            }
        }
    }

    /* 0x0 */ char Unknown0[0x4]; // the allocator
    /* 0x4 */ T* _M_start;
    /* 0x8 */ T* _M_finish;
    /* 0xC */ T* _M_end_of_storage;
};

template <class T, class Alloc>
class vector : public _Vector_base<T, Alloc> {
public:
    vector(const Alloc& allocator = Alloc()) : _Vector_base<T, Alloc>(allocator) {}

    T* begin() const { return this->_M_start; }
    T* end() const { return this->_M_finish; }
    unsigned int size() const { return end() - begin(); }
    bool empty() const { return begin() == end(); }
    T& operator[](int index) const { return *(begin() + index); }
    T& front() const { return *begin(); }
    T& back() const { return *(end() - 1); }
    void pop_back() { --this->_M_finish; }
    void push_back(const T& value)
    {
        if (this->_M_finish != this->_M_end_of_storage) {
            construct(this->_M_finish, value);
            ++this->_M_finish;
        } else {
            _M_insert_aux(this->_M_finish, value);
        }
    }
    void erase(T* position)
    {
        if (position + 1 != end()) {
            copy(position + 1, this->_M_finish, position);
        }
        --this->_M_finish;
    }
    void erase(T* first, T* last)
    {
        copy(last, this->_M_finish, first);
        this->_M_finish = this->_M_finish - (last - first);
    }
    void clear() { erase(begin(), end()); }
    void _M_insert_aux(T* position, const T& value);

    static T* _M_allocate(unsigned int count)
    {
        if (count == 1) {
            return static_cast<T*>(operator new(sizeof(T), "StlBlock", 0x20000000, 0));
        }
        return static_cast<T*>(operator new[](count * sizeof(T), "StlBlock", 0x20000000, 0));
    }

private:
    static void construct(T* place, const T& value) { new (place) T(value); }
    // Element types are pointers, so this is a memmove.
    static T* copy(T* first, T* last, T* result)
    {
        memmove(result, first, (last - first) * sizeof(T));
        return result + (last - first);
    }
    // SGI's uninitialized_copy: a plain copy for pointer elements.
    static T* uninitialized_copy(T* first, T* last, T* result) { return copy(first, last, result); }
    static T* copy_backward(T* first, T* last, T* result)
    {
        unsigned int n = last - first;
        memmove(result - n, first, n * sizeof(T));
        return result - n;
    }
};

// SGI STL vector::_M_insert_aux: shift up in place when there is room, otherwise grow to twice the size (1 when
// empty) and copy across.
template <class T, class Alloc>
void vector<T, Alloc>::_M_insert_aux(T* position, const T& value)
{
    if (this->_M_finish != this->_M_end_of_storage) {
        construct(this->_M_finish, *(this->_M_finish - 1));
        ++this->_M_finish;
        T copyValue = value;
        copy_backward(position, this->_M_finish - 2, this->_M_finish - 1);
        *position = copyValue;
    } else {
        const unsigned int oldSize = size();
        const unsigned int len = oldSize != 0 ? 2 * oldSize : 1;
        T* newStart = _M_allocate(len);
        T* newFinish = newStart;
        newFinish = uninitialized_copy(this->_M_start, position, newStart);
        construct(newFinish, value);
        ++newFinish;
        newFinish = uninitialized_copy(position, this->_M_finish, newFinish);
        this->_M_deallocate(this->_M_start, this->_M_end_of_storage - this->_M_start);
        this->_M_start = newStart;
        this->_M_finish = newFinish;
        this->_M_end_of_storage = newStart + len;
    }
}

#endif /* BX_BXVECTOR_H */
