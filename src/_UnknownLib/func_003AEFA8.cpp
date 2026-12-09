#include "common.h"
#include "snd.h"

// The movie player's audio stream handle holder (no source name); only the handle at 0xC is known here.
struct tUnknownMovieSnd {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // the stream
};

INCLUDE_ASM("_UnknownLib/func_003AEFA8", func_003AEFA8__FP16tUnknownMovieSnd);
#ifdef SKIP_ASM
// Unnamed: whether the stream's current request has no time left to play (0 if the status can't be read).
int func_003AEFA8(tUnknownMovieSnd* snd)
{
    SNDREQUESTSTATUS request;
    tUnknownStreamStatus status;

    SNDSYS_entercritical();
    if (SNDSTRM_status(snd->Unknown0C, &status) >= 0 && SNDSTRM_requeststatus(status.CurrentRequest, &request) >= 0) {
        SNDSYS_leavecritical();
        return request.timetoend == 0;
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
