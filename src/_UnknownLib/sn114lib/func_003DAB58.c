#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAB58", func_003DAB58);
#ifdef SKIP_ASM
typedef struct {
    char pad0[4];
    unsigned char b4; /* 0x4: >> 2 = entry count */
} UnkRecord;

typedef struct {
    struct {
        short id;            /* 0x0 */
        char pad2[2];
        unsigned char start; /* 0x4: first byte in buf */
        unsigned char count; /* 0x5 */
        unsigned char sel;   /* 0x6 */
        unsigned char flag;  /* 0x7 */
    } entries[12];           /* 0x00 */
    unsigned char b60;       /* 0x60 */
    unsigned char used;      /* 0x61 */
    unsigned char buf[200];  /* 0x62 */
} UnkQueue;

int func_003DB5C0(int a, int b);

void func_003DAB58(UnkRecord* r, UnkQueue* q) {
    int n = r->b4 >> 2;
    int i;

    for (i = 0; i < n; i++) {
        int k = q->entries[i].count;
        unsigned char* base = &q->buf[q->entries[i].start];
        for (; k >= 2; k--) {
            int j = func_003DB5C0(k, -1);
            unsigned char t = base[k - 1];
            base[k - 1] = base[j];
            base[j] = t;
        }
    }
}
#endif
