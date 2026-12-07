#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/ssthold", SNDSTRM_modifyhold);
#ifdef SKIP_ASM
int SNDSTRM_modifyhold(int request, int arg)
{
    int result = -8;

    SNDSYS_entercritical();
    tUnknownSndRequest* ptr = SNDSTRMI_getrequestptr(request);
    if (ptr != 0) {
        ptr->Unknown20 = static_cast<short>(arg);
        result = 0;
    }
    SNDSYS_leavecritical();
    return result;
}
#endif
