#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8E58", func_003D8E58);

#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short id;            /* 0x0 */
    char pad2[2];
    unsigned char start; /* 0x4 */
    unsigned char count; /* 0x5 */
    unsigned char sel;   /* 0x6: index into buf */
    unsigned char flag;  /* 0x7 */
} UnkQueueEntry;

typedef struct {
    UnkQueueEntry entries[12]; /* 0x00 */
    unsigned char b60;         /* 0x60 */
    unsigned char used;        /* 0x61 */
    unsigned char buf[200];    /* 0x62 */
} UnkQueue;

/* What func_003DB838 reports for one slot row (as in func_003DB838.c). */
typedef struct {
    int length;           /* 0x0 */
    int start;            /* 0x4 */
    int n;                /* 0x8 */
    unsigned char ids[4]; /* 0xC */
} UnkSpan;

int func_003DB838(UnkSlot_004A4824* s, int index, UnkSpan* out);

int func_003D8E58(UnkQueue* q, UnkRecord* r) {
    int ok = 1;
    unsigned int* words = RECORD_WORDS(r);
    int i;
    int n;
    int again;

    {
        int j;
        for (j = 0; j < r->count; j++) {
            words[j] = 0;
        }
    }
    for (i = 11; i >= 0; i--) {
        q->entries[i].flag = 0;
    }
    n = r->b4 >> 2;
    again = 1;
    do {
        again = 1;
        for (i = 0; i < n; i++) {
            UnkPattern* p;
            UnkSpan span;
            int cnt;
            int j;

            if (q->entries[i].flag != 0) {
                continue;
            }
            q->entries[i].flag = 1;
            p = (UnkPattern*)((unsigned char*)r + r->hdr[i] * 4);
            cnt = p->count;
            if (!func_003DB838(D_004A4824[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                ok = 0;
                goto end;
            }
            for (j = 0; j < cnt; j++) {
                int c = p->idx[j];
                if (c == 0xFF || !(c & 0x80)) {
                    continue;
                }
                c &= 0x7F;
                if (p->ids[j] == 0xFF) {
                    int m = words[c];
                    if (m == 0) {
                        q->entries[i].flag = 0;
                        again = 0;
                    } else if (!((m >> span.ids[j]) & 1)) {
                        ok = 0;
                        goto end;
                    }
                } else if (p->ids[j] == 0xFE) {
                    words[c] = 1 << span.ids[j];
                }
            }
        }
    } while (!again);
end:
    return ok;
}
#endif
