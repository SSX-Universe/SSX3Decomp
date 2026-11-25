#ifndef BX_MEMMAN_H
#define BX_MEMMAN_H

#include "mutex.h"

// Small-block allocator that sits underneath cMemMan.
class cMemBlockMan {
public:
    static bool isMemBlock(const void* ptr);
    static void free(void* ptr);
    static void validate();
};

// The game's memory manager. Only the members used by decompiled code are declared.
class cMemMan {
public:
    static void internalFree(void* ptr);
    static void validate();

    static MUTEX m_mutex;
};

// new with a debug name for the memory tracker (cMemMan). flags and align as for the array form below.
void* operator new(unsigned int size, const char* name, int flags, int align);

// Array new with a debug name for the memory tracker. The game passes 0 or 0x100 as flags and 0 as align.
void* operator new[](unsigned int size, const char* name, int flags, int align);

#endif /* BX_MEMMAN_H */
