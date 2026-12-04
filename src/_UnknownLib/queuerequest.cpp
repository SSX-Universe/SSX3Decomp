#include "common.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/queuerequest", queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// 96.57%: same behaviour, the three list-head stores come out in a different order (docs/problematic_functions.md).
// Appends a request to the stream's request list.
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    req->nextreq = 0;
    req->active = 1;
    MUTEX_lock(&stream->mutex);
    if (stream->lastreq == 0) {
        req->prevreq = 0;
        stream->lastreq = req;
        stream->firstreq = req;
        stream->curreq = req;
    } else {
        req->prevreq = stream->lastreq;
        stream->lastreq->nextreq = req;
        stream->lastreq = req;
    }
    MUTEX_unlock(&stream->mutex);
}
#endif
