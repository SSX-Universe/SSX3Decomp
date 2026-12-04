#include "common.h"
#include "filesys.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/freerequest", freerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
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
