#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA4E0", func_003DA4E0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003DA4E0(UnkRecord* r, UnkPattern* pat, unsigned char* bits) {
    int i = 0;
    unsigned int* words = RECORD_WORDS(r);
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            unsigned int c = pat->idx[i];
            if (c & 0x80) {
                words[c & 0x7F] |= 1 << bits[i];
            }
        }
    }
}
#endif
