#include "common.h"
#include "filesys.h"

// The parameters of a synchronous load (PSP layout). Size 0x14.
struct FILEREQUEST {
    /* 0x00 */ const char* name;
    /* 0x04 */ void* location;
    /* 0x08 */ int parm;
    /* 0x0C */ int abortflag;
    /* 0x10 */ int flags;
};

extern int sync_priority;
int loadfileatom(int priority, void* data);
int loadfileatatom(int priority, void* data);
int loadfilesizeatom(int priority, void* data);
// The hook the loads allocate their buffers with: alloc(name, size, flags).
extern char* (*D_00450C14)(const char* name, int size, int flags);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_exists);
#ifdef SKIP_ASM
int FILE_exists(const char* name)
{
    return FILESYS_existssync(name, sync_priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1728);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_size);
#ifdef SKIP_ASM
int FILE_size(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 1;
    return FILESYS_atomic(func_003E1728, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E17D8);
#ifdef SKIP_ASM
// FILE_size without the abort on failure (the "z" form of the other loads; no symbol table has its name).
int func_003E17D8(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 0;
    return FILESYS_atomic(func_003E1728, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom__FiPv);
#ifdef SKIP_ASM
// Loads a whole file into a buffer from the allocation hook; runs on the file system's thread.
int loadfileatom(int priority, void* data)
{
    int handle;
    int size;
    char* buffer;
    int pri;
    FILEREQUEST* req = (FILEREQUEST*)data;

    if (!FILESYS_opensync(req->name, 1, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = D_00450C14(req->name, size, req->flags);
    if (buffer == 0) {
        FILESYS_closesync(handle, pri);
        return 0;
    }
    FILESYS_readsync(handle, 0, buffer, size, pri);
    FILESYS_closesync(handle, pri);
    return (int)buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_load);
#ifdef SKIP_ASM
char* FILE_load(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.flags = memFlags;
    req.abortflag = 1;
    return (char*)FILESYS_atomic(loadfileatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadz);
#ifdef SKIP_ASM
void* FILE_loadz(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.flags = memFlags;
    req.abortflag = 0;
    return (void*)FILESYS_atomic(loadfileatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfilesizeatom__FiPv);
#ifdef SKIP_ASM
// loadfileatom, also storing the file's size in the request's parm.
int loadfilesizeatom(int priority, void* data)
{
    FILEREQUEST* req = (FILEREQUEST*)data;
    int handle;
    int size;
    char* buffer;
    int pri;

    if (!FILESYS_opensync(req->name, 1, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = D_00450C14(req->name, size, req->flags);
    if (buffer == 0) {
        FILESYS_closesync(handle, pri);
        return 0;
    }
    FILESYS_readsync(handle, 0, buffer, size, pri);
    FILESYS_closesync(handle, pri);
    req->parm = size;
    return (int)buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsize);
#ifdef SKIP_ASM
char* FILE_loadsize(const char* name, int* size, int memFlags)
{
    FILEREQUEST req;
    char* buffer;
    req.name = name;
    req.flags = memFlags;
    req.abortflag = 1;
    buffer = (char*)FILESYS_atomic(loadfilesizeatom, 0, sync_priority, &req);
    if (size != 0) {
        *size = req.parm;
    }
    return buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsizez);
#ifdef SKIP_ASM
char* FILE_loadsizez(const char* name, int* size, int memFlags)
{
    FILEREQUEST req;
    char* buffer;
    req.name = name;
    req.flags = memFlags;
    req.abortflag = 0;
    buffer = (char*)FILESYS_atomic(loadfilesizeatom, 0, sync_priority, &req);
    if (size != 0) {
        *size = req.parm;
    }
    return buffer;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatatom__FiPv);
#ifdef SKIP_ASM
// Reads a file into the request's location, at most parm bytes (no limit when parm isn't positive); returns the
// number of bytes read.
int loadfileatatom(int priority, void* data)
{
    FILEREQUEST* req = (FILEREQUEST*)data;
    int handle;
    int size = req->parm;

    if (size <= 0) {
        size = 0x7FFFFFFF;
    }
    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        int pri = priority - 1;
        size = FILESYS_readsync(handle, 0, req->location, size, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadat);
#ifdef SKIP_ASM
int FILE_loadat(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;
    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 1;
    req.flags = 0;
    return FILESYS_atomic(loadfileatatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadatz);
#ifdef SKIP_ASM
int FILE_loadatz(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;
    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 0;
    req.flags = 0;
    return FILESYS_atomic(loadfileatatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1C00);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1C98);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1D00);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1D68);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheader);
#ifdef SKIP_ASM
void* FILE_loadbigheader(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 1;
    return (void*)FILESYS_atomic(func_003E1D68, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_003E1F08);
#ifdef SKIP_ASM
// FILE_loadbigheader without the abort on failure (no symbol table has its name).
void* func_003E1F08(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 0;
    return (void*)FILESYS_atomic(func_003E1D68, 0, sync_priority, &req);
}
#endif
