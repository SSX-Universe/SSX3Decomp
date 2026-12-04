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

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom__FiPv);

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

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsize);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadsizez);

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatatom__FiPv);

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
