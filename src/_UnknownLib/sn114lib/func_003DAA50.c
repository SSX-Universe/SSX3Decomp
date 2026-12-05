#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAA50", func_003DAA50);
#ifdef SKIP_ASM
/* A record: a header of (b4 >> 2) bytes rounded up to words, b6 words, then b5 words. */
typedef struct {
    char pad0[4];
    unsigned char b4;    /* 0x4: >> 2 = header byte count */
    unsigned char count; /* 0x5 */
    unsigned char b6;    /* 0x6 */
} UnkRecord;

#define RECORD_WORDS(r) ((unsigned int*)((unsigned char*)(r) + (((((r)->b4 >> 2) + 3) & ~3) + 8) + (r)->b6 * 4))

void func_003DAA50(UnkRecord* r) {
    int i = 0;
    unsigned int* words = RECORD_WORDS(r);

    for (; i < r->count; i++) {
        words[i] = 0;
    }
}
#endif
