#include "common.h"
#include "bx/dlmall.h"
#include "realmem.h"
#include <errno.h>

INCLUDE_ASM("bx/dlmall", largebin_index__FUi);
#ifdef SKIP_ASM
// dlmalloc 2.7.2's large bin index for a chunk size (the portable "Hacker's Delight" bit search).
int largebin_index(unsigned int sz)
{
    unsigned int x = sz >> 8;
    unsigned int m;

    if (x >= 0x10000) {
        return 95; // NBINS - 1
    }
    unsigned int n = ((x - 0x100) >> 16) & 8;
    x <<= n;
    m = ((x - 0x1000) >> 16) & 4;
    n += m;
    x <<= m;
    m = ((x - 0x4000) >> 16) & 2;
    n += m;
    x = (x << m) >> 14;
    m = 13 - n + (x & ~(x >> 1));

    return 32 + (m << 2) + ((sz >> (m + 6)) & 3); // NSMALLBINS + ...
}
#endif

INCLUDE_ASM("bx/dlmall", malloc_init_state__FP12malloc_state);
#ifdef SKIP_ASM
// dlmalloc 2.7.2's malloc_init_state: every bin starts as an empty circular list.
void malloc_init_state(malloc_state* av)
{
    int i;
    malloc_chunk* bin;

    for (i = 1; i < 96; ++i) { // NBINS
        // bin_at(av, i): a chunk header whose fd and bk are the bin's two list pointers
        bin = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(&av->bins[i << 1]) - 2 * sizeof(unsigned int));
        bin->fd = bin->bk = bin;
    }

    av->top_pad = 0;
    av->n_mmaps_max = 0;
    av->mmap_threshold = 0x40000;
    av->trim_threshold = 0x8000;
    av->morecore_properties |= 0x1; // dlmalloc's set_noncontiguous
    av->max_fast = 0x50 | (av->max_fast & (FASTCHUNKS_BIT | 0x1)); // set_max_fast(av, 72)
    av->top = reinterpret_cast<malloc_chunk*>(&av->bins[0]); // initial_top: the unsorted bin
    av->pagesize = 0x1000;
}
#endif

INCLUDE_ASM("bx/dlmall", sYSMALLOc__14cDynamicMemManUiP12malloc_state);

INCLUDE_ASM("bx/dlmall", sYSTRIm__14cDynamicMemManUiP12malloc_state);
#ifdef SKIP_ASM
// dlmalloc 2.7's sYSTRIm, with dlmorecore as MORECORE.
int cDynamicMemMan::sYSTRIm(unsigned int pad, malloc_state* av)
{
    unsigned int pagesz = av->pagesize;
    long top_size = av->top->size & ~SIZE_BITS;
    long extra = ((top_size - pad - 0x10 + (pagesz - 1)) / pagesz - 1) * pagesz; // 0x10 is MINSIZE
    if (extra > 0) {
        char* current_brk = static_cast<char*>(dlmorecore(0));
        if (current_brk == reinterpret_cast<char*>(av->top) + top_size) {
            dlmorecore(-extra);
            char* new_brk = static_cast<char*>(dlmorecore(0));
            if (new_brk != reinterpret_cast<char*>(0xFFFFFFFF)) { // MORECORE_FAILURE
                long released = current_brk - new_brk;
                if (released != 0) {
                    av->sbrked_mem -= released;
                    av->top->size = (top_size - released) | PREV_INUSE;
                    return 1;
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/dlmall", dlmalloc__14cDynamicMemManUi);

INCLUDE_ASM("bx/dlmall", dlfree__14cDynamicMemManPv);
#ifdef SKIP_ASM
// dlmalloc 2.7's free: a small chunk goes to its fast bin; otherwise the chunk is merged with its free
// neighbours, and a large result consolidates the fast bins and trims the top of the heap.
void cDynamicMemMan::dlfree(void* ptr)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    malloc_chunk* p;
    malloc_chunk** fb;
    malloc_chunk* nextChunk;
    malloc_chunk* bck;
    malloc_chunk* fwd;
    unsigned int size;
    unsigned int nextSize;
    unsigned int prevSize;
    int nextInUse;

    if (ptr != 0) {
        size = static_cast<unsigned int*>(ptr)[-1] & ~SIZE_BITS;
        p = reinterpret_cast<malloc_chunk*>(static_cast<char*>(ptr) - 2 * sizeof(unsigned int));
        if (size <= av->max_fast) {
            av->max_fast |= FASTCHUNKS_BIT | 0x1; // 0x1: dlmalloc's ANYCHUNKS_BIT
            fb = &av->fastbins[(size >> 3) - 2];
            *static_cast<malloc_chunk**>(ptr) = *fb;
            *fb = p;
        } else if (!(static_cast<unsigned int*>(ptr)[-1] & IS_MMAPPED)) {
            av->max_fast |= 0x1;
            nextChunk = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + size);
            nextSize = nextChunk->size & ~SIZE_BITS;
            if (!(p->size & PREV_INUSE)) {
                prevSize = p->prev_size;
                size += prevSize;
                p = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) - prevSize);
                fwd = p->fd;
                bck = p->bk;
                fwd->bk = bck;
                bck->fd = fwd;
            }
            if (nextChunk != av->top) {
                nextInUse = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(nextChunk) + nextSize)->size
                    & PREV_INUSE;
                nextChunk->size = nextSize;
                if (!nextInUse) {
                    size += nextSize;
                    fwd = nextChunk->fd;
                    bck = nextChunk->bk;
                    fwd->bk = bck;
                    bck->fd = fwd;
                }
                fwd = reinterpret_cast<malloc_chunk*>(&av->bins[0])->fd;
                p->bk = reinterpret_cast<malloc_chunk*>(&av->bins[0]);
                p->fd = fwd;
                reinterpret_cast<malloc_chunk*>(&av->bins[0])->fd = p;
                fwd->bk = p;
                p->size = size | PREV_INUSE;
                reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + size)->prev_size = size;
            } else {
                size += nextSize;
                p->size = size | PREV_INUSE;
                av->top = p;
            }
            if (size >= 0x4000) { // dlmalloc's FASTBIN_CONSOLIDATION_THRESHOLD
                if (av->max_fast & FASTCHUNKS_BIT) {
                    malloc_consolidate(av);
                }
                if ((av->top->size & ~SIZE_BITS) >= av->trim_threshold) {
                    sYSTRIm(av->top_pad, av);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/dlmall", malloc_consolidate__14cDynamicMemManP12malloc_state);
#ifdef SKIP_ASM
// Empties the fast bins: each chunk is merged with its free neighbours and goes to the unsorted bin or the
// top chunk (dlmalloc's malloc_consolidate). An uninitialised state is set up instead.
void cDynamicMemMan::malloc_consolidate(malloc_state* av)
{
    malloc_chunk** fb;
    malloc_chunk** maxfb;
    malloc_chunk* p;
    malloc_chunk* nextp;
    malloc_chunk* unsortedBin;
    malloc_chunk* firstUnsorted;
    malloc_chunk* nextChunk;
    unsigned int size;
    unsigned int nextSize;
    unsigned int prevSize;
    int nextInUse;
    malloc_chunk* bck;
    malloc_chunk* fwd;

    if (av->max_fast != 0) {
        av->max_fast &= ~FASTCHUNKS_BIT;
        unsortedBin = reinterpret_cast<malloc_chunk*>(&av->bins[0]);
        maxfb = &av->fastbins[(av->max_fast >> 3) - 2];
        fb = &av->fastbins[0];
        do {
            if ((p = *fb) != 0) {
                *fb = 0;
                do {
                    nextp = p->fd;
                    size = p->size & ~PREV_INUSE;
                    nextChunk = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + size);
                    nextSize = nextChunk->size & ~SIZE_BITS;
                    if (!(p->size & PREV_INUSE)) {
                        prevSize = p->prev_size;
                        size += prevSize;
                        p = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) - prevSize);
                        fwd = p->fd;
                        bck = p->bk;
                        fwd->bk = bck;
                        bck->fd = fwd;
                    }
                    if (nextChunk != av->top) {
                        nextInUse = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(nextChunk) + nextSize)->size
                            & PREV_INUSE;
                        nextChunk->size = nextSize;
                        if (!nextInUse) {
                            size += nextSize;
                            fwd = nextChunk->fd;
                            bck = nextChunk->bk;
                            fwd->bk = bck;
                            bck->fd = fwd;
                        }
                        firstUnsorted = unsortedBin->fd;
                        unsortedBin->fd = p;
                        firstUnsorted->bk = p;
                        p->size = size | PREV_INUSE;
                        p->bk = unsortedBin;
                        p->fd = firstUnsorted;
                        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + size)->prev_size = size;
                    } else {
                        size += nextSize;
                        p->size = size | PREV_INUSE;
                        av->top = p;
                    }
                } while ((p = nextp) != 0);
            }
        } while (fb++ != maxfb);
    } else {
        malloc_init_state(av);
    }
}
#endif

INCLUDE_ASM("bx/dlmall", dlrealloc__14cDynamicMemManPvUi);

INCLUDE_ASM("bx/dlmall", dlmemalign__14cDynamicMemManUiUi);
#ifdef SKIP_ASM
// dlmalloc 2.7's memalign: over-allocates, then gives back the space before and after the aligned chunk.
void* cDynamicMemMan::dlmemalign(unsigned int alignment, unsigned int bytes)
{
    if (alignment <= 16) { // MALLOC_ALIGNMENT
        return dlmalloc(bytes);
    }
    if (alignment < 16) { // MINSIZE
        alignment = 16;
    }
    if ((alignment & (alignment - 1)) != 0) {
        unsigned int a = 32; // MALLOC_ALIGNMENT * 2
        while (a < alignment) {
            a <<= 1;
        }
        alignment = a;
    }

    // checked_request2size(bytes, nb)
    if (bytes >= static_cast<unsigned int>(-32)) {
        errno = ENOMEM;
        return 0;
    }
    unsigned int nb = (bytes + 4 + 15 < 16) ? 16 : (bytes + 4 + 15) & ~15u;

    char* m = static_cast<char*>(dlmalloc(nb + alignment + 16));
    if (m == 0) {
        return 0;
    }
    malloc_chunk* p = reinterpret_cast<malloc_chunk*>(m - 8);

    if (reinterpret_cast<unsigned int>(m) % alignment != 0) {
        // The first aligned spot that leaves room for a free chunk in front.
        char* brk = reinterpret_cast<char*>(
            ((reinterpret_cast<unsigned int>(m) + alignment - 1) & -static_cast<int>(alignment)) - 8);
        if (static_cast<unsigned int>(brk - reinterpret_cast<char*>(p)) < 16) {
            brk += alignment;
        }
        malloc_chunk* newp = reinterpret_cast<malloc_chunk*>(brk);
        unsigned int leadsize = brk - reinterpret_cast<char*>(p);
        unsigned int newsize = (p->size & ~SIZE_BITS) - leadsize;

        if (p->size & IS_MMAPPED) {
            newp->prev_size = p->prev_size + leadsize;
            newp->size = newsize | IS_MMAPPED;
            return brk + 8;
        }

        newp->size = newsize | PREV_INUSE;
        reinterpret_cast<malloc_chunk*>(brk + newsize)->size |= PREV_INUSE;
        p->size = (p->size & PREV_INUSE) | leadsize;
        dlfree(m);
        p = newp;
    }

    // Give back spare room at the end.
    if (!(p->size & IS_MMAPPED)) {
        unsigned int size = p->size & ~SIZE_BITS;
        if (size > nb + 16) {
            unsigned int remainderSize = size - nb;
            malloc_chunk* remainder = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
            remainder->size = remainderSize | PREV_INUSE;
            p->size = (p->size & PREV_INUSE) | nb;
            dlfree(reinterpret_cast<char*>(remainder) + 8);
        }
    }
    return reinterpret_cast<char*>(p) + 8;
}
#endif

INCLUDE_ASM("bx/dlmall", dlmemalignhdr__14cDynamicMemManUiUiUi);
#ifdef SKIP_ASM
// dlmemalign that aligns the memory after a header of headerSize bytes rather than its start.
void* cDynamicMemMan::dlmemalignhdr(unsigned int alignment, unsigned int bytes, unsigned int headerSize)
{
    if (alignment <= 16) { // MALLOC_ALIGNMENT
        return dlmalloc(bytes);
    }
    if (alignment < 16) { // MINSIZE
        alignment = 16;
    }
    if ((alignment & (alignment - 1)) != 0) {
        unsigned int a = 32; // MALLOC_ALIGNMENT * 2
        while (a < alignment) {
            a <<= 1;
        }
        alignment = a;
    }

    bytes += headerSize;

    // checked_request2size(bytes, nb)
    if (bytes >= static_cast<unsigned int>(-32)) {
        errno = ENOMEM;
        return 0;
    }
    unsigned int nb = (bytes + 4 + 15 < 16) ? 16 : (bytes + 4 + 15) & ~15u;

    char* m = static_cast<char*>(dlmalloc(nb + alignment + 16));
    if (m == 0) {
        return 0;
    }
    malloc_chunk* p = reinterpret_cast<malloc_chunk*>(m - 8);

    if (reinterpret_cast<unsigned int>(m + headerSize) % alignment != 0) {
        // The first aligned spot that leaves room for a free chunk in front.
        char* brk = reinterpret_cast<char*>(
            ((reinterpret_cast<unsigned int>(m + headerSize) + alignment - 1) & -static_cast<int>(alignment)) - headerSize -
            8);
        if (static_cast<unsigned int>(brk - reinterpret_cast<char*>(p)) < 16) {
            brk += alignment;
        }
        malloc_chunk* newp = reinterpret_cast<malloc_chunk*>(brk);
        unsigned int leadsize = brk - reinterpret_cast<char*>(p);
        unsigned int newsize = (p->size & ~SIZE_BITS) - leadsize;

        if (p->size & IS_MMAPPED) {
            newp->prev_size = p->prev_size + leadsize;
            newp->size = newsize | IS_MMAPPED;
            return brk + 8;
        }

        newp->size = newsize | PREV_INUSE;
        reinterpret_cast<malloc_chunk*>(brk + newsize)->size |= PREV_INUSE;
        p->size = (p->size & PREV_INUSE) | leadsize;
        dlfree(m);
        p = newp;
    }

    // Give back spare room at the end.
    if (!(p->size & IS_MMAPPED)) {
        unsigned int size = p->size & ~SIZE_BITS;
        if (size > nb + 16) {
            unsigned int remainderSize = size - nb;
            malloc_chunk* remainder = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
            remainder->size = remainderSize | PREV_INUSE;
            p->size = (p->size & PREV_INUSE) | nb;
            dlfree(reinterpret_cast<char*>(remainder) + 8);
        }
    }
    return reinterpret_cast<char*>(p) + 8;
}
#endif

INCLUDE_ASM("bx/dlmall", dlcalloc__14cDynamicMemManUiUi);
#ifdef SKIP_ASM
// dlmalloc 2.7's calloc: small chunks are cleared word by word, larger ones with MEM_fill.
void* cDynamicMemMan::dlcalloc(unsigned int n, unsigned int elemSize)
{
    void* mem = dlmalloc(n * elemSize);
    if (mem != 0) {
        unsigned int size = static_cast<unsigned int*>(mem)[-1];
        if (!(size & IS_MMAPPED)) {
            unsigned int* d = static_cast<unsigned int*>(mem);
            unsigned int clearsize = (size & ~SIZE_BITS) - 4;
            unsigned int nclears = clearsize / 4;
            if (nclears > 9) {
                MEM_fill(d, 0, clearsize);
            } else {
                d[0] = 0;
                d[1] = 0;
                d[2] = 0;
                if (nclears > 4) {
                    d[3] = 0;
                    d[4] = 0;
                    if (nclears > 6) {
                        d[5] = 0;
                        d[6] = 0;
                        if (nclears > 8) {
                            d[7] = 0;
                            d[8] = 0;
                        }
                    }
                }
            }
        } else {
            MEM_fill(mem, 0, (size & ~SIZE_BITS) - 8);
        }
    }
    return mem;
}
#endif

INCLUDE_ASM("bx/dlmall", dlcfree__14cDynamicMemManPv);
#ifdef SKIP_ASM
void cDynamicMemMan::dlcfree(void* mem)
{
    dlfree(mem);
}
#endif

INCLUDE_ASM("bx/dlmall", dlindependent_calloc__14cDynamicMemManUiUiPPv);
#ifdef SKIP_ASM
void** cDynamicMemMan::dlindependent_calloc(unsigned int n, unsigned int elemSize, void** chunks)
{
    unsigned int size = elemSize;
    return iCOMALLOc(n, &size, 3, chunks);
}
#endif

INCLUDE_ASM("bx/dlmall", dlindependent_comalloc__14cDynamicMemManUiPUiPPv);
#ifdef SKIP_ASM
void** cDynamicMemMan::dlindependent_comalloc(unsigned int n, unsigned int* sizes, void** chunks)
{
    return iCOMALLOc(n, sizes, 0, chunks);
}
#endif

INCLUDE_ASM("bx/dlmall", iCOMALLOc__14cDynamicMemManUiPUiiPPv);
#ifdef SKIP_ASM
// dlmalloc 2.7's independent_comalloc helper: carves one block into n chunks of the given sizes (all *sizes when bit 0
// of opts is set; bit 1 clears them). Returns the pointers in chunks, or in an array placed after the block.
void** cDynamicMemMan::iCOMALLOc(unsigned int n, unsigned int* sizes, int opts, void** chunks)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    if (av->max_fast == 0) {
        malloc_consolidate(av);
    }

    void** marray;
    unsigned int array_size;
    if (chunks != 0) {
        if (n == 0) {
            return chunks;
        }
        marray = chunks;
        array_size = 0;
    } else {
        if (n == 0) {
            return static_cast<void**>(dlmalloc(0));
        }
        marray = 0;
        array_size = (n * sizeof(void*) + 4 + 15 < 16) ? 16 : (n * sizeof(void*) + 4 + 15) & ~15u;
    }

    unsigned int element_size;
    unsigned int contents_size;
    if (opts & 0x1) {
        element_size = (*sizes + 4 + 15 < 16) ? 16 : (*sizes + 4 + 15) & ~15u;
        contents_size = n * element_size;
    } else {
        element_size = 0;
        contents_size = 0;
        for (unsigned int i = 0; i != n; ++i) {
            contents_size += (sizes[i] + 4 + 15 < 16) ? 16 : (sizes[i] + 4 + 15) & ~15u;
        }
    }

    unsigned int size = contents_size + array_size - 15;
    int mmx = av->n_mmaps_max;
    av->n_mmaps_max = 0; // keep the block out of mmap
    char* mem = static_cast<char*>(dlmalloc(size));
    av->n_mmaps_max = mmx;
    if (mem == 0) {
        return 0;
    }

    malloc_chunk* p = reinterpret_cast<malloc_chunk*>(mem - 8);
    unsigned int remainder_size = p->size & ~SIZE_BITS;
    if (opts & 0x2) {
        MEM_fill(mem, 0, remainder_size - 4 - array_size);
    }

    if (marray == 0) {
        malloc_chunk* array_chunk = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + contents_size);
        marray = reinterpret_cast<void**>(reinterpret_cast<char*>(array_chunk) + 8);
        array_chunk->size = (remainder_size - contents_size) | PREV_INUSE;
        remainder_size = contents_size;
    }

    for (unsigned int i = 0;; ++i) {
        marray[i] = reinterpret_cast<char*>(p) + 8;
        if (i != n - 1) {
            if (element_size != 0) {
                size = element_size;
            } else {
                size = (sizes[i] + 4 + 15 < 16) ? 16 : (sizes[i] + 4 + 15) & ~15u;
            }
            remainder_size -= size;
            p->size = size | PREV_INUSE;
            p = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + size);
        } else {
            p->size = remainder_size | PREV_INUSE;
            break;
        }
    }
    return marray;
}
#endif

INCLUDE_ASM("bx/dlmall", dlvalloc__14cDynamicMemManUi);
#ifdef SKIP_ASM
void* cDynamicMemMan::dlvalloc(unsigned int bytes)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    if (av->max_fast == 0) {
        malloc_consolidate(av);
    }
    return dlmemalign(av->pagesize, bytes);
}
#endif

INCLUDE_ASM("bx/dlmall", dlpvalloc__14cDynamicMemManUi);
#ifdef SKIP_ASM
void* cDynamicMemMan::dlpvalloc(unsigned int bytes)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    if (av->max_fast == 0) {
        malloc_consolidate(av);
    }
    unsigned int pagesz = av->pagesize;
    return dlmemalign(pagesz, (bytes + pagesz - 1) & ~(pagesz - 1));
}
#endif

INCLUDE_ASM("bx/dlmall", dlmalloc_trim__14cDynamicMemManUi);
#ifdef SKIP_ASM
int cDynamicMemMan::dlmalloc_trim(unsigned int pad)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    malloc_consolidate(av);
    return sYSTRIm(pad, av);
}
#endif

INCLUDE_ASM("bx/dlmall", dlmalloc_usable_size__14cDynamicMemManPv);
#ifdef SKIP_ASM
unsigned int cDynamicMemMan::dlmalloc_usable_size(void* ptr)
{
    if (ptr != 0) {
        unsigned int size = static_cast<unsigned int*>(ptr)[-1]; // the chunk header is just before the memory
        char* chunk = static_cast<char*>(ptr) - 2 * sizeof(unsigned int); // prev_size and size
        if (size & IS_MMAPPED) {
            return (size & ~(PREV_INUSE | IS_MMAPPED)) - 8;
        }
        if (reinterpret_cast<malloc_chunk*>(chunk + (size & ~PREV_INUSE))->size & PREV_INUSE) {
            return (size & ~(PREV_INUSE | IS_MMAPPED)) - 4;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/dlmall", dlmallinfo__14cDynamicMemMan);
#ifdef SKIP_ASM
// dlmalloc 2.7's mALLINFo.
struct mallinfo cDynamicMemMan::dlmallinfo()
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    struct mallinfo mi;
    int i;
    malloc_chunk* b;
    malloc_chunk* p;
    unsigned int avail;
    unsigned int fastavail;
    int nblocks;
    int nfastblocks;

    if (av->top == 0) {
        malloc_consolidate(av);
    }

    // The top chunk always exists.
    avail = av->top->size & ~SIZE_BITS;
    nblocks = 1;

    nfastblocks = 0;
    fastavail = 0;
    for (i = 0; i < 11u; ++i) {
        for (p = av->fastbins[i]; p != 0; p = p->fd) {
            ++nfastblocks;
            fastavail += p->size & ~SIZE_BITS;
        }
    }
    avail += fastavail;

    for (i = 1; i < 96; ++i) {
        b = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(&av->bins[i << 1]) - 8);
        for (p = b->bk; p != b; p = p->bk) {
            ++nblocks;
            avail += p->size & ~SIZE_BITS;
            if (p == p->bk->bk) {
                break;
            }
            if (p == p->bk && p != b) {
                break;
            }
        }
    }

    mi.smblks = nfastblocks;
    mi.ordblks = nblocks;
    mi.fordblks = avail;
    mi.uordblks = av->sbrked_mem - avail;
    mi.arena = av->sbrked_mem;
    mi.hblks = av->n_mmaps;
    mi.hblkhd = av->mmapped_mem;
    mi.fsmblks = fastavail;
    mi.keepcost = av->top->size & ~SIZE_BITS;
    mi.usmblks = av->max_total_mem;
    return mi;
}
#endif

INCLUDE_ASM("bx/dlmall", func_0031FE28__Fv);
#ifdef SKIP_ASM
void func_0031FE28() {}
#endif

INCLUDE_ASM("bx/dlmall", dlmallopt__14cDynamicMemManii);
#ifdef SKIP_ASM
// dlmalloc 2.7's mallopt. Memory mapping is not supported, so M_MMAP_MAX only accepts 0.
int cDynamicMemMan::dlmallopt(int param, int value)
{
    malloc_state* av = static_cast<malloc_state*>(MallocState);
    malloc_consolidate(av);
    switch (param) {
    case 1: // M_MXFAST
        if (static_cast<unsigned int>(value) <= 80) {
            // set_max_fast(av, value): request2size, keeping the fast-chunk flag bits.
            av->max_fast = (value == 0 ? 8
                                       : (static_cast<unsigned int>(value + 4 + 15) < 16
                                              ? 16
                                              : static_cast<unsigned int>(value + 4 + 15) & ~15u)) |
                           (av->max_fast & (FASTCHUNKS_BIT | 1));
            return 1;
        }
        return 0;
    case -1: // M_TRIM_THRESHOLD
        av->trim_threshold = value;
        return 1;
    case -2: // M_TOP_PAD
        av->top_pad = value;
        return 1;
    case -3: // M_MMAP_THRESHOLD
        av->mmap_threshold = value;
        return 1;
    case -4: // M_MMAP_MAX
        if (value != 0) {
            return 0;
        }
        av->n_mmaps_max = value;
        return 1;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("bx/dlmall", __14cDynamicMemMan);
#ifdef SKIP_ASM
// The order of the stores is what matches.
cDynamicMemMan::cDynamicMemMan()
{
    Heap = 0;
    CoreTop = 0;
    HeapSize = 0;
    MallocState = 0;
}
#endif

INCLUDE_ASM("bx/dlmall", _$_14cDynamicMemMan);
#ifdef SKIP_ASM
cDynamicMemMan::~cDynamicMemMan()
{
}
#endif

INCLUDE_ASM("bx/dlmall", init__14cDynamicMemManPvUi);
#ifdef SKIP_ASM
// Puts the allocator state at the start of the (16-byte aligned) heap, in 0x380 bytes, and the heap after it.
void cDynamicMemMan::init(void* heap, unsigned int size)
{
    Heap = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(heap) + 15) & ~15);
    HeapSize = (size - (Heap - static_cast<char*>(heap))) & ~15;
    MallocState = Heap;
    MEM_fill(Heap, 0, 0x378); // the size of malloc_state
    Heap += 0x380;
    HeapSize -= 0x380;
    CoreTop = Heap;
}
#endif

INCLUDE_ASM("bx/dlmall", dlmorecore__14cDynamicMemManl);
#ifdef SKIP_ASM
// Growing returns the old top, or -1 if the heap is full; shrinking returns the new top.
void* cDynamicMemMan::dlmorecore(long increment)
{
    if (increment >= 0) {
        char* oldTop = CoreTop;
        char* newTop = oldTop + increment;
        if (newTop <= Heap + HeapSize) {
            CoreTop = newTop;
            return oldTop;
        }
    } else {
        return CoreTop += increment;
    }
    return reinterpret_cast<void*>(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("bx/dlmall", alloc__14cDynamicMemManUi);
#ifdef SKIP_ASM
void* cDynamicMemMan::alloc(unsigned int size)
{
    return dlmalloc(size);
}
#endif

INCLUDE_ASM("bx/dlmall", allocAlign__14cDynamicMemManUiUi);
#ifdef SKIP_ASM
void* cDynamicMemMan::allocAlign(unsigned int alignment, unsigned int size)
{
    return dlmemalign(alignment, size);
}
#endif

INCLUDE_ASM("bx/dlmall", allocAlignHdr__14cDynamicMemManUiUiUi);
#ifdef SKIP_ASM
void* cDynamicMemMan::allocAlignHdr(unsigned int alignment, unsigned int size, unsigned int headerSize)
{
    return dlmemalignhdr(alignment, size, headerSize);
}
#endif

INCLUDE_ASM("bx/dlmall", isBlock__14cDynamicMemManPv);
#ifdef SKIP_ASM
bool cDynamicMemMan::isBlock(void* ptr)
{
    char* end = Heap + HeapSize;
    return ptr > Heap && ptr < end;
}
#endif

INCLUDE_ASM("bx/dlmall", free__14cDynamicMemManPv);
#ifdef SKIP_ASM
void cDynamicMemMan::free(void* ptr)
{
    dlfree(ptr);
}
#endif

