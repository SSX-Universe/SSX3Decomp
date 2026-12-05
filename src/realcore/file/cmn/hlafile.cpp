#include "common.h"
#include "mutex.h"
#include "filesys.h"
#include "thread.h"
#include "synctask.h"
#include "asyncfile.h"

// An asynchronous load request. Size 0x30. (stream.cpp has a different struct of the same name.)
struct REQUESTSTRUCTtag {
    /* 0x00 */ int id; // low byte: index in the request array; above it a counter, so stale ids don't match
    /* 0x04 */ REQUESTSTRUCTtag* nextreq;
    /* 0x08 */ int bytesread;
    /* 0x0C */ int releaseflag;
    /* 0x10 */ int cancelflag;
    /* 0x14 */ char* loadaddr;
    /* 0x18 */ void (*callback)(int id); // told the request's id when it finishes
    // The running file operation, 0 once done. volatile to match: retail rereads it after every store.
    /* 0x1C */ volatile int fop;
    /* 0x20 */ int fhandle;
    /* 0x24 */ int foffset;
    /* 0x28 */ int readsize;
    /* 0x2C */ char* destaddr;
};

// A singly linked list of requests. Size 0x8.
struct REQUESTQUEUE {
    /* 0x0 */ REQUESTSTRUCTtag* head;
    /* 0x4 */ REQUESTSTRUCTtag* tail;
};

// The file system's memory hooks. D_00450C14 and D_00450C18 are its alloc and free, which most callers reach
// directly. Size 0xC.
struct tUnknownFileMemHooks {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ char* (*alloc)(const char* name, int size, int memtype);
    /* 0x8 */ int (*free)(void* address);
};

extern tUnknownFileMemHooks D_00450C10;
extern char* (*D_00450C14)(const char* name, int size, int memtype);
extern int (*D_00450C18)(void* address);

void queueadd(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req);
void releaserequest(REQUESTSTRUCTtag* req);
void finishrequest(REQUESTSTRUCTtag* req);
void loadfileclosecallback(int op, int result, void* data);
void loadfilereadcallback(int op, int result, void* data);
void loadfilesizecallback(int op, int result, void* data);
void func_003DF3C0(int op, int result, void* data);
REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue);
void newrequestid(REQUESTSTRUCTtag* req);
REQUESTSTRUCTtag* locaterequest(int id);

// hlafile's file statics, with their PSP names.
extern REQUESTSTRUCTtag* D_00450C34; // request: the request array
extern int D_00519BF0; // numrequests
extern REQUESTQUEUE gFileSysOpts; // freequeue (misnamed: this is hlafile's queue of free requests)
extern int D_00519C00; // requestidcounter
extern MUTEX D_00519C08; // mutex

INCLUDE_ASM("realcore/file/cmn/hlafile", queueadd__FP12REQUESTQUEUEP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
void queueadd(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req)
{
    MUTEX_lock(&D_00519C08);
    if (queue->head == 0) {
        queue->head = req;
    } else {
        queue->tail->nextreq = req;
    }
    queue->tail = req;
    req->nextreq = 0;
    MUTEX_unlock(&D_00519C08);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", queuefetch__FP12REQUESTQUEUE);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    REQUESTSTRUCTtag* req;
    MUTEX_lock(&D_00519C08);
    req = 0;
    if (queue->head != 0) {
        req = queue->head;
        queue->head = req->nextreq;
    }
    MUTEX_unlock(&D_00519C08);
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", newrequestid__FP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
void newrequestid(REQUESTSTRUCTtag* req)
{
    D_00519C00 += 0x100;
    if (D_00519C00 == 0) {
        D_00519C00 = 0x100;
    }
    req->id = (req->id & 0xFF) | D_00519C00;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", locaterequest__Fi);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* locaterequest(int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;
    if (id < 0x100 || index >= D_00519BF0) {
        return 0;
    }
    req = &D_00450C34[index];
    if (req->id != id) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest__FP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Frees a cancelled request's buffer and returns the request to the free queue.
void releaserequest(REQUESTSTRUCTtag* req)
{
    if (req->cancelflag != 0 && (unsigned int)req->loadaddr >= 2) {
        D_00450C18(req->loadaddr);
    }
    req->fop = 0;
    req->id &= 0xFF;
    queueadd(&gFileSysOpts, req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest__FP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Ends a request's file work: a cancelled request is released (unless its owner is releasing it), otherwise
// its callback is told.
void finishrequest(REQUESTSTRUCTtag* req)
{
    int cancelflag;
    void (*callback)(int id);
    int releaseflag;

    MUTEX_lock(&D_00519C08);
    req->fop = 0;
    cancelflag = req->cancelflag;
    callback = req->callback;
    releaseflag = req->releaseflag;
    MUTEX_unlock(&D_00519C08);
    if (cancelflag != 0) {
        if (releaseflag == 0) {
            releaserequest(req);
        }
    } else if (callback != 0) {
        callback(req->id);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileclosecallback__FiiPv);
#ifdef SKIP_ASM
void loadfileclosecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    FILESYS_completeop(req->fop);
    finishrequest(req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilereadcallback__FiiPv);
#ifdef SKIP_ASM
// One block of a load has been read: queues the next block of at most 0x8000 bytes, or closes the file after a
// short block or a cancel.
void loadfilereadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int size = FILESYS_completeop(req->fop);
    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfileclosecallback);
        }
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilereadcallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback__FiiPv);
#ifdef SKIP_ASM
// The file's size is known: allocates the buffer (readsize held the memory type until now) and starts reading.
void loadfilesizecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int size = FILESYS_completeop(req->fop);
    if (req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfileclosecallback);
        }
    } else {
        int memtype = req->readsize;
        char* buffer;
        req->readsize = size;
        buffer = D_00450C10.alloc("ASYNCFILEBUF", size, memtype);
        req->loadaddr = buffer;
        req->destaddr = buffer;
        req->fop = FILESYS_read(req->fhandle, req->foffset, buffer, req->readsize > 0x8000 ? 0x8000 : req->readsize, 99,
                                req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilereadcallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileopencallback__FiiPv);
#ifdef SKIP_ASM
// The file is open: a load into a new buffer asks for the size first, a load at an address starts reading.
void loadfileopencallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int handle = FILESYS_completeop(req->fop);
    req->fhandle = handle;
    if (handle == 0) {
        finishrequest(req);
    } else if (req->cancelflag != 0) {
        req->fop = FILESYS_close(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfileclosecallback);
        }
    } else if (req->loadaddr == 0) {
        req->fop = FILESYS_read(handle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilereadcallback);
        }
    } else {
        req->fop = FILESYS_size(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilesizecallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF3C0__FiiPv);
#ifdef SKIP_ASM
// loadfilereadcallback for a read from a file that stays open (func_003DF808): finishes instead of closing.
void func_003DF3C0(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    int size = FILESYS_completeop(req->fop);
    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        finishrequest(req);
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_003DF3C0);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_init);
#ifdef SKIP_ASM
void ASYNCFILE_init(int requests, int memtype)
{
    int i;
    if (D_00450C34 == 0 && requests <= 0x100) {
        D_00519BF0 = requests;
        D_00450C34 = (REQUESTSTRUCTtag*)D_00450C14("ASYNCFILE", requests * sizeof(REQUESTSTRUCTtag), memtype);
        gFileSysOpts.head = D_00450C34;
        gFileSysOpts.tail = &D_00450C34[requests - 1];
        MUTEX_create(&D_00519C08);
        for (i = 0; i < requests; i++) {
            D_00450C34[i].id = i;
            D_00450C34[i].nextreq = &D_00450C34[i + 1];
            D_00450C34[i].fop = 0;
        }
        D_00450C34[requests - 1].nextreq = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_restore);
#ifdef SKIP_ASM
// Cancels every request, waits for their file operations to end, and frees the request array.
void ASYNCFILE_restore()
{
    int i;
    int busy;
    if (D_00450C34 != 0) {
        for (i = 0; i < D_00519BF0; i++) {
            ASYNCFILE_cancel(D_00450C34[i].id);
        }
        for (;;) {
            busy = 0;
            for (i = 0; i < D_00519BF0; i++) {
                if (D_00450C34[i].fop != 0) {
                    busy = 1;
                }
            }
            if (!busy) {
                break;
            }
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            }
            THREAD_yield(0);
        }
        D_00450C10.free(D_00450C34);
        MUTEX_destroy(&D_00519C08);
        D_00450C34 = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load);
#ifdef SKIP_ASM
int ASYNCFILE_load(const char* name, int memtype)
{
    REQUESTSTRUCTtag* req = queuefetch(&gFileSysOpts);
    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->readsize = memtype;
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->callback = 0;
    req->foffset = 0;
    req->destaddr = 0;
    req->loadaddr = (char*)1;
    req->fop = FILESYS_open(name, 1, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, loadfileopencallback);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_loadat);
#ifdef SKIP_ASM
int ASYNCFILE_loadat(const char* name, void* address, int maxsize)
{
    REQUESTSTRUCTtag* req = queuefetch(&gFileSysOpts);
    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->readsize = maxsize;
    req->destaddr = (char*)address;
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->loadaddr = 0;
    req->callback = 0;
    req->foffset = 0;
    req->fop = FILESYS_open(name, 1, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, loadfileopencallback);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF808__FiiPvi);
#ifdef SKIP_ASM
// Reads size bytes at offset from a file that is already open, as a request.
int func_003DF808(int handle, int offset, void* data, int size)
{
    REQUESTSTRUCTtag* req = queuefetch(&gFileSysOpts);
    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->loadaddr = 0;
    req->callback = 0;
    req->fhandle = handle;
    req->foffset = offset;
    req->readsize = size;
    req->destaddr = (char*)data;
    req->fop = FILESYS_read(handle, offset, data, size > 0x8000 ? 0x8000 : size, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, func_003DF3C0);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF8E8__FiPFi_v);
#ifdef SKIP_ASM
// Sets a request's callback (if it has none); calls it now if the request has already finished.
void func_003DF8E8(int id, void (*callback)(int id))
{
    REQUESTSTRUCTtag* req = locaterequest(id);
    if (req != 0 && req->callback == 0) {
        int done;
        MUTEX_lock(&D_00519C08);
        done = req->fop == 0;
        req->callback = callback;
        MUTEX_unlock(&D_00519C08);
        if (done) {
            callback(id);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus);
#ifdef SKIP_ASM
// 1 when the request has finished, 0 while it runs, -1 for an unknown handle.
int ASYNCFILE_getstatus(int handle)
{
    REQUESTSTRUCTtag* req;
    int status;
    MUTEX_lock(&D_00519C08);
    req = locaterequest(handle);
    status = req != 0 ? req->fop == 0 : -1;
    MUTEX_unlock(&D_00519C08);
    return status;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release);
#ifdef SKIP_ASM
// Waits for a request, hands over its buffer and size, and frees the request. Returns 1, or -1 when the handle is
// unknown or the request was cancelled.
int ASYNCFILE_release(int handle, void** address, int* size)
{
    REQUESTSTRUCTtag* req;
    int cancelflag = 0;

    MUTEX_lock(&D_00519C08);
    req = locaterequest(handle);
    if (req != 0) {
        cancelflag = req->cancelflag;
        if (cancelflag == 0) {
            req->releaseflag = 1;
        }
    }
    MUTEX_unlock(&D_00519C08);
    if (req == 0 || cancelflag != 0) {
        return -1;
    }
    while (req->fop != 0) {
        FILESYS_waitop(req->fop);
    }
    if (req->cancelflag != 0) {
        if (address != 0) {
            *address = 0;
        }
        if (size != 0) {
            *size = 0;
        }
        releaserequest(req);
        return -1;
    }
    if (address != 0) {
        *address = req->destaddr - req->bytesread;
    }
    if (size != 0) {
        *size = req->bytesread;
    }
    releaserequest(req);
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel);
#ifdef SKIP_ASM
// Cancels a request: stops its file operation, or frees it at once if nothing is running and nobody is
// releasing it. Returns 1, or -1 when the handle is unknown or already cancelled.
int ASYNCFILE_cancel(int handle)
{
    REQUESTSTRUCTtag* req;
    int fop = 0;
    int cancelflag = 0;
    int releaseflag = 0;

    MUTEX_lock(&D_00519C08);
    req = locaterequest(handle);
    if (req != 0) {
        fop = req->fop;
        cancelflag = req->cancelflag;
        releaseflag = req->releaseflag;
        if (fop != 0 || releaseflag == 0) {
            req->cancelflag = 1;
        }
    }
    MUTEX_unlock(&D_00519C08);
    if (req == 0 || cancelflag != 0 || req->cancelflag == 0) {
        return -1;
    }
    if (fop != 0) {
        FILESYS_cancelop(fop);
    } else if (releaseflag == 0) {
        releaserequest(req);
    }
    return 1;
}
#endif
