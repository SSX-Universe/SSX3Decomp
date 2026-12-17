#include "common.h"
#include "filesys.h"
#include "bx/bigfile.h"

// The memory flags the file system allocates with (unnamed small data).
extern int mb_default;

INCLUDE_ASM("bx/bigfile", __8cBigFile);
#ifdef SKIP_ASM
cBigFile::cBigFile()
{
    Handle = -1;
    Mounted = false;
}
#endif

INCLUDE_ASM("bx/bigfile", __8cBigFilePCci);
#ifdef SKIP_ASM
cBigFile::cBigFile(const char* path, int memtype)
{
    Handle = -1;
    Mounted = false;
    open(path, memtype);
}
#endif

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
#ifdef SKIP_ASM
// Mounts a .big file if it exists, with the file system's memory flags set for the call.
bool cBigFile::open(const char* bigname, int memtype)
{
    if (!FILESYS_existssync(bigname, 100)) {
        return false;
    }
    int oldFlags = mb_default;
    mb_default = memtype;
    if (FILESYS_addbigsync(bigname, memtype, 100, &Handle)) {
        Mounted = true;
    }
    mb_default = oldFlags;
    return Mounted;
}
#endif

