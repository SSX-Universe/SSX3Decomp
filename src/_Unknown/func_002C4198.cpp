#include "common.h"
#include "util/bxps2memcard.h"
#include <string.h>
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_002C4198", GetDir__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const unsigned short* dir)
{
    char name[0x3F0];
    strcpy(name, dir);
    GetDir(name);
}
#endif
