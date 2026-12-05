#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8460", func_003D8460);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

unsigned short* func_003D8460(UnkBank* b, unsigned int id) {
    return UnkBank_findRecord(b, id);
}
#endif
