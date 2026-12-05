#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D9AC8", func_003D9AC8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* The state block at D_00450700 (see func_003D9A40). */
typedef struct {
    short a;    /* 0x0 */
    short b;    /* 0x2 */
    short c;    /* 0x4 */
    short d;    /* 0x6 */
} UnkStateEntry;

typedef struct {
    int w0;          /* 0x00 */
    void* w4;        /* 0x04 */
    char b8;         /* 0x08 */
    char b9;         /* 0x09 */
    char padA;
    char bB;         /* 0x0B */
    int data[20];    /* 0x0C */
} UnkStateRecord;

typedef struct {
    int key;                  /* 0x000 */
    int value;                /* 0x004 */
    int w8;                   /* 0x008 */
    UnkStateEntry entries[48]; /* 0x00C */
    UnkStateRecord records[8]; /* 0x18C */
} UnkState;

#define STATE (*(UnkState*)D_00450700)

typedef struct {
    char pad0[4];
    unsigned char b4; /* 0x4: >> 2 = entry count */
} UnkRecord;

typedef struct {
    struct {
        unsigned short id;  /* 0x0 */
        unsigned short sub; /* 0x2 */
        char pad4[2];
        unsigned char sel;  /* 0x6 */
        unsigned char flag; /* 0x7 */
    } entries[12];          /* 0x00 */
    unsigned char b60;      /* 0x60 */
    unsigned char used;     /* 0x61 */
    unsigned char buf[200]; /* 0x62 */
} UnkQueue;

void func_003D9AC8(UnkQueue* q, int key, int w0, UnkRecord* rec, int b8, int* data) {
    int n;
    int i;
    int m;

    if (STATE.key < 0 || STATE.key == key) {
        n = STATE.value++;
        if (n < 8) {
            STATE.key = key;
            STATE.records[n].w0 = w0;
            STATE.records[n].w4 = rec;
            STATE.records[n].b8 = b8;
            for (i = 0; i < 20; i++) {
                STATE.records[n].data[i] = data[i];
            }
            STATE.records[n].b9 = 1;
            m = rec->b4 >> 2;
            if (m != 0) {
                UnkStateEntry* e = &STATE.entries[STATE.w8];
                for (i = 0; i < m; i++) {
                    e[i].a = q->entries[i].id;
                    e[i].b = q->entries[i].sub;
                    e[i].c = q->buf[q->entries[i].sel];
                }
            }
            STATE.w8 += m;
        }
    }
}
#endif
