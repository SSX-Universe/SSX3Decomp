#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D95B8", func_003D95B8);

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

int func_003D83B8(UnkKey* key, void** out);
int func_003D93C0(UnkRecord* r, UnkQueue* q, int limit);
int func_003DB838(UnkSlot_004A4824* s, int index, UnkSpan* out);

int func_003D95B8(UnkKey* key, UnkQueue* q, UnkRecord* r, int mode, int limit) {
    unsigned char* map;
    int result;

    if (mode == 1 || r->count != 0) {
        int n = r->b4 >> 2;
        int i;

        for (i = 0; i < n; i++) {
            unsigned char* b = &q->buf[q->entries[i].start];
            int k = q->entries[i].count;

            for (; k >= 2; k--) {
                int x = func_003DB5C0(k, -1);
                unsigned char t = b[k - 1];
                b[k - 1] = b[x];
                b[x] = t;
            }
        }
        result = func_003D93C0(r, q, mode != 2 ? limit : 0);
    } else {
        int n = r->b4 >> 2;
        int i;

        result = 1;
        for (i = 0; i < n; i++) {
            if (q->entries[i].count == 0) {
                result = 0;
                goto end;
            }
            q->entries[i].sel = q->entries[i].start + func_003DB5C0(q->entries[i].count, q->entries[i].id);
        }
    }
    if (func_003D83B8(key, (void**)&map)) {
        int n = r->b4 >> 2;
        int i;

        for (i = 0; i < n; i++) {
            UnkPattern* p = (UnkPattern*)((unsigned char*)r + r->hdr[i] * 4);
            int j;

            for (j = 0; j < p->count; j++) {
                UnkSpan span;

                if (p->ids[j] != 0xFE || (p->idx[j] & 0x80)) {
                    continue;
                }
                if (func_003DB838(D_004A4824[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                    map[p->idx[j]] = span.ids[j];
                }
            }
        }
    }
end:
    return result;
}
#endif
