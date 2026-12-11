// descriptive file name. GoldenEye's and MoH's symbols.tsv (mitsevox/nflstreet2 references, GoldenEye line 29361,
// MoH line 21777) give SNDSTRM_queuemem, unmangled, an object of its own (gcc2_compiled. before and after it), next
// to SNDSTRM_queuerequestid (sstqreqi); its file name isn't in any table.
#include "common.h"

INCLUDE_ASM("snd/cmn/sstqueuemem", SNDSTRM_queuemem);
#ifdef SKIP_ASM
/* From src/snd/cmn/sst (include/snd.h is C++ only, so declared here). */
int SNDSTRMI_queue(int handle, int priority, const char* name, int offset, int flags);

/* Queues a sound already in memory (flags 1), starting offset bytes into it. */
int SNDSTRM_queuemem(int handle, int priority, const char* mem, int offset) {
    return SNDSTRMI_queue(handle, priority, mem + offset, 0, 1);
}
#endif
