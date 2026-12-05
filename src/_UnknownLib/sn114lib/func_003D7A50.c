#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7A50", func_003D7A50);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    int first;          /* 0x0 */
    unsigned char* rest; /* 0x4 */
} UnkVoiceArg;

typedef struct {
    char pad0[6];
    unsigned char b6;      /* 0x6 */
    unsigned char lo : 4;  /* 0x7 */
    signed char hi : 4;
    char pad8[2];
    unsigned char bA;      /* 0xA: 0x10 = has data, 0x8 = skip a block */
} UnkRecordHead;

int func_003D7760(UnkVoiceArg* arg, int index);

int func_003D7A50(int index) {
    UnkVoiceArg arg;
    int ok = 0;
    int r;

    arg.first = 0;
    arg.rest = 0;
    if (D_00450660[index].id != 0xFFFF) {
        UnkRecordHead* h = (UnkRecordHead*)func_003D7110((UnkKey*)&D_00450660[index]);
        if (h != 0) {
            int found = 0;
            if ((h->bA >> 4) & 1) {
                unsigned char* p = (unsigned char*)h + (((h->b6 * 2 + 3) & 0xFFFFFFFC) + 0xC) + ((h->lo * 3 + 3) & ~3) +
                                   ((h->hi * 3 + 3) & ~3);
                found = 1;
                if ((h->bA >> 3) & 1) {
                    p += (h->b6 * 2 + 7) & 0xFFFFFFFC;
                }
                arg.first = p[0];
                arg.rest = p + 2;
            }
            ok = found;
        }
    }
    if (ok) {
        r = func_003D7760(&arg, index);
    } else {
        r = func_003D7760(0, index);
    }
    if (ok && r < 0) {
        r = func_003D7760(0, index);
    }
    return r;
}
#endif
