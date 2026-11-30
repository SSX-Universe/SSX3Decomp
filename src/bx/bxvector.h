#ifndef BX_BXVECTOR_H
#define BX_BXVECTOR_H

#include "common.h"
#include <string.h>

// The game's STL vector with BXAllocator. The names are the July 17 prototype's (its symbols have
// vector<..., BXAllocator<...>>::_M_insert_aux). Only the operations decompiled code uses are written out, in the
// SGI STL's shape: an unused word (the empty allocator) in front of the start, finish and end-of-storage
// pointers. _M_insert_aux is out of line in retail (one _Unknown unit each).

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

private:
    static void construct(T* place, const T& value) { new (place) T(value); }
    // Element types are pointers, so this is a memmove.
    static T* copy(T* first, T* last, T* result)
    {
        memmove(result, first, (last - first) * sizeof(T));
        return result + (last - first);
    }
};

#endif /* BX_BXVECTOR_H */
