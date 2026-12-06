#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchsamp", iSPCH_GetSampleSizeData);
#ifdef SKIP_ASM


int iSPCH_GetSampleSizeData(VOXBANKHDR* s, int index, UnkSpan* out) {
    int result = 0;
    int done = 0;
    int end = 0;

    out->ids[3] = 0xFF;
    out->start = -1;
    out->length = 0;
    out->n = 0;
    out->ids[0] = 0xFF;
    out->ids[1] = 0xFF;
    out->ids[2] = 0xFF;
    if (index < s->width) {
        int n = s->flags & 0xF;
        int stride = n + 2;
        unsigned char* rec;
        unsigned char* base;
        unsigned char* p;
        int i;
        int scale;
        int start;

        out->n = n;
        rec = s->rows;
        base = rec;
        rec = rec + index * stride;
        for (i = 0; i < n; i++) {
            out->ids[i] = rec[2 + i];
        }
        if (rec[0] & 0x80) {
            index = rec[1];
            rec = base + index * stride;
        }
        p = rec + stride;
        scale = (s->scale + 1) << 8;
        index++;
        start = (rec[0] << 8) + rec[1];
        start *= scale;
        out->start = start;
        while (!done) {
            if (index >= s->width) {
                end = s->end * scale;
                done = 1;
            } else if (p[0] & 0x80) {
                p += stride;
                index++;
            } else {
                done = 1;
                end = (p[0] << 8) + p[1];
                end *= scale;
            }
        }
        out->length = end - start;
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchsamp", func_003DB978);
#ifdef SKIP_ASM
typedef struct Func003DB978Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
    /* 0x8 */ int unk8;
    /* 0xC */ unsigned char unkC;
    /* 0xD */ unsigned char unkD;
    /* 0xE */ unsigned char unkE;
    /* 0xF */ unsigned char unkF;
} Func003DB978Obj;

void func_003DB978(Func003DB978Obj* obj) {
    obj->unk4 = -1;
    obj->unk0 = 0;
    obj->unk8 = 0;
    obj->unkC = 0xFF;
    obj->unkD = 0xFF;
    obj->unkE = 0xFF;
    obj->unkF = 0xFF;
}
#endif

INCLUDE_ASM("lib/spch/spchsamp", SPCHEXT_gettick);
#ifdef SKIP_ASM

unsigned int SPCHEXT_gettick(void) {
    unsigned int result = 0;

    if (D_0044FFB0[0] != 0) {
        result = D_0044FFB0[0]();
    }
    return result;
}
#endif
