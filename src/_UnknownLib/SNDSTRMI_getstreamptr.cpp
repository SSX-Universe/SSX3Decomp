#include "common.h"
#include "snd.h"

// The stream count and the stream table (unnamed globals; declared without a size so they're reached by address).
extern unsigned char D_0050A92E[];
extern tUnknownSndStream* D_0050A0A0[];

INCLUDE_ASM("_UnknownLib/SNDSTRMI_getstreamptr", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
tUnknownSndStream* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= D_0050A92E[0] || handle < 0) {
        return 0;
    }
    return D_0050A0A0[handle];
}
#endif
