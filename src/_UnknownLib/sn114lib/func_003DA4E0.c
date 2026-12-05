#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA4E0", func_003DA4E0);
#ifdef SKIP_ASM
/* A match pattern: up to 8 ids (0xFE = from the slot bitmap, 0 and 0xFF = any), indices into words[]. */
typedef struct {
    char pad0[4];
    signed char count;    /* 0x4 */
    char pad5[3];
    unsigned char ids[8]; /* 0x8 */
    unsigned char idx[4]; /* 0x10: 0x80 = index into the record's words */
    unsigned int mask[4]; /* 0x14 */
} UnkPattern;
/* A record: a header of (b4 >> 2) bytes rounded up to words, b6 words, then b5 words. */
typedef struct {
    char pad0[4];
    unsigned char b4;    /* 0x4: >> 2 = header byte count */
    unsigned char count; /* 0x5 */
    unsigned char b6;    /* 0x6 */
} UnkRecord;

#define RECORD_WORDS(r) ((unsigned int*)((unsigned char*)(r) + (((((r)->b4 >> 2) + 3) & ~3) + 8) + (r)->b6 * 4))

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
