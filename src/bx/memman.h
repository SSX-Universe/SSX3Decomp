#ifndef BX_MEMMAN_H
#define BX_MEMMAN_H

#include "mutex.h"
#include "bx/memblockman.h"

// The game's memory manager. Only the members used by decompiled code are declared.
class cMemMan {
public:
    static void initialize(void* heap, unsigned int size);
    static void internalFree(void* ptr);
    static void* internalAlloc(unsigned int size, unsigned int align, unsigned int flags, unsigned int headerSize);
    static unsigned int internalBlockSize(const void* ptr);
    static void validate();
    static unsigned int totalUnused(); // PSP name: the heap size minus the bytes in use

    // internalBlockSize and internalFree with the mutex held (PSP names).
    static unsigned int blockSize(const void* ptr)
    {
        MUTEX_lock(&m_mutex);
        unsigned int size = internalBlockSize(ptr);
        MUTEX_unlock(&m_mutex);
        return size;
    }
    static void free(void* ptr)
    {
        MUTEX_lock(&m_mutex);
        internalFree(ptr);
        MUTEX_unlock(&m_mutex);
    }

    static MUTEX m_mutex;
    // Small data. Set by initialize.
    static int m_initialized;
    static void* m_heap;
    static unsigned int m_heapSize;
};

// Moves a block to a new one of size bytes (0x00319BD8; no known name).
void* resizeBlock(void* ptr, unsigned int size); // PSP name (the PSP DWARF declares it; inlined there)

// new with a debug name for the memory tracker (cMemMan). flags and align as for the array form below.
void* operator new(unsigned int size, const char* name, int flags, int align);

// Array new with a debug name for the memory tracker. The game passes 0 or 0x100 as flags and 0 as align.
void* operator new[](unsigned int size, const char* name, int flags, int align);

// The debug name ("defa") and flags the plain operator new[] passes (0x004A3E88, 0x004A3E84).
extern const char D_004A3E88[];
// The flags the plain operator new passes (0x004A3E84, small data; 0 in the image).
extern int newmbdefault;

#endif /* BX_MEMMAN_H */
