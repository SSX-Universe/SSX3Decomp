#include "common.h"
#include "mutex.h"
#include "filesys.h"

// An asynchronous load request. Size 0x30. (stream.cpp has a different struct of the same name.)
struct REQUESTSTRUCTtag {
    /* 0x00 */ int id; // low byte: index in the request array; above it a counter, so stale ids don't match
    /* 0x04 */ REQUESTSTRUCTtag* nextreq;
    /* 0x08 */ int bytesread;
    /* 0x0C */ int releaseflag;
    /* 0x10 */ int cancelflag;
    /* 0x14 */ char* loadaddr;
    /* 0x18 */ void (*callback)();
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

#ifdef SKIP_ASM
// Names from the PSP build's hlafile statics.
static REQUESTSTRUCTtag* request; // the request array
static int numrequests;
static REQUESTQUEUE freequeue;
static int requestidcounter;
static MUTEX mutex;
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", queueadd);

INCLUDE_ASM("realcore/file/cmn/hlafile", queuefetch__FP12REQUESTQUEUE);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    REQUESTSTRUCTtag* req;
    MUTEX_lock(&mutex);
    req = 0;
    if (queue->head != 0) {
        req = queue->head;
        queue->head = req->nextreq;
    }
    MUTEX_unlock(&mutex);
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", newrequestid__FP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
void newrequestid(REQUESTSTRUCTtag* req)
{
    requestidcounter += 0x100;
    if (requestidcounter == 0) {
        requestidcounter = 0x100;
    }
    req->id = (req->id & 0xFF) | requestidcounter;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", locaterequest__Fi);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* locaterequest(int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;
    if (id < 0x100 || index >= numrequests) {
        return 0;
    }
    req = &request[index];
    if (req->id != id) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest);

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileclosecallback__FiiPv);
#ifdef SKIP_ASM
void finishrequest(REQUESTSTRUCTtag* req);

void loadfileclosecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = (REQUESTSTRUCTtag*)data;
    FILESYS_completeop(req->fop);
    finishrequest(req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF0F0);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF2C0);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF3C0);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_init);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_restore);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_loadat);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF808);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF8E8);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel);
