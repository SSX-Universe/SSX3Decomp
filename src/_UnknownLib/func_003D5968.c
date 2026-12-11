#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D5968", PATHI_finishfades);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    signed char Unknown04; // volume percent
    char Unknown05[9];
    signed char Unknown0E; // the fade target, negative when none
    char Unknown0F[0x25];
    signed char Unknown34; // the node volume
    char Unknown35;
    short Unknown36; // the node, negative when none
    char Unknown38[0x1C];
    int Unknown54; // the voice
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x58];
    tUnknownPathVoice* Unknown58[0x18];
} tUnknownPathPlayer;

extern tUnknownPathPlayer* pfstate; // the selected path player
int PATHI_getplayervolume__Fi(int voice); // a voice's volume
void pathxSND_stop(int voice);    // stops a voice
void pathxSND_setvolume(int voice, int volume);

// Settles the volume fades of the selected path player's voices in a mask, stopping voices that faded to silence
// (devvy PATHI_settleFades; name kept func_).
void PATHI_finishfades(unsigned int mask)
{
    int i;
    tUnknownPathVoice* voice;
    int nodeVolume;
    int target;
    for (i = 0; i < 0x18; i++) {
        voice = pfstate->Unknown58[i];
        if (voice != 0 && !(((mask >> i) ^ 1) & 1) && voice->Unknown36 >= 0) {
            nodeVolume = voice->Unknown34 * voice->Unknown04 / 100;
            target = voice->Unknown0E;
            if (target >= 0 && target * voice->Unknown04 / 100 != PATHI_getplayervolume__Fi(voice->Unknown54)) {
                continue;
            }
            if (target >= 0 && voice->Unknown0E == 0) {
                pathxSND_stop(voice->Unknown54);
                voice->Unknown36 = -1;
            } else if (nodeVolume >= 0) {
                pathxSND_setvolume(voice->Unknown54, nodeVolume);
            }
            voice->Unknown0E = -1;
        }
    }
}
#endif
