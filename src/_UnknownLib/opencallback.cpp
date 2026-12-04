#include "common.h"
#include "filesys.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/opencallback", opencallback__FiiPv);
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
