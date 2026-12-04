#include "common.h"
#include "realfile.h"

INCLUDE_ASM("_UnknownLib/validatehandle", validatehandle__FiPP15STREAMHEADERtagPP12TAPSTRUCTtag);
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
