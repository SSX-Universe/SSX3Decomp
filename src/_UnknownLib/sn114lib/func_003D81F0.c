#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D81F0", func_003D81F0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D81F0(UnkKey* key, int* value) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        *value = entry->value;
    }
    return result;
}
#endif
