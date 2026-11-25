#ifndef BX_BX_H
#define BX_BX_H

#include "common.h"

// File information filled in by FILESYS_bypassqueuefileinfo. Only the size is known so far.
struct tFileInfo {
    /* 0x00 */ int Size;
};

// Returns 1 when the file was found. Real unmangled C library function.
extern "C" int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, tFileInfo* info);

// Size of a file in bytes, or 0 when it can't be found.
int BXFILE_sizez(const char* fileName);

#endif /* BX_BX_H */
