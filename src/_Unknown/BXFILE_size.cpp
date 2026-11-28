#include "common.h"
#include "filesys.h"

INCLUDE_ASM("_Unknown/BXFILE_size", BXFILE_size);
#ifdef SKIP_ASM
int BXFILE_size(const char* name)
{
    tFileInfo info;
    info.Size = 0;
    FILESYS_bypassqueuefileinfo(name, 1, &info);
    return info.Size;
}
#endif
