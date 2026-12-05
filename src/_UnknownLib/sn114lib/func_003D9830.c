#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D9830", func_003D9830);

#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* What func_003DB838 reports for one slot row (as in func_003DB838.c). */
typedef struct {
    int length;           /* 0x0 */
    int start;            /* 0x4 */
    int n;                /* 0x8 */
    unsigned char ids[4]; /* 0xC */
} UnkSpan;

/* The slot header with the fields func_003DB838 also reads (scale at 7, end at 8). */
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    unsigned char flags;  /* 0x4 */
    unsigned char width;  /* 0x5 */
    unsigned char count;  /* 0x6 */
    unsigned char scale;  /* 0x7 */
    unsigned short end;   /* 0x8 */
    unsigned short limit; /* 0xA */
} UnkSlotEnd;

/* What the D_0044FF90[0] callback gets. */
typedef struct {
    int id;      /* 0x00 */
    int pos;     /* 0x04 */
    int length;  /* 0x08 */
    UnkKey key;  /* 0x0C */
    int value;   /* 0x10: func_003D81F0's */
    int subId;   /* 0x14 */
    int keyVal;  /* 0x18: func_003D8330's */
} UnkPlayInfo;

extern int D_004A4830; /* gp+0x1740 */

int func_003D8330(UnkKey* key, int* out);
int func_003D81F0(UnkKey* key, int* value);
int func_003DB838(UnkSlotEnd* s, int index, UnkSpan* out);
void func_003D6EE8(UnkSlotEnd* slot, int value);

int func_003D9830(UnkRecord* r, UnkKey* key, int first) {
    int total = 0;
    int keyVal;
    int value = 0;
    int n;
    int i;

    if (D_0044FF90[0] == 0) {
        return 0;
    }
    func_003D8330(key, &keyVal);
    func_003D81F0(key, &value);
    n = r->b4 >> 2;
    for (i = 0; i < n; i++) {
        {
            UnkStateEntry* e = &STATE.entries[i + first];
            int id = e->a;
            UnkSlotEnd* slot = (UnkSlotEnd*)D_004A4824[id];
            int sub = (unsigned short)e->c;
            UnkSpan span;

            if ((slot->flags & 0x80) && D_004A4830 != 0) {
                int byte = sub / 8 + 1;
                SLOT_DATA(slot)[byte] &= ~(1 << (sub - (sub / 8) * 8));
            }
            if (func_003DB838(slot, sub, &span)) {
                UnkPlayInfo info;
                int pos = span.start;
                int t = slot->end * ((slot->scale + 1) << 8);
                if (e->b != -1) {
                    pos = e->b * t + pos;
                }
                info.pos = pos;
                info.id = id;
                total += span.length;
                info.length = span.length;
                info.key = *key;
                info.keyVal = keyVal;
                info.value = value;
                info.subId = slot->subId;
                ((void (*)(UnkPlayInfo*))D_0044FF90[0])(&info);
                func_003D6EE8(slot, sub);
            }
        }
    }
    {
        int result = 0;
        if (D_004A4838 != 0) {
            result = total * 100 / D_004A4838;
        }
        return result;
    }
}
#endif
