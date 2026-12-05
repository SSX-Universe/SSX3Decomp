#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAAB0", func_003DAAB0);
#ifdef SKIP_ASM
/* A record: an 8-byte head, a header of (b4 >> 2) entry bytes at 0x8 rounded to words, b6 words, then count words. */
typedef struct {
    char pad0[4];
    unsigned char b4;     /* 0x4: >> 2 = header byte count */
    unsigned char count;  /* 0x5 */
    unsigned char b6;     /* 0x6 */
    char pad7;
    unsigned char hdr[4]; /* 0x8 */
} UnkRecord;
typedef struct {
    char pad0[4];
    signed char count;    /* 0x4 */
    char pad5[3];
    unsigned char ids[8]; /* 0x8 */
    unsigned char idx[4]; /* 0x10: 0x80 = index into the record's words */
    unsigned int mask[4]; /* 0x14 */
} UnkPattern;

int func_003DAAB0(UnkRecord* r, UnkPattern* pat) {
    int i = 0;
    int result = 1;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFF) {
            unsigned int c = pat->idx[i];
            if (c != 0xFF && (c & 0x80)) {
                unsigned int* words = (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) +
                                                      ((r->b6 * 4 + 3) & 0xFFFFFFFC));
                c &= 0x7F;
                if (words != 0 && words[c] == 0) {
                    result = 0;
                    break;
                }
            }
        }
    }
    return result;
}
#endif
