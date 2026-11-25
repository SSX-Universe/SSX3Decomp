#include "common.h"
#include "bx/hashname.h"
#include "md5.h"
#include <string.h>

//100%
//https://decomp.me/scratch/YWMcE
INCLUDE_ASM("bx/hashname", getHashValue__11tHashName32PCc);
#ifdef SKIP_ASM
unsigned int tHashName32::getHashValue(const char* name)
{
    unsigned int hash = 0;
    unsigned int top;

    while (*name) {
        hash = (hash << 4) + *name++;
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
unsigned int GetHashValue32(const char* name)
{
    tHashName32 hash;
    return hash.getHashValue(name);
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
unsigned long GetHashValue64(const char* name)
{
    tHashName64 hash;
    return hash.getHashValue(name);
}
#endif

INCLUDE_ASM("bx/hashname", func_00317710);

INCLUDE_ASM("bx/hashname", func_00317798);
