#include "common.h"
#include "bx/bx.h"
#include "filesys.h"

INCLUDE_ASM("bx/bx", BXFILE_exists);
#ifdef SKIP_ASM
int BXFILE_exists(const char* name)
{
    tFileInfo info;
    return FILESYS_bypassqueuefileinfo(name, 1, &info) == 1;
}
#endif

INCLUDE_ASM("bx/bx", BXFILE_sizez__FPCc);
#ifdef SKIP_ASM
int BXFILE_sizez(const char* fileName)
{
    tFileInfo info;
    info.Size = 0;
    bool notFound = FILESYS_bypassqueuefileinfo(fileName, 1, &info) != 1;
    if (notFound) {
        return 0;
    }
    return info.Size;
}
#endif

INCLUDE_ASM("bx/bx", BXFILE_size);
#ifdef SKIP_ASM
int BXFILE_size(const char* name)
{
    tFileInfo info;
    info.Size = 0;
    FILESYS_bypassqueuefileinfo(name, 1, &info);
    return info.Size;
}
#endif
