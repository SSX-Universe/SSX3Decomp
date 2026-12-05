#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D85C8", func_003D85C8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D83B8(UnkKey* key, void** out);

int func_003D85C8(UnkRecord* r, UnkPattern* pat, int* vals, unsigned char* bits) {
    int ok = 1;
    int n = pat->count;
    int i;

    if (n >= 5) {
        ok = 0;
    } else if (n > 0) {
        unsigned int* mp = pat->mask;
        i = 0;
        do {
            unsigned int id = bits[i];
            int bit;
            unsigned int v;

            ok = 0;
            if (id >= 32) {
                break;
            }
            bit = 1 << id;
            if (bit & *mp) {
                unsigned int m;
                v = pat->ids[i];
                if (v == 0 || v == 0xFE) {
                    ok = 1;
                } else {
                    if (v == 0xFF) {
                        unsigned int c = pat->idx[i];
                        if (c & 0x80) {
                            c &= 0x7F;
                            ok = 1;
                            m = ((unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) + ((r->b6 * 4 + 3) & 0xFFFFFFFC)))[c];
                        } else {
                            UnkKey key = *(UnkKey*)vals;
                            unsigned char* out;
                            if (func_003D83B8(&key, (void**)&out)) {
                                ok = 1;
                                if (id != out[c]) {
                                    ok = 0;
                                }
                            }
                            goto next;
                        }
                    } else {
                        ok = 1;
                        m = vals[v];
                    }
                    if (!(bit & m)) {
                        ok = 0;
                    }
                }
            }
        next:
            if (!ok) {
                break;
            }
            i++;
            mp++;
        } while (i < n);
    }
    return ok;
}
#endif
