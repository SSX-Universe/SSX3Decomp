#ifndef BX_DLMALL_H
#define BX_DLMALL_H

#include "common.h"

// A heap chunk header (Doug Lea malloc). The low bits of size are flags.
struct malloc_chunk {
    /* 0x0 */ unsigned int prev_size;
    /* 0x4 */ unsigned int size;
};

#define PREV_INUSE 0x1
#define IS_MMAPPED 0x2

// The game's Doug Lea malloc wrapper (names from the PSP debug info). Only the members decompiled so far are
// declared.
class cDynamicMemMan {
public:
    cDynamicMemMan();
    unsigned int dlmalloc_usable_size(void* ptr);
    void init(void* heap, unsigned int size);
    void free(void* ptr);
    void dlfree(void* ptr);
    // Moves the top of the used heap, like sbrk.
    void* dlmorecore(long increment);
    void* dlmemalign(unsigned int alignment, unsigned int size);
    void* allocAlign(unsigned int alignment, unsigned int size);
    void* dlmemalignhdr(unsigned int alignment, unsigned int size, unsigned int headerSize);
    void* allocAlignHdr(unsigned int alignment, unsigned int size, unsigned int headerSize);

    /* 0x0 */ void* MallocState; // malloc_state* in the PSP build
    /* 0x4 */ char* Heap;
    /* 0x8 */ char* CoreTop;
    /* 0xC */ unsigned int HeapSize;
};

// The one dynamic heap.
extern cDynamicMemMan TheDynamicMemMan;

#endif /* BX_DLMALL_H */
