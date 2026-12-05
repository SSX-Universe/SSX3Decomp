#include "common.h"
#include "realmem.h"

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_fill);
#ifdef SKIP_ASM
// Fills count bytes at dest with val: single bytes, halfwords and words until dest is aligned, then 64-byte blocks
// of doublewords, 16-byte blocks of words, words, and a halfword and a byte at the end. The caller passes val
// already repeated across its bytes.
void MEM_fill(void* dest, unsigned int val, int count)
{
    char* p = (char*)dest;
    unsigned int w[2]; // val twice, read back as one doubleword
    unsigned long d;
    if (count > 0 && ((int)p & 1)) {
        *p = val;
        count--;
        p++;
    }
    if (count >= 2 && ((int)p & 2)) {
        *(unsigned short*)p = val;
        count -= 2;
        p += 2;
    }
    if (count >= 4 && ((int)p & 4)) {
        *(unsigned int*)p = val;
        count -= 4;
        p += 4;
    }
    if (count >= 64) {
        w[1] = val;
        w[0] = val;
        d = *(unsigned long*)w;
        do {
            ((unsigned long*)p)[0] = d;
            ((unsigned long*)p)[1] = d;
            ((unsigned long*)p)[2] = d;
            ((unsigned long*)p)[3] = d;
            ((unsigned long*)p)[4] = d;
            ((unsigned long*)p)[5] = d;
            ((unsigned long*)p)[6] = d;
            ((unsigned long*)p)[7] = d;
            p += 64;
            count -= 64;
        } while (count >= 64);
    }
    while (count >= 16) {
        ((unsigned int*)p)[0] = val;
        ((unsigned int*)p)[1] = val;
        ((unsigned int*)p)[2] = val;
        ((unsigned int*)p)[3] = val;
        p += 16;
        count -= 16;
    }
    while (count >= 4) {
        *(unsigned int*)p = val;
        p += 4;
        count -= 4;
    }
    if (count >= 2) {
        *(unsigned short*)p = val;
        p += 2;
        count -= 2;
    }
    if (count > 0) {
        *p = val;
    }
}
#endif
