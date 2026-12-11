#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5EE8", PATHI_setdrylevelfadevolume);
#ifdef SKIP_ASM
// A path voice (only what the send ramp uses is named).
typedef struct {
    char Unknown00[0x18];
    unsigned int Start;       // the tick the ramp started
    signed char From;
    signed char Unknown1D;
    signed char To;
    char Unknown1F[0x54 - 0x1F];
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
    tUnknownRampSetting Ramp[3];
} tUnknownPathPlayer;

extern tUnknownPathPlayer* pfstate; // the selected path player
extern unsigned int milliseconds;        // the path tick
int pathxSND_setdrylevel(int sound, int level); // sets a monitor's dry level

// Steps a path voice's dry-level ramp (PATHI_stepDryRamp in DevvyDont's decomp; name kept func_): the volume
// ramp's curve on From -> To from tick Start with the player's third ramp setting, applied as the dry level.
void PATHI_setdrylevelfadevolume(tUnknownPathVoice* voice)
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
    rampSetting.dur = pfstate->Ramp[2].Duration;
    rampSetting.mode = pfstate->Ramp[2].Mode;
    pos = 1;
    if (diff < 0.0f) {
        pos = 0;
    }
    rampSetting.neg = pos;
    elapsed = (float)(unsigned)(milliseconds - voice->Start) / (float)rampSetting.dur;
    if (elapsed >= 1.0f) {
        pathxSND_setdrylevel(voice->Sound, voice->To);
        none = -1;
        voice->From = none;
        voice->Unknown1D = voice->To = none;
        voice->Start = 0;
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
        pathxSND_setdrylevel(voice->Sound, (int)curve);
    }
}
#endif
