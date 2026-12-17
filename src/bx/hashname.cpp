#include "common.h"
#include "bx/hashname.h"
#include "md5.h"
#include <string.h>

//100%
//https://decomp.me/scratch/YWMcE
INCLUDE_ASM("bx/hashname", getHashValue__11tHashName32PCc);
#ifdef SKIP_ASM
unsigned int tHashName32::getHashValue(const char* pString)
{
    unsigned int hash = 0;
    unsigned int top;

    while (*pString) {
        hash = (hash << 4) + *pString++;
        top = hash & 0xF0000000;
        if (top != 0) {
            hash = (hash ^ (top >> 23)) ^ top;
        }
    }

    Value = hash;
    return Value;
}
#endif

//100%
//https://decomp.me/scratch/VD967
INCLUDE_ASM("bx/hashname", GetHashValue32__FPCc);
#ifdef SKIP_ASM
unsigned int GetHashValue32(const char* pString)
{
    tHashName32 hash;
    return hash.getHashValue(pString);
}
#endif

INCLUDE_ASM("bx/hashname", getHashValue__11tHashName64PCc);
#ifdef SKIP_ASM
unsigned long tHashName64::getHashValue(const char* name)
{
    md5_state_t state;
    unsigned long digest[2];

    md5_init(&state);
    md5_append(&state, (const md5_byte_t*)name, strlen(name));
    md5_finish(&state, (md5_byte_t*)digest);

    Value = digest[0];
    return Value;
}
#endif

//100%
//https://decomp.me/scratch/I4NLb
INCLUDE_ASM("bx/hashname", GetHashValue64__FPCc);
#ifdef SKIP_ASM
unsigned long GetHashValue64(const char* pString)
{
    tHashName64 hash;
    return hash.getHashValue(pString);
}
#endif

INCLUDE_ASM("bx/hashname", getHashValue__12tHashName128PCc);
#ifdef SKIP_ASM
tHashValue128 tHashName128::getHashValue(const char* name)
{
    md5_state_t state;
    tHashValue128 digest;

    md5_init(&state);
    md5_append(&state, (const md5_byte_t*)name, strlen(name));
    md5_finish(&state, (md5_byte_t*)&digest);

    Value = digest;
    return Value;
}
#endif

INCLUDE_ASM("bx/hashname", GetHashValue128__FPCc);
#ifdef SKIP_ASM
tHashValue128 GetHashValue128(const char* name)
{
    tHashName128 hash;
    return hash.getHashValue(name);
}
#endif
