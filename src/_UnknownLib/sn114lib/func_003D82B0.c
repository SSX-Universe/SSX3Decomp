#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D82B0", func_003D82B0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

unsigned short func_003D82B0(UnkKey* key) {
    UnkBankEntry* entry;
    unsigned short result = 0;

    if (UnkBank_find(key, &entry)) {
        result = entry->bank->field14;
    }
    return result;
}
#endif
