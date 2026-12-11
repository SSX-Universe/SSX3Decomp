#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C1298", SNDDRV_freeendedvoices);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0; // the key
    int Unknown4; // what is left
} tUnknownVoiceKey;

typedef struct {
    int Unknown0; // the key
    int Unknown4;
    int Unknown8;
    int UnknownC;
} tUnknownMixerVoice;

// The voice block the IOP writes back.
typedef struct {
    char Unknown000[0x20];
    tUnknownVoiceKey Unknown020[48];
    tUnknownMixerVoice Unknown1A0[1];
} tUnknownVoiceBlock;

// The sound driver state.
typedef struct {
    char Unknown000[0x83C];
    tUnknownVoiceKey Unknown83C[48];   // the copies of the voice keys
    tUnknownVoiceKey Unknown9BC[94];   // and of the mixer voice keys
    int UnknownCAC;
    tUnknownVoiceBlock* UnknownCB0;
} tUnknown0050AD00;

// A channel (0x8C bytes).
typedef struct {
    int Unknown00;
    short Unknown04[6];   // its voices
    char Unknown10[0x23 - 0x10];
    unsigned char Unknown23; // the number of voices
    char Unknown24[4];
    short Unknown28;      // the master channel; -1 when it is its own
    char Unknown2A[0x8C - 0x2A];
} tUnknownChannel;

typedef struct {
    char Unknown000[0x2F];
    unsigned char Unknown2F; // the number of mixer voices
    unsigned char Unknown30; // the number of SPU voices
    char Unknown31[0x49 - 0x31];
    unsigned char Unknown49; // the SPDIF mode
    char Unknown4A[0x1F0 - 0x4A];
    tUnknownChannel* Unknown1F0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 sndgs;
extern tUnknown0050AD00 SndDrvPs2;

void SNDVOICEI_free__Fi(int voice);

// Frees the driver voices whose sound has ended on the IOP (SNDDRV_getEndedVoices in the DevvyDont decomp; name kept
// func_).
void SNDDRV_freeendedvoices(void)
{
    int i;
    int j;
    int groupVoice;

    for (i = 0; i < sndgs.Unknown30; i++) {
        if (SndDrvPs2.UnknownCB0->Unknown020[i].Unknown0 != 0 && sndgs.Unknown1F0[i].Unknown28 == -1) {
            if (SndDrvPs2.Unknown83C[i].Unknown0 != SndDrvPs2.UnknownCB0->Unknown020[i].Unknown0) {
                SndDrvPs2.Unknown83C[i].Unknown4 = SndDrvPs2.UnknownCB0->Unknown020[i].Unknown0 & 0x7FFFFF;
            }
            if (SndDrvPs2.Unknown83C[i].Unknown4 == 0) {
                for (j = 0; j < sndgs.Unknown1F0[i].Unknown23; j++) {
                    groupVoice = sndgs.Unknown1F0[i].Unknown04[j];
                    SndDrvPs2.UnknownCB0->Unknown020[groupVoice].Unknown0 = 0;
                    SNDVOICEI_free__Fi(groupVoice);
                    if (sndgs.Unknown49 == 2) {
                        SndDrvPs2.UnknownCB0->Unknown020[groupVoice + 0x18].Unknown0 = 0;
                    }
                }
            }
        }
    }
    for (i = 0; i < sndgs.Unknown2F; i++) {
        if (SndDrvPs2.UnknownCB0->Unknown1A0[i].Unknown0 != 0 && sndgs.Unknown1F0[i + sndgs.Unknown30].Unknown28 == -1) {
            if (SndDrvPs2.Unknown9BC[i].Unknown0 != SndDrvPs2.UnknownCB0->Unknown1A0[i].Unknown0) {
                SndDrvPs2.Unknown9BC[i].Unknown4 = 0;
            }
            if (SndDrvPs2.Unknown9BC[i].Unknown4 == -1) {
                for (j = 0; j < sndgs.Unknown1F0[i + sndgs.Unknown30].Unknown23; j++) {
                    groupVoice = sndgs.Unknown1F0[i + sndgs.Unknown30].Unknown04[j];
                    SndDrvPs2.UnknownCB0->Unknown1A0[groupVoice - sndgs.Unknown30].Unknown0 = 0;
                    SNDVOICEI_free__Fi(groupVoice);
                }
            }
        }
    }
}
#endif
