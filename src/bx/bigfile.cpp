#include "common.h"
#include "filesys.h"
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
#ifdef SKIP_ASM
bool cBigFile::close()
{
    bool closed = true;
    if (Mounted) {
        closed = FILESYS_delbigsync(Handle, 100) != 0;
    }
    Mounted = false;
    return closed;
}
#endif

INCLUDE_ASM("bx/bigfile", open__8cBigFilePCci);

