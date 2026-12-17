#ifndef BX_HASHNAME_H
#define BX_HASHNAME_H

#include "common.h"

// 32-bit string hash (PJW/ELF-style), used for script, process and resource names.
struct tHashName32 {
    unsigned int getHashValue(const char* pString);

    /* 0x0 */ unsigned int Value;
};

// 64-bit string hash: the first 8 bytes of the string's MD5 digest.
// (The PSP build returns this as a tHashValue64 struct holding an unsigned long long.)
struct tHashName64 {
    unsigned long getHashValue(const char* name);

    /* 0x0 */ unsigned long Value;
};

// A full 128-bit MD5 digest (PSP layout).
struct tHashValue128 {
    /* 0x0 */ unsigned long m_64Value_0;
    /* 0x8 */ unsigned long m_64Value_1;
};

// 128-bit string hash: the string's whole MD5 digest.
struct tHashName128 {
    tHashValue128 getHashValue(const char* name);

    /* 0x0 */ tHashValue128 Value;
};

unsigned int GetHashValue32(const char* pString);
unsigned long GetHashValue64(const char* pString);
tHashValue128 GetHashValue128(const char* name);

#endif /* BX_HASHNAME_H */
