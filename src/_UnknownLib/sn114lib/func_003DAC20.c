#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAC20", func_003DAC20);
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
    unsigned char base;  /* 0x4 */
    unsigned char range; /* 0x5 */
    unsigned char cur;   /* 0x6 */
    char pad7;
} UnkCounter;

int func_003DAC20(UnkRecord* r, UnkCounter* c) {
    int overflow = 0;
    int done = 0;
    int i = (r->b4 >> 2) - 1;
    UnkCounter* p;
    int limit;

    c += i;
    p = c;
    limit = c->range + c->base;
    while (!done) {
        c->cur++;
        if (c->cur < limit) {
            done = 1;
        } else {
            c->cur = c->base;
            p--;
            i--;
            if (i < 0) {
                done = 1;
                overflow = 1;
            }
            limit = p->range + p->base;
            c = p;
        }
    }
    return overflow;
}
#endif
