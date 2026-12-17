#ifndef BX_DYNAMICMEM_H
#define BX_DYNAMICMEM_H

#include "common.h"

// A heap chunk header (Doug Lea malloc). The low bits of size are flags.
struct malloc_chunk {
    /* 0x0 */ unsigned int prev_size;
    /* 0x4 */ unsigned int size;
    /* 0x8 */ malloc_chunk* fd; // used only while the chunk is free
    /* 0xC */ malloc_chunk* bk;
};

// The allocator's state (dlmalloc 2.7). Only what decompiled code uses is declared; size 0x378.
struct malloc_state {
    /* 0x00 */ unsigned int max_fast; // bit 1 is set while fast chunks exist
    /* 0x04 */ malloc_chunk* fastbins[11];
    /* 0x30 */ malloc_chunk* top;
    /* 0x34 */ malloc_chunk* last_remainder;
    /* 0x38 */ malloc_chunk* bins[192]; // 96 fd/bk pairs; the unsorted chunks are listed in the first
    /* 0x338 */ unsigned int binmap[3];
    /* 0x344 */ unsigned int trim_threshold;
    /* 0x348 */ unsigned int top_pad;
    /* 0x34C */ unsigned int mmap_threshold;
    /* 0x350 */ int n_mmaps;
    /* 0x354 */ int n_mmaps_max;
    /* 0x358 */ int max_n_mmaps;
    /* 0x35C */ unsigned int pagesize;
    /* 0x360 */ unsigned int morecore_properties; // bit 0: MORECORE is contiguous (MORECORE_CONTIGUOUS_BIT)
    /* 0x364 */ int mmapped_mem;
    /* 0x368 */ int sbrked_mem;
    /* 0x36C */ int max_sbrked_mem;
    /* 0x370 */ int max_mmapped_mem; // unused (no mmap); named by its place in dlmalloc 2.7's malloc_state
    /* 0x374 */ int max_total_mem;
};

// dlmalloc's usage summary (its own names). Size 0x28.
struct mallinfo {
    /* 0x00 */ int arena;
    /* 0x04 */ int ordblks;
    /* 0x08 */ int smblks;
    /* 0x0C */ int hblks;
    /* 0x10 */ int hblkhd;
    /* 0x14 */ int usmblks;
    /* 0x18 */ int fsmblks;
    /* 0x1C */ int uordblks;
    /* 0x20 */ int fordblks;
    /* 0x24 */ int keepcost;
};

// Sets up an empty allocator state (dlmalloc's malloc_init_state).
int largebin_index(unsigned int sz);
void malloc_init_state(malloc_state* av);

#define FASTCHUNKS_BIT 0x2
#define SIZE_BITS (PREV_INUSE | IS_MMAPPED)

#define PREV_INUSE 0x1
#define IS_MMAPPED 0x2

// The game's Doug Lea malloc wrapper (names from the PSP debug info). Only the members decompiled so far are
// declared.
class cDynamicMemMan {
public:
    cDynamicMemMan();
    ~cDynamicMemMan();
    unsigned int dlmalloc_usable_size(void* ptr);
    void init(void* heap, unsigned int size);
    void free(void* ptr);
    void* alloc(unsigned int size);
    bool isBlock(void* ptr); // whether the pointer lies inside the heap
    void validate(); // PSP name; empty in retail
    void dlfree(void* ptr);
    // Gives memory above the top chunk's first pad bytes back to the heap; returns 1 if any was released.
    // Gets more memory from dlmorecore for a request of nb bytes that the heap can't satisfy.
    void* sYSMALLOc(unsigned int nb, malloc_state* av);
    int sYSTRIm(unsigned int pad, malloc_state* av);
    void malloc_consolidate(malloc_state* av);
    // Moves the top of the used heap, like sbrk.
    void* dlmorecore(long increment);
    void* dlmemalign(unsigned int alignment, unsigned int size);
    // dlmalloc 2.7 names (the public API is prefixed dl; iALLOc is its internal helper).
    void* dlmalloc(unsigned int bytes);
    void* dlrealloc(void* oldmem, unsigned int bytes);
    void* dlcalloc(unsigned int n, unsigned int elemSize);
    void dlcfree(void* mem);
    void** dlindependent_calloc(unsigned int n, unsigned int elemSize, void** chunks);
    void** dlindependent_comalloc(unsigned int n, unsigned int* sizes, void** chunks);
    void** iALLOc(unsigned int n, unsigned int* sizes, int opts, void** chunks);
    void* dlvalloc(unsigned int bytes);
    void* dlpvalloc(unsigned int bytes);
    int dlmalloc_trim(unsigned int pad);
    struct mallinfo dlmallinfo();
    void dlmalloc_stats(); // PSP name; empty in retail
    int dlmallopt(int param, int value);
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

#endif /* BX_DYNAMICMEM_H */
