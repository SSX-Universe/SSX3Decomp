#include "common.h"
#include "stdlib.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003E39A8", func_003E39A8);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int nameLength; // 0x04, the path length stored with each entry
    int Unknown08;
} tUnknownCdSettings;

extern tUnknownCdSettings D_00450C58;
extern int D_0051ED80[]; // set by the comparator when two hashes are equal
int func_003E36F8(char* path, int seed); // the path hash
int func_003E3968(const void* a, const void* b); // compares two entries by hash

// Builds the sorted CD file table from the raw directory list and returns the hash seed it settled on (devvy
// CDVD_buildFileTable; name kept func_). Each 0x108-byte source entry (path, sector at +0x100, size at +0x104) becomes
// {hash, sector, size, path} in entries of path length + 12 bytes; equal hashes make the seed seed * 101 + 7 and start over.
int func_003E39A8(char* source, char* dest, int count, int seed)
{
    int done = 0;
    char* destEntry;
    do {
        char* sourceEntry;
        destEntry = dest;
        sourceEntry = source;
        if (count > 0) {
            int i = count;
            do {
                int size;
                *(int*)destEntry = func_003E36F8(sourceEntry, seed);
                ((int*)destEntry)[1] = *(int*)(sourceEntry + 0x100);
                ((int*)destEntry)[2] = *(int*)(sourceEntry + 0x104);
                if (D_00450C58.nameLength > 0) {
                    strcpy(destEntry + 0xC, sourceEntry);
                }
                size = D_00450C58.nameLength;
                i--;
                sourceEntry += 0x108;
                destEntry += size + 0xC;
            } while (i != 0);
        }
        D_0051ED80[0] = 0;
        qsort(dest, count, D_00450C58.nameLength + 0xC, func_003E3968);
        if (D_0051ED80[0] != 0) {
            seed = seed * 101 + 7;
        } else {
            done = 1;
        }
    } while (!done);
    return seed;
}
#endif
