#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAF78", func_002AAF78__10cStreamSysi);
#ifdef SKIP_ASM
// True once a stream request is in state 3, or can't be queried.
bool cStreamSys::func_002AAF78(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    bool done = false;
    if (status.state == 3 || result < 0) {
        done = true;
    }
    return done;
}
#endif
