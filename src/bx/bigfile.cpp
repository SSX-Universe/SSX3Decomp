#include "common.h"
#include "bx/bigfile.h"

INCLUDE_ASM("bx/bigfile", __8cBigFile);
#ifdef SKIP_ASM
cBigFile::cBigFile()
{
    Handle = -1;
    Mounted = false;
}
#endif

INCLUDE_ASM("bx/bigfile", cBigFile_cBigFile1);

INCLUDE_ASM("bx/bigfile", cBigFile__cBigFile);

INCLUDE_ASM("bx/bigfile", cBigFile_close);

INCLUDE_ASM("bx/bigfile", cBigFile_open);

