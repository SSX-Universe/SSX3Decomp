#include "common.h"

INCLUDE_ASM("snd/cmn/sstqreqi", SNDSTRM_queuerequestid);
#ifdef SKIP_ASM
/* From src/snd/cmn/sst (include/snd.h is C++ only, so declared here). */
int SNDSTRMI_queue(int handle, int priority, const char* name, int offset, int flags);

/* Queues a request by its id (flags 2) instead of by file name. */
int SNDSTRM_queuerequestid(int handle, int priority, int id) {
    return SNDSTRMI_queue(handle, priority, 0, id, 2);
}
#endif
