#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAFD0", func_002AAFD0__10cStreamSysi);
#ifdef SKIP_ASM
// True while a stream request is in state 2.
bool cStreamSys::func_002AAFD0(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    return status.state == 2 && result >= 0;
}
#endif
