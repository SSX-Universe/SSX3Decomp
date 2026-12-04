#include "common.h"
#include "filesys.h"

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackz);

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpack);
#ifdef SKIP_ASM
char* FILE_loadpack(const char* name, int memFlags)
{
    return FILE_loadpackz(name, memFlags);
}
#endif
