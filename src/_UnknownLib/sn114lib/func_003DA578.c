#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA578", func_003DA578);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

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
