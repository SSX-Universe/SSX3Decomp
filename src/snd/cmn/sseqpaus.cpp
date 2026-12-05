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
// Local until snd.h settles, as in smidptch.cpp; it belongs there next to SNDSEQINSTANCE.
struct SNDMIDISTATE {
    /* 0x000 */ SNDSEQINSTANCE ssi[16];
    /* 0x700 */ SNDMIDIPARTIAL smp[24];
    /* 0x7C0 */ int lasthandle;
};

INCLUDE_ASM("snd/cmn/sseqpaus", SNDseqpause);
#ifdef SKIP_ASM
int SNDseqpause(int handle)
{
    int result;
    int index;
    int i;
    SNDSEQINSTANCE* seq;
    SNDMIDIPARTIAL* partial;

    SNDSYS_entercritical();
    index = SNDI_midigetseqindex(handle);
    if (index < 0) {
        SNDSYS_leavecritical();
        return index;
    }
    seq = &D_0050A120[index];
    // 3 is playing, 5 is paused (SNDseqresume undoes this).
    if (seq->status == 3) {
        seq->status = 5;
        for (i = 0; i < 24; i++) {
            partial = &((SNDMIDISTATE*)D_0050A120)->smp[i];
            if (partial->seqindex == index && partial->shandle >= 0) {
                SNDstop(partial->shandle);
            }
        }
    }
    result = SNDseqstatus(handle);
    SNDSYS_leavecritical();
    return result;
}
#endif
