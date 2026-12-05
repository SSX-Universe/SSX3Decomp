#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DACE8", func_003DACE8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* What func_003DB838 reports for one slot row. */
typedef struct {
    int length;              /* 0x0 */
    int start;               /* 0x4 */
    int n;                   /* 0x8 */
    unsigned char ids[4];    /* 0xC */
} UnkSpan;
typedef struct {
    char pad0[4];
    unsigned char b4;     /* 0x4: >> 2 = header byte count */
    char pad5[3];
    unsigned char hdr[4]; /* 0x8: word offsets of the patterns */
} UnkRecord;

typedef struct {
    char pad0[4];
    signed char count;    /* 0x4 */
    char pad5[3];
    unsigned char ids[8]; /* 0x8 */
    unsigned char idx[8]; /* 0x10 */
} UnkPattern;

typedef struct {
    struct {
        short id;           /* 0x0 */
        char pad2[4];
        unsigned char sel;  /* 0x6 */
        unsigned char flag; /* 0x7 */
    } entries[12];          /* 0x00 */
    unsigned char b60;      /* 0x60 */
    unsigned char used;     /* 0x61 */
    unsigned char buf[200]; /* 0x62 */
} UnkQueue;

int func_003D83B8(UnkKey* key, void** out);
int func_003DB838(UnkSlot_004A4824* s, int index, UnkSpan* out);

void func_003DACE8(UnkKey* key, UnkQueue* q, UnkRecord* r) {
    UnkSpan span;
    unsigned char* map;
    int n;
    int i;

    if (func_003D83B8(key, (void**)&map)) {
        n = r->b4 >> 2;
        for (i = 0; i < n; i++) {
            UnkPattern* pat = (UnkPattern*)((unsigned char*)r + r->hdr[i] * 4);
            int j;
            for (j = 0; j < pat->count; j++) {
                if (pat->ids[j] == 0xFE && !(pat->idx[j] & 0x80)) {
                    if (func_003DB838(D_004A4824[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                        map[pat->idx[j]] = span.ids[j];
                    }
                }
            }
        }
    }
}
#endif
