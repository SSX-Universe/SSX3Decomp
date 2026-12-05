#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA578", func_003DA578);
#ifdef SKIP_ASM
/* A match pattern: up to 8 ids (0xFE = from the slot bitmap, 0 and 0xFF = any), indices into words[]. */
typedef struct {
    char pad0[4];
    signed char count;    /* 0x4 */
    char pad5[3];
    unsigned char ids[8]; /* 0x8 */
    unsigned char idx[4]; /* 0x10: 0x80 = index into the record's words */
    unsigned int mask[4]; /* 0x14 */
} UnkPattern;

int func_003DA578(UnkPattern* pat) {
    int i = 0;
    int result = 0;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            result = 1;
            break;
        }
    }
    return result;
}
#endif
