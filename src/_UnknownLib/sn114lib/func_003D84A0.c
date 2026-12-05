#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D84A0", func_003D84A0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D84A0(UnkKey* key, UnkBankEntry** out) {
    return UnkBank_find(key, out);
}
#endif
