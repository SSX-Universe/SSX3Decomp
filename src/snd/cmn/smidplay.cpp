#include "common.h"
#include "snd.h"

// A note a sequence is playing on a bank voice (PSP type and field names). Size 0x8.
struct SNDMIDIPARTIAL {
    /* 0x0 */ int shandle;          // the bank sound's handle, negative when free
    /* 0x4 */ signed char seqindex; // the sequence slot playing it
    /* 0x5 */ signed char channel;
    /* 0x6 */ signed char key;
    /* 0x7 */ signed char velocity;
};

// The MIDI player's state (PSP type and field names; size 0x7C4). D_0050A120 is its ssi array.
// Local view, as in smidptch.cpp, until these move into snd.h with D_0050A120 retyped.
struct SNDMIDISTATE {
    /* 0x000 */ SNDSEQINSTANCE ssi[16];
    /* 0x700 */ SNDMIDIPARTIAL smp[24];
    /* 0x7C0 */ int lasthandle;
};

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
    ((SNDMIDISTATE*)D_0050A120)->lasthandle += 0x20;
    if (((SNDMIDISTATE*)D_0050A120)->lasthandle < 0) {
        ((SNDMIDISTATE*)D_0050A120)->lasthandle = 0;
    }
    for (i = 0; i < 16; i++) {
        SNDSEQINSTANCE* seq = &D_0050A120[i];
        if (seq->seqhandle < 0) {
            seq->miditick = 0;
            seq->servertick = 0;
            seq->tempo = (opts->tempomult * 100) >> 12;
            seq->seqhandle = ((SNDMIDISTATE*)D_0050A120)->lasthandle | i;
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
