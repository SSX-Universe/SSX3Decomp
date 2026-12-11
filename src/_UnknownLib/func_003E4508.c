#include "common.h"
#include "ctype.h"
#include "stdlib.h"

INCLUDE_ASM("_UnknownLib/func_003E4508", CDVD_findfile);
#ifdef SKIP_ASM
extern int gDiscState[]; // the CD file system state: +0x4 entry count, +0x18 hash seed, +0x38 the file table
extern int cdoptions[]; // the CD settings: +0x4 path length stored with each entry
int CDVD_hashname(char* path, int seed);          // the path hash
int fi_cmp(const void* a, const void* b);  // compares two entries by hash

// Looks a path up in the disc's hashed file table and gives its 1-based entry number (CDVD_findFileNumber in
// DevvyDont's decomp; name kept func_). Builds an upper-cased copy of the path with a backslash turned into '/' and exactly
// one leading '/', hashes it and binary-searches the table. Returns 1 and the number in *out when found, 0 otherwise.
int CDVD_findfile(char* path, int unused, int* out)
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
    key = CDVD_hashname(buffer, gDiscState[6]);
    found = (char*)bsearch(&key, (void*)gDiscState[14], gDiscState[1], cdoptions[1] + 0xC, fi_cmp);
    if (found == 0) {
        *out = 0;
        return 0;
    }
    *out = (unsigned int)(found - gDiscState[14]) / (unsigned int)(cdoptions[1] + 0xC) + 1;
    return 1;
}
#endif
