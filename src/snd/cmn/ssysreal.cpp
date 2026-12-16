#include "common.h"
#include "snd.h"
#include "synctask.h"
#include "realexit.h"

int systaskadded = 0;

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_systemtask__Fii);
#ifdef SKIP_ASM
// The task SNDSYS_vectortoreal gives SYNCTASK_add: runs the sound system's server clients.
int SNDREAL_systemtask(int, int)
{
    SNDSYS_service();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_abortmsg__FPc);
#ifdef SKIP_ASM
void SNDREAL_abortmsg(char*) {}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_vectortoreal);
#ifdef SKIP_ASM
int SNDSYS_vectortoreal()
{
    sndgs.sso.vec.abortmsg = SNDREAL_abortmsg;
    if (systaskadded == 0) {
        SYNCTASK_add(SNDREAL_systemtask, 0, 1);
        systaskadded = 1;
    }
    REAL_addexit(SNDREAL_exithandler);
    return 0;
}
#endif
