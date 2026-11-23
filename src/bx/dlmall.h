#ifndef BX_DLMALL_H
#define BX_DLMALL_H

#include "common.h"

// The game's Doug Lea malloc wrapper (names from the PSP debug info). Only the members decompiled so far are
// declared.
class cDynamicMemMan {
public:
    void free(void* ptr);
    void dlfree(void* ptr);
};

#endif /* BX_DLMALL_H */
