#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_findfreekey__Fv);
#ifdef SKIP_ASM
// A nonzero patch key no playing channel has.
int SNDBANKI_findfreekey()
{
again:
    freekey++;
    if (freekey == 0) {
        freekey++;
    }
    for (int i = 0; i < D_0050A8E8.Unknown17E; i++) {
        CHANPUB* chan = &D_0050A8E8.chan[i];
        if (chan->status != 0 && chan->patchkey == freekey) {
            goto again;
        }
    }
    return freekey;
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playtimbre__FiiPvP11SNDPLAYOPTSP15SNDIPATCHHEADERiii);

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS);
#ifdef SKIP_ASM
// Plays every timbre of a patch that takes the key and velocity. The ones still playing share a patch key,
// the last being the master. Returns the last handle, or a negative error.
int SNDBANKI_playpatch(void* bank, TAGGEDPATCH* patch, int a, int b, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER header;
    int handles[12];
    int count = 0;
    CHANPUB* chan = 0;
    int result = -9;
    int randomized = 0;
    int detune = 0;
    int i;
    int more;
    int voice;

    if (patch == 0) {
        return -8;
    }
    if (bank == 0) {
        bank = patch;
    }
    patch++; // from here on the cursor over the timbres
    int keynum = options->keynum;
    int velocity = options->velocity;
    int patchkey = SNDBANKI_findfreekey();
    do {
        more = SNDI_parsetimbre(reinterpret_cast<void**>(&patch), &header);
        if (!randomized) {
            if (header.masterranddetune != 0) {
                detune = randrange(header.masterranddetune);
            }
            randomized = 1;
        }
        if (velocity >= header.velmin && velocity <= header.velmax && keynum >= header.keymin &&
            keynum <= header.keymax) {
            result = SNDBANKI_playtimbre(a, b, bank, options, &header, keynum, velocity, detune);
            if (result < 0) {
                goto stop;
            }
            handles[count++] = result;
            SNDBANKI_userdatacallback(&header, 1);
        }
    } while (more);
    {
        int played = count;
        count = 0;
        for (i = 0; i < played; i++) {
            if (!SNDover(handles[i])) {
                handles[count++] = handles[i];
            }
        }
    }
    if (count == 0) {
        goto stop;
    }
    if (count == 1) {
        voice = SNDVOICEI_get(handles[0]);
        if (voice >= 0) {
            chan = &D_0050A8E8.chan[voice];
            chan->patchkey = 0;
            chan->ismaster = 0;
        }
    } else {
        for (i = 0; i < count; i++) {
            voice = SNDVOICEI_get(handles[i]);
            if (voice >= 0) {
                chan = &D_0050A8E8.chan[voice];
                chan->patchkey = patchkey;
                chan->ismaster = 0;
            }
        }
        chan->ismaster = 1;
    }
    return result;
stop:
    for (i = 0; i < count; i++) {
        SNDstop(handles[i]);
    }
    return result;
}
#endif
