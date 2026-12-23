#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle__Fi);
#ifdef SKIP_ASM
/* Returns the packet player slot whose voice is the given one (name from the PSP map), -1 if none. */
int SNDPKTPLAYI_voicetopackethandle(int key)
{
    int i;
    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        SNDPACKETCHAN* chan = sndpps.ppc[i];
        if (chan != 0 && SNDVOICEI_get(chan->shandle) == key) {
            return i;
        }
    }
    return -1;
}
#endif
