#include "common.h"
#include "snd.h"

// The stream count and the stream table (unnamed globals; declared without a size so they're reached by address).
extern unsigned char D_0050A92E[];
extern tUnknownSndStream* D_0050A0A0[];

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

INCLUDE_ASM("snd/cmn/sst", func_003B6A70);

INCLUDE_ASM("snd/cmn/sst", func_003B6AD8);

INCLUDE_ASM("snd/cmn/sst", func_003B6B10);

INCLUDE_ASM("snd/cmn/sst", func_003B6BD0);

INCLUDE_ASM("snd/cmn/sst", func_003B6EA8);

INCLUDE_ASM("snd/cmn/sst", func_003B7080);

INCLUDE_ASM("snd/cmn/sst", func_003B70F8);

INCLUDE_ASM("snd/cmn/sst", func_003B71D8);

INCLUDE_ASM("snd/cmn/sst", func_003B7410);

INCLUDE_ASM("snd/cmn/sst", func_003B7450);

INCLUDE_ASM("snd/cmn/sst", func_003B76E8);

INCLUDE_ASM("snd/cmn/sst", func_003B7818);

INCLUDE_ASM("snd/cmn/sst", func_003B7838);

INCLUDE_ASM("snd/cmn/sst", func_003B78D8);
#ifdef SKIP_ASM
int func_003B78D8(int handle, int priority, const char* name, int offset)
{
    return func_003B76E8(handle, priority, name, offset, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_purge);
