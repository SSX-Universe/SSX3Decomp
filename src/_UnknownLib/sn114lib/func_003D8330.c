#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8330", func_003D8330);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D8330(UnkKey* key, int* out) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        *out = entry->bank->b9;
    }
    return result;
}
#endif
