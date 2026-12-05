#include "common.h"
#include "snd.h"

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
    if (D_0050A120.ssi[index].seqhandle != handle) {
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
    seq = &D_0050A120.ssi[index];
    if (seq->status != 0) {
        for (int i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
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
