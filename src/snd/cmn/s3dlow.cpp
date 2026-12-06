#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/s3dlow", SND3dpos);
#ifdef SKIP_ASM
// Moves a playing sound: every channel of its voice gets the azimuth (added to the channel builtinazimuth) and
// the elevation (clamped to -0x4000..0x3FFF). Returns the voice, or negative once the sound has finished.
int SND3dpos(int handle, int azimuth, int elevation)
{
    int voice;
    int chan;

    if (elevation > 0x3FFF) {
        elevation = 0x3FFF;
    } else if (elevation < -0x4000) {
        elevation = -0x4000;
    }
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        chan = -1;
        while (iSNDpatchkey(voice, &chan)) {
            CHANPUB* c = &D_0050A8E8.chan[chan];

            c->elevation = elevation;
            c->azimuth = c->builtinazimuth + azimuth;
            SNDPLATFORM_set3dpos(chan);
        }
    }
    return voice;
}
#endif
