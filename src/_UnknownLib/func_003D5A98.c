#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5A98", PATHI_setfadevolume);
#ifdef SKIP_ASM
// A path voice (only what the volume ramp uses is named).
typedef struct {
    char Unknown00[8];
    unsigned int Start;       // the tick the ramp started
    signed char From;
    signed char Unknown0D;
    signed char To;
    char Unknown0F[0x34 - 0xF];
    signed char NodeVolume;
    char Unknown35[0x54 - 0x35];
    int Sound;
} tUnknownPathVoice;

// One ramp setting of a path player (8 bytes).
typedef struct {
    unsigned short Duration;
    unsigned short Unknown02;
    unsigned int Mode : 7;
    unsigned int Unknown04_hi : 25;
} tUnknownRampSetting;

typedef struct {
    char Unknown00[0x14];
    tUnknownRampSetting Ramp[1];
} tUnknownPathPlayer;

extern tUnknownPathPlayer* pfstate; // the selected path player
extern unsigned int milliseconds;        // the path tick
int pathxSND_setvolume(int sound, int volume); // sets a monitor's volume

// Steps a path voice's volume ramp (PATHI_stepVolumeRamp in DevvyDont's decomp; name kept func_): sets the volume
// along the curve, or the node volume once the ramp has run out.
void PATHI_setfadevolume(tUnknownPathVoice* voice)
{
    struct {
        unsigned mode : 7;
        int neg : 1;
        unsigned mid : 8;
        unsigned dur : 16;
    } rampSetting;
    float curve = -1.0f;
    float diff;
    float elapsed;
    float lowLevel;
    int pos;
    int none;
    unsigned sel;

    diff = (float)voice->To - (float)voice->From;
    rampSetting.dur = pfstate->Ramp[0].Duration;
    rampSetting.mode = pfstate->Ramp[0].Mode;
    pos = 1;
    if (diff < 0.0f) {
        pos = 0;
    }
    rampSetting.neg = pos;
    elapsed = (float)(unsigned)(milliseconds - voice->Start) / (float)rampSetting.dur;
    if (elapsed >= 1.0f) {
        pathxSND_setvolume(voice->Sound, voice->NodeVolume);
        none = -1;
        voice->From = none;
        sel = none;
        voice->Unknown0D = voice->To = sel;
        voice->Start = 0;
        voice->NodeVolume = sel;
        return;
    }
    if (rampSetting.neg) {
        elapsed = 1.0f - elapsed;
    }
    sel = rampSetting.mode;
    switch (sel) {
    case 1:
        curve = 1.0f - elapsed;
        break;
    case 2:
        curve = 1.0f - elapsed * elapsed;
        break;
    case 3:
        curve = 1.0f / elapsed / 25.0f;
        break;
    }
    lowLevel = voice->From;
    if (voice->To < voice->From) {
        lowLevel = voice->To;
    }
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (curve >= 0.0f && curve <= 1.0f) {
        curve = lowLevel + diff * curve;
        pathxSND_setvolume(voice->Sound, (int)curve);
    }
}
#endif
