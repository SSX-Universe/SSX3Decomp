#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D93C0", func_003D93C0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short id;            /* 0x0 */
    char pad2[2];
    unsigned char start; /* 0x4 */
    unsigned char count; /* 0x5 */
    unsigned char sel;   /* 0x6: index into buf, runs from start to start + count - 1 */
    unsigned char flag;  /* 0x7 */
} UnkQueueEntry;

typedef struct {
    UnkQueueEntry entries[12]; /* 0x00 */
    unsigned char b60;       /* 0x60 */
    unsigned char used;      /* 0x61 */
    unsigned char buf[200];  /* 0x62 */
} UnkQueue;

int func_003DB838(UnkSlot_004A4824* s, int value, int* out);
int func_003D8E58(UnkQueue* q, UnkRecord* r);

/* func_003DA910, inlined. */
static __inline__ int UnkQueue_percent(UnkRecord* r, UnkQueue* q) {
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

int func_003D93C0(UnkRecord* r, UnkQueue* q, int limit) {
    int done = 0;
    int ok;
    int i;
    int n = r->b4 >> 2;

    for (i = 0; i < n; i++) {
        q->entries[i].sel = q->entries[i].start;
    }
    do {
        ok = 1;
        if (limit != 0 && limit < UnkQueue_percent(r, q)) {
            ok = 0;
        }
        if (ok && r->count != 0 && !func_003D8E58(q, r)) {
            ok = 0;
        }
        if (!ok) {
            int k = (r->b4 >> 2) - 1;
            int wrapped = 0;
            int stop = 0;
            UnkQueueEntry* e = &q->entries[k];
            int end = e->start + e->count;
            do {
                if (++e->sel < end) {
                    stop = 1;
                } else {
                    e->sel = e->start;
                    if (--k < 0) {
                        stop = 1;
                        wrapped = 1;
                    }
                    e = &q->entries[k];
                    end = e->start + e->count;
                }
            } while (!stop);
            done = wrapped;
        }
    } while (!done && !ok);
    return ok;
}
#endif
