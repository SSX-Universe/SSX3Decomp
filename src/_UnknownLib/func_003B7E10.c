#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B7E10", SNDSTRM_queuemem);
#ifdef SKIP_ASM
/* From src/snd/cmn/sst (include/snd.h is C++ only, so declared here). */
int SNDSTRMI_queue(int handle, int priority, const char* name, int offset, int flags);

/* Queues a sound already in memory (flags 1), starting offset bytes into it. */
int SNDSTRM_queuemem(int handle, int priority, const char* mem, int offset) {
    return SNDSTRMI_queue(handle, priority, mem + offset, 0, 1);
}
#endif
