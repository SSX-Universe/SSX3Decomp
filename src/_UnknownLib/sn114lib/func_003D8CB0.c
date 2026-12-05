#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8CB0", func_003D8CB0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    char pad0[6];
    unsigned char count;     /* 0x6 */
    char pad7[5];
    unsigned short index[1]; /* 0xC: count entries, word offsets of the weight bytes */
} UnkWeights;

typedef struct {
    unsigned char weight : 5; /* scaled by D_004506E0[range] */
    unsigned char range : 3;
} UnkWeight;

static __inline__ int UnkWeight_get(UnkWeight* e) {
    return e->weight * D_004506E0[e->range];
}

#define WEIGHT(e) UnkWeight_get(e)

void func_003D8CB0(UnkWeights* w, unsigned char* out) {
    int weights[100];
    int n = w->count;
    int total = 0;
    int k;
    int i;
    int r;
    int* p;
    unsigned short* idx;
    UnkWeight* e;

    if (n != 0) {
        p = weights;
        idx = w->index;
        i = n;
        do {
            e = (UnkWeight*)((char*)w + *idx * 4);
            *p = WEIGHT(e);
            p++;
            total += WEIGHT(e);
            idx++;
        } while (--i != 0);
    }
    for (k = 0; total > 0; k++) {
        r = func_003DB5C0(total, -1);
        for (i = 0; i < n; i++) {
            r -= weights[i];
            if (r < 0) {
                break;
            }
        }
        out[k] = i;
        total -= weights[i];
        weights[i] = 0;
    }
    for (i = 0; i < n; i++) {
        e = (UnkWeight*)((char*)w + w->index[i] * 4);
        if (WEIGHT(e) == 0) {
            out[k] = i;
            k++;
        }
    }
}
#endif
