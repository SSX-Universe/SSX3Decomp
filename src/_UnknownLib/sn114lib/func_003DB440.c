#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB440", func_003DB440);
#ifdef SKIP_ASM
/* A record: an 8-byte head, a header of (b4 >> 2) entry bytes at 0x8 rounded to words, b6 words, then count words. */
typedef struct {
    char pad0[4];
    unsigned char b4;     /* 0x4: >> 2 = header byte count */
    unsigned char count;  /* 0x5 */
    unsigned char b6;     /* 0x6 */
    char pad7;
    unsigned char hdr[4]; /* 0x8 */
} UnkRecord;

int func_003DB440(UnkRecord* r, int id) {
    int n = r->b4 >> 2;
    int i = 0;
    int found = 0;

    for (; i < n; i++) {
        unsigned char* e = (unsigned char*)r + r->hdr[i] * 4;
        int j;
        if (e[2] == id) {
            found = 1;
            break;
        }
        for (j = 0; j < 4; j++) {
            if ((e + j)[8] == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
#endif
