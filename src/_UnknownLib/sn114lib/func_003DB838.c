#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB838", func_003DB838);
#ifdef SKIP_ASM
/* What func_003DB838 reports for one slot row. */
typedef struct {
    int length;              /* 0x0 */
    int start;               /* 0x4 */
    int n;                   /* 0x8 */
    unsigned char ids[4];    /* 0xC */
} UnkSpan;

/* The slot header as func_003DB838 reads it: UnkSlot_004A4824 plus the scale byte at 7 and the end at 8. */
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    unsigned char flags;  /* 0x4: low nibble = ids per row */
    unsigned char width;  /* 0x5: row count */
    unsigned char count;  /* 0x6 */
    unsigned char scale;  /* 0x7 */
    unsigned short end;   /* 0x8 */
    unsigned short limit; /* 0xA */
    unsigned char rows[1]; /* 0xC: rows of (2 + ids) bytes */
} UnkSlotRows;

int func_003DB838(UnkSlotRows* s, int index, UnkSpan* out) {
    int result = 0;
    int done = 0;
    int end = 0;

    out->ids[3] = 0xFF;
    out->start = -1;
    out->length = 0;
    out->n = 0;
    out->ids[0] = 0xFF;
    out->ids[1] = 0xFF;
    out->ids[2] = 0xFF;
    if (index < s->width) {
        int n = s->flags & 0xF;
        int stride = n + 2;
        unsigned char* rec;
        unsigned char* base;
        unsigned char* p;
        int i;
        int scale;
        int start;

        out->n = n;
        rec = s->rows;
        base = rec;
        rec = rec + index * stride;
        for (i = 0; i < n; i++) {
            out->ids[i] = rec[2 + i];
        }
        if (rec[0] & 0x80) {
            index = rec[1];
            rec = base + index * stride;
        }
        p = rec + stride;
        scale = (s->scale + 1) << 8;
        index++;
        start = (rec[0] << 8) + rec[1];
        start *= scale;
        out->start = start;
        while (!done) {
            if (index >= s->width) {
                end = s->end * scale;
                done = 1;
            } else if (p[0] & 0x80) {
                p += stride;
                index++;
            } else {
                done = 1;
                end = (p[0] << 8) + p[1];
                end *= scale;
            }
        }
        out->length = end - start;
        result = 1;
    }
    return result;
}
#endif
