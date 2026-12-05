#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA810", func_003DA810);
#ifdef SKIP_ASM
typedef struct {
    struct {
        char pad0[7];
        unsigned char flag; /* 0x7 */
    } entries[12];          /* 0x00 */
    unsigned char b60;      /* 0x60 */
    unsigned char count;    /* 0x61 */
    unsigned char buf[200]; /* 0x62 */
} UnkQueue;

int func_003DA810(UnkQueue* q, int value) {
    int result = 0;

    if (q->count < 200) {
        result = 1;
        q->buf[q->count] = value;
        q->count++;
    }
    return result;
}
#endif
