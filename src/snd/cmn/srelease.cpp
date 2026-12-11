#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/srelease", SNDrelease);
#ifdef SKIP_ASM
// Releases a sound: moves each of its voices into the release part of its volume envelope (a voice with no release
// segment is stopped). Returns the voice found, negative when the sound is gone. (devvy SNDrelease)
int SNDrelease(int handle)
{
    int key;
    int voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        SNDGLOBALSTATE* globals;
        key = -1;
        globals = &sndgs;
        while (iSNDpatchkey(voice, &key) != 0) {
            CHANPUB* channel = &globals->chan[key];
            signed char next = channel->releaseenvelope;
            if (next < 0) {
                SNDPLATFORM_stop(key);
            } else if (channel->curenvelope < next) {
                int duration;
                channel->curenvelope = (unsigned char)channel->releaseenvelope;
                duration = channel->paenvelope[next].duration;
                channel->envduration = duration;
                channel->envpertick = ((channel->paenvelope[next].targetvol << 16) - channel->envvol) / duration;
            }
        }
    }
    return voice;
}
#endif
