#include "common.h"
#include "util/bxps2memcard.h"
#include <string.h>

INCLUDE_ASM("_Unknown/func_002C41D8", GetDir__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const char* dir)
{
    strcpy(DirName, dir);
    func_002C48C0(5);
}
#endif
