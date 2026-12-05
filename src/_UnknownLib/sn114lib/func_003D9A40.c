#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D9A40", func_003D9A40);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* The state block at D_00450700, as func_003D9A40 resets it. */
typedef struct {
    short a;    /* 0x0 */
    short b;    /* 0x2 */
    short c;    /* 0x4 */
    short d;    /* 0x6 */
} UnkStateEntry;

typedef struct {
    int w0;          /* 0x00 */
    int w4;          /* 0x04 */
    char b8;         /* 0x08 */
    char b9;         /* 0x09 */
    char padA;
    char bB;         /* 0x0B */
    char padC[0x50];
} UnkStateRecord;

typedef struct {
    int key;                  /* 0x000 */
    int value;                /* 0x004 */
    int w8;                   /* 0x008 */
    UnkStateEntry entries[48]; /* 0x00C */
    UnkStateRecord records[8]; /* 0x18C */
} UnkState;

#define STATE (*(UnkState*)D_00450700)

void func_003D9A40(void) {
    int i;

    STATE.key = -1;
    STATE.value = 0;
    STATE.w8 = 0;
    for (i = 0; i < 8; i++) {
        STATE.records[i].w0 = 0;
        STATE.records[i].w4 = 0;
        STATE.records[i].b8 = 0;
        STATE.records[i].b9 = 0;
        STATE.records[i].bB = 0;
    }
    for (i = 0; i < 48; i++) {
        STATE.entries[i].a = -1;
        STATE.entries[i].b = -1;
        STATE.entries[i].c = 0;
        STATE.entries[i].d = 0;
    }
}
#endif
