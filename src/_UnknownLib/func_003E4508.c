#include "common.h"
#include "ctype.h"
#include "stdlib.h"

INCLUDE_ASM("_UnknownLib/func_003E4508", func_003E4508);
#ifdef SKIP_ASM
extern int D_00519C40[]; // the CD file system state: +0x4 entry count, +0x18 hash seed, +0x38 the file table
extern int D_00450C58[]; // the CD settings: +0x4 path length stored with each entry
int func_003E36F8(char* path, int seed);          // the path hash
int func_003E3968(const void* a, const void* b);  // compares two entries by hash

// Looks a path up in the disc's hashed file table and gives its 1-based entry number (CDVD_findFileNumber in
// DevvyDont's decomp; name kept func_). Builds an upper-cased copy of the path with a backslash turned into '/' and exactly
// one leading '/', hashes it and binary-searches the table. Returns 1 and the number in *out when found, 0 otherwise.
int func_003E4508(char* path, int unused, int* out)
{
    char buffer[256];
    int key;
    char* bufferCursor;
    char* pathCursor;
    char* found;
    char current;

    pathCursor = path;
    if (*pathCursor++ != '/') {
        pathCursor = path;
    }
    buffer[0] = '/';
    bufferCursor = buffer + 1;
    while (*pathCursor != 0) {
        current = *pathCursor;
        if (current == 0x5C) {
            *bufferCursor = '/';
        } else {
            int c = current;
            int upper = c - 0x20;
            if (!islower(c)) {
                upper = c;
            }
            *bufferCursor = upper;
        }
        pathCursor++;
        bufferCursor++;
    }
    *bufferCursor = 0;
    key = func_003E36F8(buffer, D_00519C40[6]);
    found = (char*)bsearch(&key, (void*)D_00519C40[14], D_00519C40[1], D_00450C58[1] + 0xC, func_003E3968);
    if (found == 0) {
        *out = 0;
        return 0;
    }
    *out = (unsigned int)(found - D_00519C40[14]) / (unsigned int)(D_00450C58[1] + 0xC) + 1;
    return 1;
}
#endif
