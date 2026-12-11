#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4F10", PATHI_serviceproject);
#ifdef SKIP_ASM
// A path voice (only what the service loop uses is named).
typedef struct {
    char Unknown00[3];
    unsigned char Skip;           // set for a voice that is not serviced
    char Unknown04[0xD - 0x4];
    signed char VolumeRamp;       // negative when idle
    signed char Unknown0E;        // set to -1 when the monitor reports volume 0
    char Unknown0F[0x15 - 0xF];
    signed char SendRamp;
    char Unknown16[0x1D - 0x16];
    signed char DryRamp;
    char Unknown1E[0x24 - 0x1E];
    int LookAhead;
    char Unknown28[0x2F - 0x28];
    unsigned char Stream;
    int Unknown30;
    char Unknown34[2];
    short Unknown36;
    char Unknown38[0x48 - 0x38];
    unsigned int EndTime;
    unsigned int HoldTime;
    char Unknown50[4];
    int Sound;
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0xC];
    unsigned int StepA;
    unsigned int StepB;
    char Unknown14[0x58 - 0x14];
    tUnknownPathVoice* Voices[24];
} tUnknownPathPlayer;

extern unsigned char servicetype; // the pass kind
extern tUnknownPathPlayer* pfstate; // the selected path player
extern unsigned int milliseconds; // the path tick

int PATHI_serviceeventqueue(void);                       // services the pending events
void PATHI_setfadevolume(tUnknownPathVoice* voice);  // steps the volume ramp
void PATHI_setsfxfadevolume(tUnknownPathVoice* voice);  // steps the send ramp
void PATHI_setdrylevelfadevolume(tUnknownPathVoice* voice);  // steps the dry ramp
void pathxSND_releasehold(int sound, int value);      // releases the hold
int PATHI_getplayerstatus__Fi(int sound);              // is the monitor streaming
int PATHI_queuedrequests(tUnknownPathVoice* voice);   // the amount queued
int PATHI_getplayervolume__Fi(int sound);              // the monitor's volume
void PATHI_seeknextnode(int index);                 // advances a voice

// Services the selected player's voices: ramps their volumes, releases holds and advances the voices that have run
// out (PATHI_serviceVoices in DevvyDont's decomp; name kept func_). The 'B' pass takes the second step size and
// skips the events.
void PATHI_serviceproject(void)
{
    int isB = servicetype == 'B';
    unsigned int step;
    unsigned int i;
    tUnknownPathVoice* voice;
    unsigned int end;
    int ok;
    int queued;
    int skip;

    if (isB) {
        step = pfstate->StepB;
    } else {
        step = pfstate->StepA;
    }
    if (!isB) {
        PATHI_serviceeventqueue();
    }
    for (i = 0; i < 24; i++) {
        voice = pfstate->Voices[i];
        if (voice == 0 || voice->Skip != 0) {
            continue;
        }
        ok = 0;
        end = milliseconds + voice->LookAhead;
        if (voice->Unknown36 >= 0) {
            ok = voice->Unknown30 != 0;
        }
        if (ok) {
            if (voice->VolumeRamp >= 0) {
                PATHI_setfadevolume(voice);
            }
            if (voice->SendRamp >= 0) {
                PATHI_setsfxfadevolume(voice);
            }
            if (voice->DryRamp >= 0) {
                PATHI_setdrylevelfadevolume(voice);
            }
        }
        if ((voice->Stream != 0) != isB || !ok) {
            continue;
        }
        if (voice->HoldTime != 0) {
            if (milliseconds + (step >> 1) >= voice->HoldTime) {
                pathxSND_releasehold(voice->Sound, 0);
                voice->HoldTime = 0;
            }
        } else if (PATHI_getplayerstatus__Fi(voice->Sound) != 0) {
            queued = PATHI_queuedrequests(voice);
            if (voice->EndTime != 0) {
                end += step;
                skip = end < voice->EndTime;
            } else {
                skip = voice->LookAhead < queued;
            }
            if (!skip) {
                if (voice->Unknown0E == 0 && PATHI_getplayervolume__Fi(voice->Sound) == 0) {
                    voice->Unknown0E = -1;
                }
                PATHI_seeknextnode(i);
            }
        }
    }
    while (!isB && PATHI_serviceeventqueue() != 0) {
    }
}
#endif
