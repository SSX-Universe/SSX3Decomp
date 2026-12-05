#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAAB0", func_003DAAB0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DAAB0(UnkRecord* r, UnkPattern* pat) {
    int i = 0;
    int result = 1;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFF) {
            unsigned int c = pat->idx[i];
            if (c != 0xFF && (c & 0x80)) {
                unsigned int* words = (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) +
                                                      ((r->b6 * 4 + 3) & 0xFFFFFFFC));
                c &= 0x7F;
                if (words != 0 && words[c] == 0) {
                    result = 0;
                    break;
                }
            }
        }
    }
    return result;
}
#endif
