#include "common.h"

INCLUDE_ASM("realcore/std/cmn/locale", compare);
#ifdef SKIP_ASM
// The 16-bit value at value minus the little-endian one at bytes.
int compare(const unsigned short* value, const unsigned char* bytes)
{
    return *value - ((bytes[1] << 8) | bytes[0]);
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", getstringidbyindex);
#ifdef SKIP_ASM
// A C library function between atoi and _mbtowc_r (bsearch, see _Unknown/GameLinkSetFuncs).
unsigned char* func_004187E8(const void* key, const void* base, unsigned int count, unsigned int size,
                             int (*compare)(const void*, const void*));
int compare(const unsigned short* value, const unsigned char* bytes);

// Looks a string id up in a locale file's index (devvy: getstringidbyindex): a binary search over the 4-byte entries
// from +0x10 (count, little-endian, at +0x8) with the comparator compare. Returns the entry's second halfword
// (the string number), or -1 when the id isn't there.
int getstringidbyindex(short key, unsigned char* index)
{
    short k = key;
    unsigned char* count = index + 8;
    unsigned char* found = func_004187E8(&k, index + 0x10, (count[3] << 24) | (count[2] << 16) | (count[1] << 8) | count[0],
                                         4, (int (*)(const void*, const void*))compare);
    if (found == 0) {
        return -1;
    }
    found += 2;
    return (found[1] << 8) | found[0];
}
#endif
