#include "common.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/getfreerequest", getfreerequest__FP15STREAMHEADERtag);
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
