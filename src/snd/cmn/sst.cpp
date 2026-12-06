#include "common.h"
#include "snd.h"

// The stream count and the stream table (unnamed globals; declared without a size so they're reached by address).
extern unsigned char D_0050A92E[];
extern tUnknownSndStream* D_0050A0A0[];

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_startstream);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_calcdatarate);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_destroyall);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
tUnknownSndStream* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= D_0050A92E[0] || handle < 0) {
        return 0;
    }
    return D_0050A0A0[handle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_releasecallback);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_framescallback);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseheader);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsechunk);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_isheld);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_service);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_numcreated);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_create);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_queue);

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_create);

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_destroy);

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_queuefile);
#ifdef SKIP_ASM
int SNDSTRM_queuefile(int handle, int priority, const char* name, int offset)
{
    return SNDSTRMI_queue(handle, priority, name, offset, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_purge);
