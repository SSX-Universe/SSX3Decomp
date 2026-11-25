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

INCLUDE_ASM("bx/bigfile", _$_8cBigFile);
#ifdef SKIP_ASM
cBigFile::~cBigFile()
{
    close();
}
#endif

INCLUDE_ASM("bx/bigfile", close__8cBigFile);

INCLUDE_ASM("bx/bigfile", cBigFile_open);

