#include "common.h"
#include "bx/bx.h"

INCLUDE_ASM("bx/bx", BXFILE_exists);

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

