#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D83B8", func_003D83B8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D83B8(UnkKey* key, void** out) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        /* The data after the record index table, rounded up to a word. */
        *out = (char*)entry->bank + (((entry->bank->count * 2 + 3) & 0xFFFFFFFC) + 0x18);
    }
    return result;
}
#endif
