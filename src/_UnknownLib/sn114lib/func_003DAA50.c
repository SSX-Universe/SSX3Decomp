#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAA50", func_003DAA50);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003DAA50(UnkRecord* r) {
    int i = 0;
    unsigned int* words = RECORD_WORDS(r);

    for (; i < r->count; i++) {
        words[i] = 0;
    }
}
#endif
