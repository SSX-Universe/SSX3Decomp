#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8780", func_003D8780);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short pad0;
    short row; /* 0x2: -1 = none */
} UnkRowRef;

static __inline__ int UnkBitTest(unsigned char* map, int bit) {
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}

int func_003D8780(UnkRowRef* ref, UnkSlot_004A4824* s, int col) {
    int result = 1;
    int width = s->width;
    int row;

    if (width < col) {
        result = 0;
        goto end;
    }
    row = ref->row;
    if (row != -1) {
        int r = 0;
        if (row < s->limit) {
            int bit = width * row + col;
            int skip = 0;
            unsigned char* data = SLOT_DATA(s);
            unsigned char* p;
            int n;
            if (s->flags & 0x80) {
                skip = (width + 7) / 8 + 1;
            }
            p = data + skip;
            n = s->count;
            if (n) {
                p += n + 1;
            }
            r = UnkBitTest(p, bit);
        }
        result = r;
        if (!result) {
            goto end;
        }
    }
    if (s->flags & 0x80) {
        unsigned char* map = SLOT_DATA(s) + 1;
        result = UnkBitTest(map, col);
    }
end:
    return result;
}
#endif
