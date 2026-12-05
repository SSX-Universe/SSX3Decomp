#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB208", func_003DB208);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    char pad0[6];
    unsigned char b6;      /* 0x6 */
    unsigned char b7;      /* 0x7: low nibble = triple count */
} UnkRecordHead;

typedef struct {
    int a; /* 0x0 */
    int b; /* 0x4: channel, 0 = the last one */
    int c; /* 0x8 */
} UnkTriple;

int func_003D8330(int a, int* out);

int func_003DB208(int a, UnkRecordHead* rec, int* args, unsigned char* missed) {
    int key;
    int result = 0;
    int miss = 0;
    int ch;
    int n;
    unsigned char* base;

    func_003D8330(a, &key);
    n = rec->b7 & 0xF;
    base = (unsigned char*)rec + (((rec->b6 * 2 + 3) & 0x3FC) + 0xC);
    for (ch = 1; ch < 21; ch++) {
        int i;
        for (i = 0; i < n; i++) {
            UnkTriple t;
            int arg;
            int r;
            int got = 0;
            unsigned char bit;
            unsigned char* p = base + i * 3;

            t.a = p[0];
            t.b = p[1];
            t.c = p[2];
            if (ch == 20) {
                if (t.b != 0) {
                    continue;
                }
                arg = 0;
            } else {
                if (t.b != ch) {
                    continue;
                }
                arg = args[ch];
            }
            bit = 1 << (7 - i);
            {
                int (*cb)(int, int, int, int) = (int (*)(int, int, int, int))D_0044FF90[1];
                int id = t.a;
                if (cb != 0) {
                    r = cb(a, id, arg, key);
                } else {
                    r = -1;
                }
            }
            if (r == 0) {
                got = 0;
            } else if (r > 0) {
                got = bit;
            } else {
                miss |= bit;
            }
            result |= got;
        }
    }
    *missed = miss;
    return result;
}
#endif
