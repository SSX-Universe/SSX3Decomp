#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C27E0", SNDPLATFORM_setfxlevel__Fii);
#ifdef SKIP_ASM
// The per-voice effect send levels in the voice table (SNDVOICETABLE's Unknown1A0 entries, from 0x1AC).
typedef struct {
    char Unknown000[0x1AC];
    char v[1][16];
} tVoiceLevels;

/* Applies the level SNDI_calcfxlevel worked out for an fx bus to each of the channels voices. SPU voices (rendermode
   8) only have the send switched on or off in the voice mask (the second cores copy too when outputspdifmode is 2);
   rendermode 0x100 voices get a byte level (finalvol * level scaled to 127) in the voice table; the rest go to the
   mixer as a 0 to 1 level. */
int SNDPLATFORM_setfxlevel(int key, int bus)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & 8) {
        for (i = 0; i < chan->numchan; i++) {
            if (chan->Unknown62[0] != 0) {
                *(unsigned long*)SndDrvPs2.Unknown0CB0 |= 1UL << chan->voices[i];
            } else {
                *(unsigned long*)SndDrvPs2.Unknown0CB0 &= ~(1UL << chan->voices[i]);
            }
            if (sndgs.sso.set.outputspdifmode == 2) {
                if (chan->Unknown62[0] != 0) {
                    *(unsigned long*)SndDrvPs2.Unknown0CB0 |= 1UL << (chan->voices[i] + 24);
                } else {
                    *(unsigned long*)SndDrvPs2.Unknown0CB0 &= ~(1UL << (chan->voices[i] + 24));
                }
            }
        }
    } else if (chan->rendermode & 0x100) {
        int level = (int)(chan->finalvol * chan->Unknown62[bus] * (127.0f / 32767.0f));
        for (i = 0; i < chan->numchan; i++) {
            ((tVoiceLevels*)SndDrvPs2.Unknown0CB0)->v[chan->voices[i] - sndgs.sso.set.voicesspu][bus] = level;
        }
    } else {
        float level = chan->finalvol * chan->Unknown62[bus] / 32767.0f;
        for (i = 0; i < chan->numchan; i++) {
            MIX_setfxsendlevel(chan->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), bus, level);
        }
    }
    return 0;
}
#endif
