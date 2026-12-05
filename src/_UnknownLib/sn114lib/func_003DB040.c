#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB040", func_003DB040);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    char pad0[6];
    unsigned char b6;        /* 0x6 */
    unsigned char b7;        /* 0x7: low nibble = triple count */
    char pad8[4];
    unsigned short index[1]; /* 0xC: word offsets of the patterns */
} UnkTripleHead;

typedef struct {
    int a; /* 0x0 */
    int b; /* 0x4: id */
    int c; /* 0x8: kind */
} UnkTriple;

typedef struct {
    unsigned char a, b, c;
} UnkTripleBytes;

int func_003D8330(int a, int* out);

void func_003DB040(int a, UnkTripleHead* rec, int which, int* args) {
    int key;
    int n;
    int i;
    UnkRecord* pat;
    UnkTripleBytes* base;

    if (D_0044FF90[2] == 0) {
        return;
    }
    func_003D8330(a, &key);
    n = rec->b7 & 0xF;
    pat = (UnkRecord*)((char*)rec + rec->index[which] * 4);
    base = (UnkTripleBytes*)((char*)rec + (((rec->b6 * 2 + 3) & 0x3FC) + 0xC));
    for (i = 0; i < n; i++) {
        UnkTriple t;
        int x = base[i].a;
        int id = base[i].b;
        int kind = base[i].c;

        t.a = x;
        t.b = id;
        t.c = kind;
        switch (kind) {
            case 0:
            case 3: {
                int cnt = pat->b4 >> 2;
                int found = 0;
                int j;
                for (j = 0; j < cnt; j++) {
                    UnkPattern* q = (UnkPattern*)((char*)pat + pat->hdr[j] * 4);
                    int k;
                    if (q->b2 == id) {
                        found = 1;
                        break;
                    }
                    for (k = 0; k < 4; k++) {
                        if (q->ids[k] == id) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (found) {
                    ((void (*)(int, int, int, int))D_0044FF90[2])(a, x, args[id], key);
                }
                break;
            }
            case 1:
            case 2:
            case 4:
            case 5:
                break;
        }
    }
}
#endif
