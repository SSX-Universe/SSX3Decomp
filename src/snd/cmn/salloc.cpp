#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_isreserved__Fii);
#ifdef SKIP_ASM
int SNDVOICEI_isreserved(int voice, int count)
{
    for (int i = 0; i < count; i++) {
        if (D_0050AC20[i] == voice) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_alloc__FiiPiii);
#ifdef SKIP_ASM
// Takes numchan channels out of [first, end): free ones first, longest free first, then the lowest priority
// ones. Returns the first channel and its new handle, or -9.
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end)
{
    int i;
    int found = 0;
    int result = -9;
    CHANPUB* chan;
    int voice;
    int best;
    unsigned int oldest;

    for (i = 0; i < numchan; i++) {
        D_0050AC20[i] = -1;
    }
    lasthandle += 0x100;
    if (lasthandle < 0) {
        lasthandle = 0;
    }
    for (i = 0; i < numchan; i++) {
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            chan = &D_0050A8E8.chan[voice];
            if (chan->status == 0 && !SNDVOICEI_isreserved(voice, found)) {
                if (chan->timestamp < oldest) {
                    oldest = chan->timestamp;
                    best = voice;
                }
            }
        }
        if (best >= 0) {
            D_0050AC20[found++] = best;
        }
    }
    for (i = found; i < numchan; i++) {
        int lowest = priority;
        if (!D_0050A8E8.sso.set.stealequalpriorityvoices) {
            lowest--;
        }
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            if (!SNDVOICEI_isreserved(voice, found)) {
                chan = &D_0050A8E8.chan[voice];
                if (chan->priority <= 100) {
                    if (chan->priority < lowest) {
                        lowest = chan->priority;
                        oldest = chan->timestamp;
                        best = voice;
                    } else if (chan->priority == lowest && chan->timestamp < oldest) {
                        oldest = chan->timestamp;
                        best = voice;
                    }
                }
            }
        }
        if (best >= 0) {
            D_0050AC20[found++] = best;
            if (found >= numchan) {
                break;
            }
        }
    }
    if (found == numchan) {
        int sorted;
        do {
            sorted = 1;
            for (i = 0; i < found - 1; i++) {
                if (D_0050AC20[i + 1] < D_0050AC20[i]) {
                    short temp = D_0050AC20[i];
                    D_0050AC20[i] = D_0050AC20[i + 1];
                    D_0050AC20[i + 1] = temp;
                    sorted = 0;
                }
            }
        } while (!sorted);
        *handle = lasthandle | D_0050AC20[0];
        result = D_0050AC20[0];
        for (i = 0; i < found; i++) {
            chan = &D_0050A8E8.chan[D_0050AC20[i]];
            int old = chan->handle;
            if (chan->status != 0) {
                if (old < 0) {
                    old = D_0050A8E8.chan[chan->masterchan].handle;
                }
                SNDstop(old);
            }
            chan->status = 1;
            chan->timestamp = D_0050A8E8.audiotick;
            chan->priority = priority;
        }
        D_0050A8E8.chan[D_0050AC20[0]].handle = *handle;
        D_0050A8E8.chan[D_0050AC20[0]].voices[0] = D_0050AC20[0];
        D_0050A8E8.chan[D_0050AC20[0]].masterchan = -1;
        for (i = 1; i < found; i++) {
            D_0050A8E8.chan[D_0050AC20[0]].voices[i] = D_0050AC20[i];
            D_0050A8E8.chan[D_0050AC20[i]].handle = -1;
            D_0050A8E8.chan[D_0050AC20[i]].masterchan = D_0050AC20[0];
        }
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_free__Fi);
#ifdef SKIP_ASM
static inline void freechannel(CHANPUB* chan)
{
    chan->status = 0;
    chan->patchkey = 0;
    chan->ismaster = 0;
    chan->timestamp = D_0050A8E8.audiotick;
}

// Frees a channel. The channels of a multi-key patch share a patchkey: the master one is kept (status 2)
// until the others have gone.
void SNDVOICEI_free(int voice)
{
    CHANPUB* chan = &D_0050A8E8.chan[voice];
    int patchkey = chan->patchkey;
    int count = 0;
    int master = -1;

    if (patchkey != 0) {
        for (int i = 0; i < D_0050A8E8.Unknown17E; i++) {
            CHANPUB* other = &D_0050A8E8.chan[i];
            if (other->patchkey == patchkey && other->handle >= 0 && other->status != 0) {
                count++;
                if (other->ismaster) {
                    master = i;
                }
            }
        }
        chan = &D_0050A8E8.chan[voice];
        if (count == 1) {
            freechannel(chan);
        } else if (D_0050A8E8.chan[master].status == 2 && voice != master && count == 2) {
            freechannel(chan);
            D_0050A8E8.chan[master].status = 0;
            D_0050A8E8.chan[master].patchkey = 0;
            D_0050A8E8.chan[master].ismaster = 0;
            D_0050A8E8.chan[master].timestamp = D_0050A8E8.audiotick;
        } else if (D_0050A8E8.chan[master].status == 1 && voice == master) {
            D_0050A8E8.chan[master].status = 2;
        } else {
            freechannel(chan);
        }
    } else {
        freechannel(chan);
    }
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_get__Fi);
#ifdef SKIP_ASM
// The channel playing a handle (its low byte), or -8 when the handle is invalid or the channel has moved on.
int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= D_0050A8E8.Unknown17E) {
        return -8;
    }
    CHANPUB* chan = &D_0050A8E8.chan[voice];
    if (chan->status == 0 || chan->handle != handle) {
        voice = -8;
    }
    return voice;
}
#endif
