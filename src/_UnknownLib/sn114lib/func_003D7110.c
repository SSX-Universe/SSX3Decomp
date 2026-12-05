#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7110", func_003D7110);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

unsigned short* func_003D7110(UnkKey* key) {
    UnkBankEntry* entry;
    unsigned short* result = 0;

    if (UnkBank_find(key, &entry)) {
        result = UnkBank_findRecord(entry->bank, key->id);
    }
    return result;
}
#endif
