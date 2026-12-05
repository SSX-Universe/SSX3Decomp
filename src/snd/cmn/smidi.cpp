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

INCLUDE_ASM("snd/cmn/smidi", SNDI_midigetseqindex__Fi);
#ifdef SKIP_ASM
int SNDI_midigetseqindex(int handle)
{
    int index;

    if (handle < 0) {
        return -8;
    }
    index = handle & 0x1F;
    if (index >= 16) {
        return -8;
    }
    if (D_0050A120[index].seqhandle != handle) {
        return -8;
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", func_003B8DE8);

INCLUDE_ASM("snd/cmn/smidi", func_003B8EE8);

INCLUDE_ASM("snd/cmn/smidi", func_003B8F78);

INCLUDE_ASM("snd/cmn/smidi", func_003B9140);

INCLUDE_ASM("snd/cmn/smidi", func_003B91E0);

INCLUDE_ASM("snd/cmn/smidi", func_003B93C8);

INCLUDE_ASM("snd/cmn/smidi", func_003B94B0);

INCLUDE_ASM("snd/cmn/smidi", func_003B96B8);

INCLUDE_ASM("snd/cmn/smidi", func_003B97D8);

INCLUDE_ASM("snd/cmn/smidi", func_003B9880);

INCLUDE_ASM("snd/cmn/smidi", func_003B98C0);

INCLUDE_ASM("snd/cmn/smidi", SNDseqstop);
#ifdef SKIP_ASM
int SNDseqstop(int handle)
{
    int index = SNDI_midigetseqindex(handle);
    SNDSEQINSTANCE* seq;

    if (index < 0) {
        return index;
    }
    seq = &D_0050A120[index];
    if (seq->status != 0) {
        for (int i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &((SNDMIDISTATE*)D_0050A120)->smp[i];
            if (partial->seqindex == index) {
                if (partial->shandle >= 0) {
                    SNDstop(partial->shandle);
                }
                partial->channel = -1;
                partial->key = 0;
                partial->velocity = 0;
                partial->shandle = -1;
            }
        }
        seq->seqhandle = -1;
        seq->status = 2;
        return 0;
    }
    return -1;
}
#endif
