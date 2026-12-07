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

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiupdatefade__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiseqover__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteon__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteoff__Fiii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsecontrol__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsepitchbend__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiprocesstick__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiserver__Fv);

INCLUDE_ASM("snd/cmn/smidi", SNDmidiinit);

INCLUDE_ASM("snd/cmn/smidi", SNDmidirestore);
#ifdef SKIP_ASM
int SNDmidirestore()
{
    SNDSYS_entercritical();
    SNDmidistopall();
    SNDSYS_remove100hzclient(SNDI_midiserver);
    D_0050A8E8.Unknown1E8 = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidistopall);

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
