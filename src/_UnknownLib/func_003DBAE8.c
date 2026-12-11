#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBAE8", func_003DBAE8);
#ifdef SKIP_ASM
// A C library function between atoi and _mbtowc_r (bsearch, see _Unknown/GameLinkSetFuncs).
unsigned char* func_004187E8(const void* key, const void* base, unsigned int count, unsigned int size,
                             int (*compare)(const void*, const void*));
int func_003DBAC8(const unsigned short* value, const unsigned char* bytes);

// Looks a string id up in a locale file's index (devvy: getstringidbyindex): a binary search over the 4-byte entries
// from +0x10 (count, little-endian, at +0x8) with the comparator func_003DBAC8. Returns the entry's second halfword
// (the string number), or -1 when the id isn't there.
int func_003DBAE8(short key, unsigned char* index)
{
    short k = key;
    unsigned char* count = index + 8;
    unsigned char* found = func_004187E8(&k, index + 0x10, (count[3] << 24) | (count[2] << 16) | (count[1] << 8) | count[0],
                                         4, (int (*)(const void*, const void*))func_003DBAC8);
    if (found == 0) {
        return -1;
    }
    found += 2;
    return (found[1] << 8) | found[0];
}
#endif
