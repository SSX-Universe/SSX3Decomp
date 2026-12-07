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
#ifdef SKIP_ASM
int SNDI_midiseqover(int seqindex)
{
    int over = 1;

    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
        if (partial->seqindex == seqindex && partial->shandle >= 0 && SNDVOICEI_get(partial->shandle) >= 0) {
            over = 0;
            break;
        }
    }
    return over;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteon__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteoff__Fiii);
#ifdef SKIP_ASM
void SNDI_midiparsenoteoff(int seqindex, int channel, int key)
{
    SNDSEQINSTANCE* seq = &D_0050A120.ssi[seqindex];

    seq->psongpos++;
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
        if (partial->seqindex == seqindex && partial->channel == channel && partial->key == key &&
            partial->velocity >= 0) {
            func_003C7138(partial->shandle);
            partial->velocity = -1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsecontrol__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
void SNDI_midiparsecontrol(int seqindex, SNDMIDICHAN* smc, int channel, int control)
{
    SNDSEQINSTANCE* seq = &D_0050A120.ssi[seqindex];
    int i;

    if (control == 20) {
        seq->prepeatpos = ++seq->psongpos;
    } else if (control == 30) {
        if (seq->numrepeats >= 127) {
            seq->numrepeats = *seq->psongpos;
        }
        if (seq->numrepeats != 0) {
            seq->numrepeats--;
            seq->psongpos = seq->prepeatpos;
        } else {
            seq->psongpos++;
        }
    } else if (control == 7) {
        smc->vol = *seq->psongpos++;
        for (i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
            if (partial->seqindex == seqindex && partial->channel == channel) {
                SNDvol(partial->shandle, smc->vol * (seq->progvol >> 16) >> 7);
            }
        }
    } else if (control == 10) {
        smc->azimuth10 = SNDI_pantoazimuth(*seq->psongpos++) >> 6;
        for (i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
            if (partial->seqindex == seqindex && partial->channel == channel) {
                SND3dpos(partial->shandle, ((smc->azimuth10 << 6) + seq->azimuth) & 0xFFFF, 0);
            }
        }
    } else {
        seq->psongpos++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsepitchbend__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
void SNDI_midiparsepitchbend(int seqindex, SNDMIDICHAN* smc, int channel, int lsb)
{
    SNDSEQINSTANCE* seq = &D_0050A120.ssi[seqindex];
    int msb = *seq->psongpos++;

    smc->bend = ((msb << 7) + lsb) / 128;
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
        if (partial->seqindex == seqindex && partial->channel == channel) {
            SNDpitchbend(partial->shandle, smc->bend);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiprocesstick__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiserver__Fv);
#ifdef SKIP_ASM
void SNDI_midiserver()
{
    for (int i = 0; i < 16; i++) {
        SNDSEQINSTANCE* seq = &D_0050A120.ssi[i];
        if (seq->status == 3) {
            if (seq->fadepertick != 0 && SNDI_midiupdatefade(i)) {
                continue;
            }
            unsigned int tick = seq->servertick * seq->tempo / 100;
            seq->servertick++;
            while (tick >= seq->miditick && seq->status == 3) {
                SNDI_midiprocesstick(i);
                seq->miditick++;
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidiinit);
#ifdef SKIP_ASM
int SNDmidiinit()
{
    SNDSYS_entercritical();
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &D_0050A120.smp[i];
        partial->channel = -1;
        partial->key = 0;
        partial->velocity = 0;
        partial->shandle = -1;
    }
    for (int j = 0; j < 16; j++) {
        SNDSEQINSTANCE* seq = &D_0050A120.ssi[j];
        seq->seqhandle = -1;
        seq->status = 0;
    }
    SNDSYS_add100hzclient(SNDI_midiserver);
    D_0050A8E8.midirestore = SNDmidirestore;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidirestore);
#ifdef SKIP_ASM
int SNDmidirestore()
{
    SNDSYS_entercritical();
    SNDmidistopall();
    SNDSYS_remove100hzclient(SNDI_midiserver);
    D_0050A8E8.midirestore = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidistopall);
#ifdef SKIP_ASM
int SNDmidistopall()
{
    SNDSYS_entercritical();
    for (int i = 0; i < 16; i++) {
        SNDseqstop(D_0050A120.ssi[i].seqhandle);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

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
