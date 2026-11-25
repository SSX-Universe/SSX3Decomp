#ifndef BX_DLMALL_H
#define BX_DLMALL_H

#include "common.h"

// The game's Doug Lea malloc wrapper (names from the PSP debug info). Only the members decompiled so far are
// declared.
class cDynamicMemMan {
public:
    void init(void* heap, unsigned int size);
    void free(void* ptr);
    void dlfree(void* ptr);

    /* 0x0 */ char Unknown0[0x10]; // MallocState, Heap, CoreTop, HeapSize in the PSP build
};

// The one dynamic heap.
extern cDynamicMemMan TheDynamicMemMan;

#endif /* BX_DLMALL_H */
