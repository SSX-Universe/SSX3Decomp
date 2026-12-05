#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D69F0", func_003D69F0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D69F0(UnkSlot_004A4824* s) {
    int result = -1;
    int i;

    if (D_004A4824 != 0) {
        if (s->count != 0) {
            unsigned char* p = SLOT_DATA(s);
            int skip = 0;
            if (s->flags & 0x80) {
                skip = (s->width + 7) / 8 + 1;
            }
            p += skip;
            if (p[0] != 0) {
                goto end;
            }
            for (i = 0; i < s->count; i++) {
                if (p[i + 1] != 0xFF) {
                    goto end;
                }
            }
        }
        {
            int idx = -1;
            for (i = 0; i < D_004A4828; i++) {
                if (D_004A4824[i] == 0) {
                    idx = i;
                    break;
                }
            }
            result = idx;
        }
        if (result >= 0) {
            if (s->flags & 0x80) {
                unsigned char* bm = SLOT_DATA(s);
                unsigned int n = bm[0];
                if ((int)n > 0) {
                    unsigned int r = (unsigned int)D_004A4834 % n;
                    unsigned int start = r * s->width / n;
                    unsigned int end = (r + 1) * s->width / n;
                    int bit = start & 7;
                    unsigned char* q = bm + (start >> 3) + 1;
                    int count = end - start;
                    if (count > 0) {
                        do {
                            *q |= 1 << bit;
                            bit++;
                            if (bit == 8) {
                                bit = 0;
                                q++;
                            }
                        } while (--count != 0);
                    }
                }
            }
            D_004A4824[result] = s;
        }
    }
end:
    return result;
}
#endif
