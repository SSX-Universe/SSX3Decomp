#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA750", func_003DA750);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short pad0;
    short row; /* 0x2 */
} UnkRowRef;

static __inline__ int UnkBitTest(unsigned char* map, int bit) {
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}

static __inline__ int UnkRowBit(UnkSlot_004A4824* s, int width, int row, int col) {
    int r = 0;
    if (row < s->limit) {
        int skip = 0;
        unsigned char* data = SLOT_DATA(s);
        unsigned char* p;
        int n;
        col += width * row;
        if (s->flags & 0x80) {
            skip = (width + 7) / 8 + 1;
        }
        p = data + skip;
        n = s->count;
        if (n) {
            p += n + 1;
        }
        r = UnkBitTest(p, col);
    }
    return r;
}

int func_003DA750(UnkRowRef* ref, UnkSlot_004A4824* s, int col) {
    int row = ref->row;
    int r = 0;

    if (row < s->limit) {
        int width = s->width;
        int skip = 0;
        unsigned char* data;
        unsigned char* p;
        int n;
        col += width * row;
        data = SLOT_DATA(s);
        if (s->flags & 0x80) {
            skip = (width + 7) / 8 + 1;
        }
        p = data + skip;
        n = s->count;
        if (n) {
            p += n + 1;
        }
        r = UnkBitTest(p, col);
    }
    return r;
}
#endif
