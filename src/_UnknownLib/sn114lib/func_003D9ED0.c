#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D9ED0", func_003D9ED0);
#ifdef SKIP_ASM
typedef struct {
    char pad0[6];
    unsigned char b6;    /* 0x6 */
    unsigned char lo : 4; /* 0x7 */
    signed char hi : 4;
} UnkTable;

typedef struct {
    char pad0[4];
    unsigned char b4; /* 0x4 */
} UnkRecord;

typedef struct {
    int a;
    int b;
    int c;
} UnkTriple;

int func_003D9ED0(UnkTable* t, UnkRecord* r, unsigned int* masks) {
    int count = t->hi;
    int result = 1;

    if (count != 0) {
        unsigned int* words = (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8));
        unsigned char* e = (unsigned char*)t + (((t->b6 * 2 + 3) & 0xFFFFFFFC) + 0xC) + ((t->lo * 3 + 3) & ~3);

        UnkTriple tr;
        unsigned int a, b, c;
        int i;
        if (count > 0) {
            unsigned char* p = e;
            i = 0;
            do {
                unsigned int w = *words;
                a = p[0];
                b = p[1];
                c = p[2];
                if (w != 0 && !(w & masks[b])) {
                    result = 0;
                    break;
                }
                i++;
                words++;
                p += 3;
            } while (i < count);
            tr.c = c;
            tr.b = b;
            tr.a = a;
        }
    }
    return result;
}
#endif
