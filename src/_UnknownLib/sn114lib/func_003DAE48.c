#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAE48", func_003DAE48);

#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* What func_003DB838 reports for one slot row (as in func_003DB838.c). */
typedef struct {
    int length;           /* 0x0 */
    int start;            /* 0x4 */
    int n;                /* 0x8 */
    unsigned char ids[4]; /* 0xC */
} UnkSpan;

int func_003D8330(int a, int* out);
int func_003DB3E0(void* table, unsigned int index);
int func_003DB838(UnkSlot_004A4824* s, int index, UnkSpan* out);

void func_003DAE48(int a, void* table, UnkRecord* rec, int first) {
    int key;
    int n;
    int i;

    if (D_0044FF90[2] == 0) {
        return;
    }
    func_003D8330(a, &key);
    n = rec->b4 >> 2;
    for (i = 0; i < n; i++) {
        unsigned char* ids = (unsigned char*)rec + rec->hdr[i] * 4 + 0xC;
        int j;

        for (j = 0; j < 4; j++) {
            UnkSpan span;
            unsigned char c = ids[j];
            int v;
            int r;
            long bits;

            if (c == 0xFF) {
                continue;
            }
            r = func_003DB3E0(table, c);
            v = (unsigned short)STATE.entries[i + first].c;
            if (func_003DB838(D_004A4824[STATE.entries[i + first].a], v, &span)) {
                /* The callback takes an int; the shift goes through a long first (dsll32/dsra32). */
                bits = 1 << span.ids[j];
                ((void (*)(int, int, int, int))D_0044FF90[2])(a, r, (int)bits, key);
            }
        }
    }
}
#endif
