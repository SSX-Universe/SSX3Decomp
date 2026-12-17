#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "refpack.h"
#include "sifdev.h"
#include "string.h"

// The parameters of a synchronous load (PSP layout). Size 0x14.
struct FILEREQUEST {
    /* 0x00 */ const char* name;
    /* 0x04 */ void* location;
    /* 0x08 */ int parm;
    /* 0x0C */ int abortflag;
    /* 0x10 */ int flags;
};

// The parameters of a load of several files (no symbol table has the struct's name). Size 0x14.
struct FILELISTREQUEST {
    /* 0x00 */ int count;
    /* 0x04 */ const char** names;
    /* 0x08 */ void** results;
    /* 0x0C */ int memFlags;
    /* 0x10 */ int abortflag;
};

int sync_priority = 100;
int loadfileatom(int priority, void* userdata);
int loadfileatatom(int priority, void* userdata);
int loadfilesizeatom(int priority, void* userdata);
// The hook the loads allocate their buffers with: alloc(name, size, flags).

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_exists);
#ifdef SKIP_ASM
int FILE_exists(const char* name)
{
    return FILESYS_existssync(name, sync_priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", filesizeatom);
#ifdef SKIP_ASM
// FILE_size's atom: the size of the request's file, 0 when it doesn't open.
int filesizeatom(int priority, void* data)
{
    FILEREQUEST* req = (FILEREQUEST*)data;
    int handle;
    int size;
    int pri;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        pri = priority - 1;
        size = FILESYS_sizesync(handle, pri);
        FILESYS_closesync(handle, pri);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_size);
#ifdef SKIP_ASM
int FILE_size(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 1;
    return FILESYS_atomic(filesizeatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_sizez);
#ifdef SKIP_ASM
// FILE_size without the abort on failure (the "z" form of the other loads; no symbol table has its name).
int FILE_sizez(const char* name)
{
    FILEREQUEST req;
    req.name = name;
    req.abortflag = 0;
    return FILESYS_atomic(filesizeatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom__FiPv);
#ifdef SKIP_ASM
// Loads a whole file into a buffer from the allocation hook; runs on the file system's thread.
int loadfileatom(int priority, void* userdata)
{
    int handle;
    int size;
    char* buffer;
    int pri;
    FILEREQUEST* req = (FILEREQUEST*)userdata;

    if (!FILESYS_opensync(req->name, 1, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = gFileSysOpts.malloc(req->name, size, req->flags);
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
int loadfilesizeatom(int priority, void* userdata)
{
    FILEREQUEST* req = (FILEREQUEST*)userdata;
    int handle;
    int size;
    char* buffer;
    int pri;

    if (!FILESYS_opensync(req->name, 1, priority, &handle)) {
        return 0;
    }
    pri = priority - 1;
    size = FILESYS_sizesync(handle, pri);
    buffer = gFileSysOpts.malloc(req->name, size, req->flags);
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
int loadfileatatom(int priority, void* userdata)
{
    FILEREQUEST* req = (FILEREQUEST*)userdata;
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

INCLUDE_ASM("realcore/file/cmn/hlsfile", scatterloadatom);
#ifdef SKIP_ASM
// Loads each file of a list request; returns 0 when any of them fails.
int scatterloadatom(int priority, void* data)
{
    FILELISTREQUEST* req = static_cast<FILELISTREQUEST*>(data);
    int ok = 1;

    for (int i = 0; i < req->count; i++) {
        req->results[i] = FILE_loadz(req->names[i], req->memFlags);
        if (req->results[i] == 0) {
            ok = 0;
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterload);
#ifdef SKIP_ASM
// Loads a list of files into results on the file system's thread; true when all of them load.
int FILE_scatterload(int count, const char** names, void** results, int memFlags)
{
    if (count <= 0) {
        return 0;
    }
    FILELISTREQUEST req;
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 1;
    return FILESYS_atomic(scatterloadatom, 0, sync_priority, &req) == 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterloadz);
#ifdef SKIP_ASM
// FILE_scatterload without the abort on failure.
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags)
{
    if (count <= 0) {
        return 0;
    }
    FILELISTREQUEST req;
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 0;
    return FILESYS_atomic(scatterloadatom, 0, sync_priority, &req) == 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadbigheaderatom);
#ifdef SKIP_ASM
// FILE_loadbigheader's atom: loads a big file's header into a buffer from the allocation hook, reading 0xA90 bytes
// first and the rest when the header is larger.
int loadbigheaderatom(int priority, void* data)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(data);
    int handle;
    char* header;
    int size;
    char* full;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        header = gFileSysOpts.malloc(req->name, 0xA90, req->parm);
        if (header != 0) {
            FILESYS_readsync(handle, 0, header, 0xA90, priority - 1);
            if (!BIG_typeofheader(header)) {
                gFileSysOpts.free(header);
                FILESYS_closesync(handle, priority - 1);
                return 0;
            }
            size = BIG_sizeofheader(header);
            if (size > 0xA90) {
                full = gFileSysOpts.malloc(req->name, size, req->parm);
                if (full == 0) {
                    gFileSysOpts.free(header);
                    FILESYS_closesync(handle, priority - 1);
                    return 0;
                }
                MEM_copy(full, header, 0xA90);
                gFileSysOpts.free(header);
                header = full;
                FILESYS_readsync(handle, 0xA90, header + 0xA90, size - 0xA90, priority - 1);
            }
            FILESYS_closesync(handle, priority - 1);
            return reinterpret_cast<int>(header);
        }
        FILESYS_closesync(handle, priority - 1);
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheader);
#ifdef SKIP_ASM
void* FILE_loadbigheader(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 1;
    return (void*)FILESYS_atomic(loadbigheaderatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheaderz);
#ifdef SKIP_ASM
// FILE_loadbigheader without the abort on failure (no symbol table has its name).
void* FILE_loadbigheaderz(const char* name, int memFlags)
{
    FILEREQUEST req;
    req.name = name;
    req.parm = memFlags;
    req.abortflag = 0;
    return (void*)FILESYS_atomic(loadbigheaderatom, 0, sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_save);
#ifdef SKIP_ASM
int FILE_save(const char* path, const char* data, int size)
{
    char name[0x100];
    int file;
    name[0] = 0;
    if (strncmp(path, REAL_filedevice, strlen(REAL_filedevice))) {
        strcpy(name, REAL_filedevice);
    }
    strcat(name, path);
    file = sceOpen(name, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (file >= 0) {
        do {
            if (size > 0x1000) {
                sceWrite(file, data, 0x1000);
                size -= 0x1000;
                data += 0x1000;
            } else {
                sceWrite(file, data, size);
                size = 0;
            }
        } while (size > 0);
        sceClose(file);
    }
    return file >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_savez);
#ifdef SKIP_ASM
int FILE_savez(const char* path, const char* data, int size)
{
    char name[0x100];
    int file;
    name[0] = 0;
    if (strncmp(path, REAL_filedevice, strlen(REAL_filedevice))) {
        strcpy(name, REAL_filedevice);
    }
    strcat(name, path);
    file = sceOpen(name, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (file >= 0) {
        do {
            if (size > 0x1000) {
                if (sceWrite(file, data, 0x1000) < 0) {
                    return 0;
                }
                size -= 0x1000;
                data += 0x1000;
            } else {
                if (sceWrite(file, data, size) < 0) {
                    return 0;
                }
                size = 0;
            }
        } while (size > 0);
        if (sceClose(file) < 0) {
            return 0;
        }
    }
    return file >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_unpacksizez);
#ifdef SKIP_ASM
// A packed file's unpacked size, read from its header; 0 if it doesn't load.
int FILE_unpacksizez(const char* name)
{
    char header[0x80];
    int size;
    if (FILE_loadatz(name, header, sizeof(header))) {
        size = unpacksizez(header);
    } else {
        size = 0;
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_unpacksize);
#ifdef SKIP_ASM
// The unpacked size of a (possibly packed) file, from its first 0x80 bytes.
int FILE_unpacksize(const char* name) {
    char header[0x80];

    FILE_loadatz(name, header, 0x80);
    return unpacksizez(header);
}
#endif
