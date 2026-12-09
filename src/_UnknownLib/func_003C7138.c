#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7138", func_003C7138);
#ifdef SKIP_ASM
// Only what this function uses is declared (the C++ callees by their compiler names).
typedef struct {
    int Unknown0;
    int Unknown4;
} tUnknownEnvelope;

typedef struct {
    char Unknown00[0x3C];
    int envpertick;
    int envvol;
    int envduration;
    char Unknown48[0x15];
    signed char curenvelope;
    signed char releaseenvelope;
    char Unknown5F[0xD];
    tUnknownEnvelope* paenvelope;
    char Unknown70[0x1C];
} tUnknownChannel; // 0x8C

typedef struct {
    char Unknown000[0x1F0];
    tUnknownChannel* chan;
} tUnknownSndGlobals;

extern tUnknownSndGlobals sndgs;
int SNDVOICEI_get__Fi(int handle);
int iSNDpatchkey__FiPi(int voice, int* key);
int SNDPLATFORM_stop__Fi(int key);

// Releases a sound: moves each of its voices into the release part of its volume envelope (a voice with no release
// segment is stopped). Returns the voice found, negative when the sound is gone. (devvy SNDrelease)
int func_003C7138(int handle)
{
    int key;
    int voice = SNDVOICEI_get__Fi(handle);
    if (voice >= 0) {
        tUnknownSndGlobals* globals;
        key = -1;
        globals = &sndgs;
        while (iSNDpatchkey__FiPi(voice, &key) != 0) {
            tUnknownChannel* channel = &globals->chan[key];
            signed char next = channel->releaseenvelope;
            if (next < 0) {
                SNDPLATFORM_stop__Fi(key);
            } else if (channel->curenvelope < next) {
                int duration;
                channel->curenvelope = (unsigned char)channel->releaseenvelope;
                duration = channel->paenvelope[next].Unknown0;
                channel->envduration = duration;
                channel->envpertick = ((channel->paenvelope[next].Unknown4 << 16) - channel->envvol) / duration;
            }
        }
    }
    return voice;
}
#endif
