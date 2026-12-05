#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smidplay", SNDMIDI_play);
#ifdef SKIP_ASM
// Starts a MIDI sequence in a free slot; returns its handle, or -9 when every slot is busy. bank is the address
// of the song data, which may start with an 8-byte "MD" header or a 4-byte "MIDx" one.
int SNDMIDI_play(SNDPLAYOPTS* opts, int bank, int patch, int unknown)
{
    unsigned char* data = (unsigned char*)bank;
    int result = -9;
    int i;

    if (*(short*)data == 0x444D) {
        data += 8;
    } else if (*(int*)data == 0x7844494D) {
        data += 4;
    }
    D_0050A120.lasthandle += 0x20;
    if (D_0050A120.lasthandle < 0) {
        D_0050A120.lasthandle = 0;
    }
    for (i = 0; i < 16; i++) {
        SNDSEQINSTANCE* seq = &D_0050A120.ssi[i];
        if (seq->seqhandle < 0) {
            seq->miditick = 0;
            seq->servertick = 0;
            seq->tempo = (opts->tempomult * 100) >> 12;
            seq->seqhandle = D_0050A120.lasthandle | i;
            seq->psongpos = data;
            seq->bhandle = patch;
            seq->drumbhandle = unknown;
            seq->numrepeats = 0xFF;
            seq->nextevent = 1;
            seq->fadepertick = 0;
            seq->prepeatpos = 0;
            seq->progvol = opts->vol << 16;
            seq->status = 3;
            seq->azimuth = opts->azimuth;
            seq->pitchmult = opts->pitchmult;
            for (int j = 0; j < 16; j++) {
                SNDMIDICHAN* smc = &seq->smc[j];
                smc->azimuth10 = 0;
                smc->vol = 127;
                smc->bend = 64;
                smc->patch = -1;
            }
            result = seq->seqhandle;
            break;
        }
    }
    return result;
}
#endif
