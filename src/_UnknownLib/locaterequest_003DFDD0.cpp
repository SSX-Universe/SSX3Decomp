#include "common.h"
#include "filesys.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/locaterequest_003DFDD0", locaterequest__FP15STREAMHEADERtagi);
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
