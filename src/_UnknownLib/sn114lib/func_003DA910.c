#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA910", func_003DA910);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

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
    struct {
        short id;           /* 0x0 */
        char pad2[4];
        unsigned char sel;  /* 0x6: index into buf */
        unsigned char flag; /* 0x7 */
    } entries[12];          /* 0x00 */
    unsigned char b60;      /* 0x60 */
    unsigned char count;    /* 0x61 */
    unsigned char buf[200]; /* 0x62 */
} UnkQueue;

int func_003DB838(UnkSlot_004A4824* s, int value, int* out);

int func_003DA910(UnkRecord* r, UnkQueue* q) {
    int n = r->b4 >> 2;
    int total = 0;
    int i;
    int result;

    for (i = 0; i < n; i++) {
        int v;
        if (func_003DB838(D_004A4824[q->entries[i].id], q->buf[q->entries[i].sel], &v)) {
            total += v;
        }
    }
    result = 0;
    if (D_004A4838 != 0) {
        result = total * 100 / D_004A4838;
    }
    return result;
}
#endif
