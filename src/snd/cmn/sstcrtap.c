#include "common.h"

INCLUDE_ASM("snd/cmn/sstcrtap", SNDSTRM_createtap);
#ifdef SKIP_ASM
/* From src/snd/cmn/sst (include/snd.h is C++ only, so declared here; opts is a SNDPLAYOPTS). */
int SNDSTRMI_create(void* opts, int requests, int priority, void* buffer, int size, int tap, int isTap);

/* Creates a tap stream: SNDSTRM_create passes 0 for both of the last two arguments. */
int SNDSTRM_createtap(int tap, void* opts, int requests, int priority, void* buffer, int size) {
    return SNDSTRMI_create(opts, requests, priority, buffer, size, tap, 1);
}
#endif
