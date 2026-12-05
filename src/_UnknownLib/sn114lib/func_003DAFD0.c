#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAFD0", func_003DAFD0);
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

void func_003DAFD0(UnkQueue* q) {
    int i;

    q->count = 0;
    q->b60 = 0;
    for (i = 11; i >= 0; i--) {
        q->entries[i].flag = 0;
    }
}
#endif
