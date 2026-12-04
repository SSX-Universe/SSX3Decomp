#include "common.h"
#include "filesys.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/closecallback", closecallback__FiiPv);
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
