#include "common.h"
#include "filesys.h"
#include "stream.h"
#include "realfile.h"
#include "string.h"
#include "thread.h"
#include "synctask.h"

int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap);

INCLUDE_ASM("realcore/file/cmn/stream", validatehandle__FiPP15STREAMHEADERtagPP12TAPSTRUCTtag);
#ifdef SKIP_ASM
// A stream handle is its tap's address; returns nonzero when the handle is bad.
int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap)
{
    TAPSTRUCTtag* t = (TAPSTRUCTtag*)handle;
    STREAMHEADERtag* s;
    if (t == 0) {
        return 1;
    }
    s = t->stream;
    if (s->id != 0x4D525453) {
        return 1;
    }
    *tap = t;
    *stream = s;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", inbetween__FPcN20);
#ifdef SKIP_ASM
// Whether ptr lies in [start, end) of a circular buffer; end may have wrapped below start.
int inbetween(char* start, char* end, char* ptr)
{
    if (start <= end) {
        return ptr >= start && ptr < end;
    }
    return ptr >= start || ptr < end;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", decbufferusage__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Takes size bytes off the stream's buffer usage. When that drops it below the greedy level, the stream turns
// greedy again and a running read (state 1) goes back to the high priority.
void decbufferusage(STREAMHEADERtag* stream, int size)
{
    int oldusage;
    int usage;

    MUTEX_lock(&stream->mutex);
    oldusage = stream->bufferusage;
    usage = oldusage - size;
    stream->bufferusage = usage;
    MUTEX_unlock(&stream->mutex);
    if (oldusage >= stream->greedylevel && usage < stream->greedylevel) {
        stream->greedystate = 1;
        if (stream->state == 1) {
            FILESYS_priorityop(stream->fop, stream->priorityhigh);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", getfreerequest__FP15STREAMHEADERtag);
#ifdef SKIP_ASM
static int requestidcounter; // PSP name

// Takes a request off the stream's free list and gives it a new id (the index byte is kept).
REQUESTSTRUCTtag* getfreerequest(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* req;
    MUTEX_lock(&stream->mutex);
    req = 0;
    if (stream->freereq != 0) {
        req = stream->freereq;
        stream->freereq = req->nextreq;
        requestidcounter += 0x100;
        if (requestidcounter == 0) {
            requestidcounter = 0x100;
        }
        req->id = (req->id & 0xFF) | requestidcounter;
    }
    MUTEX_unlock(&stream->mutex);
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Appends a request to the stream's request list.
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    req->nextreq = 0;
    req->active = 1;
    MUTEX_lock(&stream->mutex);
    if (stream->lastreq == 0) {
        req->prevreq = 0;
        stream->firstreq = req;
        stream->curreq = req;
        stream->lastreq = req;
    } else {
        req->prevreq = stream->lastreq;
        stream->lastreq->nextreq = req;
        stream->lastreq = req;
    }
    MUTEX_unlock(&stream->mutex);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", locaterequest__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
REQUESTSTRUCTtag* locaterequest(STREAMHEADERtag* stream, int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;
    if (index >= stream->requests) {
        return 0;
    }
    req = &stream->request[index];
    if (id != req->id) {
        return 0;
    }
    if (req->active == 0) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", freerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Unlinks a request from the stream's request list and puts it on the free list.
void freerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    if (req == stream->firstreq) {
        stream->firstreq = req->nextreq;
    } else {
        req->prevreq->nextreq = req->nextreq;
    }
    if (req == stream->lastreq) {
        stream->lastreq = req->prevreq;
    } else {
        req->nextreq->prevreq = req->prevreq;
    }
    if (req == stream->curreq) {
        stream->curreq = req->nextreq ? req->nextreq : req->prevreq;
    }
    req->active = 0;
    req->nextreq = stream->freereq;
    stream->freereq = req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", filterchunk__FP15STREAMHEADERtagP14STREAMCHUNKHDR);
#ifdef SKIP_ASM
// The tap a chunk goes to: the first filter whose mask and value match its type, or -2 for none.
int filterchunk(STREAMHEADERtag* stream, STREAMCHUNKHDR* chunk)
{
    int i = 0;
    int type = chunk->type;
    while (i < stream->filters) {
        FILTERSTRUCTtag* filter = &stream->filter[i];
        if ((type & filter->mask) == filter->value) {
            return filter->tapnum;
        }
        i++;
    }
    return -2;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", parsechunks__FP15STREAMHEADERtag);

INCLUDE_ASM("realcore/file/cmn/stream", opencallback__FiiPv);
#ifdef SKIP_ASM
void opencallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = (STREAMHEADERtag*)data;
    stream->fhandle = FILESYS_completeop(stream->fop);
    if (stream->fhandle != 0) {
        restartstream(stream, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", closecallback__FiiPv);
#ifdef SKIP_ASM
void opencallback(int op, int result, void* data);

// The stream's file was closed: reopen it, and restart the stream once the open finishes.
void closecallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = (STREAMHEADERtag*)data;
    FILESYS_completeop(stream->fop);
    stream->fop = FILESYS_open(stream->fname, 1, stream->priorityhigh, stream);
    if (stream->fop != 0) {
        FILESYS_callbackop(stream->fop, opencallback);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", readcallback__FiiPv);
#ifdef SKIP_ASM
int parsechunks(STREAMHEADERtag* stream);
void startnextrequest(STREAMHEADERtag* stream, int priority);

// A read finished: account for the bytes, parse the chunks, then either read more or move to the next request.
void readcallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = (STREAMHEADERtag*)data;
    REQUESTSTRUCTtag* req = stream->curreq;
    int size;
    int done;
    int parsed;
    if (req->Unknown10 == 1) {
        size = stream->readsize;
        done = stream->foffset + size >= req->Unknown118;
    } else {
        size = FILESYS_completeop(stream->fop);
        done = size < stream->readsize;
    }
    stream->foffset += size;
    stream->dataend += size;
    parsed = parsechunks(stream);
    if (req->active == 4) {
        startnextrequest(stream, stream->priorityhigh);
    } else if (done || parsed != 0) {
        MUTEX_lock(&stream->mutex);
        if (req->active != 4) {
            req->active = 3;
        }
        MUTEX_unlock(&stream->mutex);
        startnextrequest(stream, stream->priorityhigh);
    } else {
        restartstream(stream, stream->priorityhigh - 1);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", startnextrequest__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Moves to the next request unless the current one is still active (1); with none left the stream goes idle
// (state 0). The new request becomes active (2). A request with Unknown10 set restarts the stream at offset 0. Any
// other request starts at its offset; the stream restarts at once if its file is already open, and otherwise
// opens it (or closes the old file first).
void startnextrequest(STREAMHEADERtag* stream, int priority)
{
    REQUESTSTRUCTtag* req = 0;
    REQUESTSTRUCTtag* cur;
    int done;

    MUTEX_lock(&stream->mutex);
    cur = stream->curreq;
    do {
        if (cur != 0) {
            done = 0;
            if (cur->active == 1) {
                break;
            }
            if (cur->nextreq != 0) {
                stream->curreq = cur->nextreq;
                break;
            }
        }
        done = 1;
    } while (0);
    if (done != 0) {
        stream->state = 0;
    } else {
        req = stream->curreq;
        req->Unknown120 = stream->datatail;
        req->active = 2;
    }
    MUTEX_unlock(&stream->mutex);
    if (done != 0) {
        return;
    }
    stream->dataend = stream->datatail;
    if (req->Unknown10 == 1) {
        stream->foffset = 0;
    } else {
        stream->foffset = req->Unknown118;
        if (strcmp(req->Unknown14, stream->fname) != 0) {
            strcpy(stream->fname, req->Unknown14);
            if (stream->fhandle == 0) {
                stream->fop = FILESYS_open(stream->fname, 1, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, opencallback);
                }
            } else {
                stream->fop = FILESYS_close(stream->fhandle, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, closecallback);
                }
            }
            return;
        }
    }
    restartstream(stream, priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", restartstream__FP15STREAMHEADERtagi);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_overhead);
#ifdef SKIP_ASM
// Bytes a stream needs besides its buffer: the header, its requests, filters and taps, and 0x40 of alignment.
int STREAM_overhead(int requests, int filters, int taps)
{
    return sizeof(STREAMHEADERtag) + requests * sizeof(REQUESTSTRUCTtag) + filters * sizeof(FILTERSTRUCTtag)
         + taps * sizeof(TAPSTRUCTtag) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_create);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setfilter);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_destroy);
#ifdef SKIP_ASM
// Kills the stream, waits for its read to stop (state 1), then frees it and closes its file.
void STREAM_destroy(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;

    if (validatehandle(handle, &stream, &tap) == 0) {
        STREAM_kill(handle);
        while (stream->state == 1) {
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            }
            THREAD_yield(0);
        }
        stream->id = 0;
        MUTEX_destroy(&stream->mutex);
        if (stream->fhandle != 0) {
            FILESYS_closesync(stream->fhandle, 100);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setpriority);
#ifdef SKIP_ASM
void STREAM_setpriority(int handle, int low, int high)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->prioritylow = low;
    stream->priorityhigh = high;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedylevel);
#ifdef SKIP_ASM
// Sets the buffer usage below which the stream reads greedily, and switches the greedy state when the
// current usage is on the other side of the new level.
void STREAM_setgreedylevel(int handle, int level)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int old;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    old = stream->greedylevel;
    stream->greedylevel = level;
    if ((stream->bufferusage < old) != (stream->bufferusage < level)) {
        STREAM_setgreedystate(handle, stream->bufferusage < level);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedystate);
#ifdef SKIP_ASM
void STREAM_setgreedystate(int handle, int greedy)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->greedystate = greedy;
    if (greedy != 0 && stream->state == 1) {
        FILESYS_priorityop(stream->fop, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_taphandle);
#ifdef SKIP_ASM
// The handle of the stream's tap number `tapnum` (1-based); 0 when there is no such tap.
// 85.0%: same behaviour; the original branches over the "no such tap" return (docs/problematic_functions.md).
int STREAM_taphandle(int handle, int tapnum)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) == 0 && tapnum > 0) {
        return stream->taps < tapnum ? 0 : (int)&stream->tap[tapnum - 1];
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", func_003E0C58);
#ifdef SKIP_ASM
int func_003E0C58(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->tapnum;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuefile);
#ifdef SKIP_ASM
// Queues a file on the stream and starts the stream if it was idle; returns the request's id (0 on failure).
int STREAM_queuefile(int handle, const char* fileName, int offset, int id)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    req = getfreerequest(stream);
    if (req == 0) {
        return 0;
    }
    req->Unknown10 = 0;
    strncpy(req->Unknown14, fileName, 0xFF);
    req->Unknown118 = offset;
    req->Unknown11C = id;
    queuerequest(stream, req);
    MUTEX_lock(&stream->mutex);
    state = stream->state;
    if (state == 0) {
        stream->state = 1;
    }
    MUTEX_unlock(&stream->mutex);
    if (state == 0) {
        if (stream->greedystate != 0) {
            startnextrequest(stream, stream->priorityhigh);
        } else {
            startnextrequest(stream, stream->prioritylow);
        }
    }
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuemem);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_cancelrequest);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_kill);

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_get);
#ifdef SKIP_ASM
// Takes the tap's next chunk: its size loses the tap number in the top byte, the tap's gettable count drops by it,
// and the tap moves on to the next chunk tagged with its number (wrapping at the end-of-buffer marker, type -1).
unsigned char* STREAM_get(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* chunk;
    STREAMCHUNKHDR* next;
    int size;
    int left;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tap->gettable == 0) {
        return 0;
    }
    chunk = (STREAMCHUNKHDR*)tap->getptr;
    size = chunk->size & 0xFFFFFF;
    chunk->size = size;
    MUTEX_lock(&stream->mutex);
    left = tap->gettable - size;
    tap->gettable = left;
    MUTEX_unlock(&stream->mutex);
    if (left > 0) {
        next = (STREAMCHUNKHDR*)((char*)chunk + size);
        while ((next->size & 0xFF000000) != (tap->tapnum << 24)) {
            if (next->type == -1) {
                next = (STREAMCHUNKHDR*)stream->bufferstart;
            } else {
                size = next->size & 0xFFFFFF;
                next = (STREAMCHUNKHDR*)((char*)next + size);
            }
        }
        tap->getptr = (char*)next;
    }
    return (unsigned char*)chunk;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_release);
#ifdef SKIP_ASM
// Hands a chunk taken with STREAM_get back to the stream: marks it free (type -2) and takes its size off the buffer
// usage. A stream that stopped on a full buffer (state 2) starts reading again.
void STREAM_release(int handle, void* chunk)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* hdr = (STREAMCHUNKHDR*)chunk;
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    if ((char*)hdr < stream->bufferstart || stream->bufferend - 8 < (char*)hdr) {
        return;
    }
    if (hdr->type == -2) {
        return;
    }
    hdr->type = -2;
    decbufferusage(stream, hdr->size);
    MUTEX_lock(&stream->mutex);
    state = stream->state;
    if (state == 2) {
        stream->state = 1;
    }
    MUTEX_unlock(&stream->mutex);
    if (state == 2) {
        if (stream->greedystate != 0) {
            restartstream(stream, stream->priorityhigh);
        } else {
            restartstream(stream, stream->prioritylow);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_gettable);
#ifdef SKIP_ASM
int STREAM_gettable(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->gettable;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_state);
#ifdef SKIP_ASM
int STREAM_state(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->state;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_isendofstream);
#ifdef SKIP_ASM
int STREAM_isendofstream(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int result;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    result = 0;
    if (stream->state == 0) {
        result = tap->gettable == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_buffersize);
#ifdef SKIP_ASM
int STREAM_buffersize(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferend - stream->actualbufferstart;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", func_003E15B8);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Returns how much of the buffer is in use.
int func_003E15B8(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferusage;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", func_003E15E8);

INCLUDE_ASM("realcore/file/cmn/stream", func_003E16B0);
