#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"
#include "filesys.h"

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", StopRiderSounds__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopRiderSounds()
{
    WipeoutSlideEnd(cAudioInterface::getAI()->getRider(0));
    WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(0));
    EndUberSpin(0);
    if (mTurboRef > 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
        mTurboRef = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", OpenSpeechLanguage__9cSSXAudioi);
#ifdef SKIP_ASM
extern char D_00482DF8[]; // the French speech .big
extern char D_00482E10[]; // the German
extern char D_00482E28[]; // the Spanish
extern char D_00482E40[]; // the English
extern char D_004A3568[]; // "CHAR"

static inline void loadSpeechBig(const char* name, int* handle)
{
    if (BXFILE_exists(name)) {
        FILESYS_addbigsync(name, 0, 100, handle);
    }
}

// Opens the speech .big file of the language chosen in the options (OpenSpeechLanguage in the DevvyDont decomp; name
// kept func_), and optionally restarts the speech system on it. Does nothing when that language is already open.
void cSSXAudio::OpenSpeechLanguage(int restart)
{
    int mode = GetSpeechLanguageMask();
    if (mode == Unknown572C) {
        return;
    }
    if (restart) {
        static_cast<cSpeechSys*>(this)->SPEECH_Deinit();
    }
    int* streamHandle = &Unknown5728;
    if (*streamHandle) {
        FILESYS_delbigsync(*streamHandle, 100);
    }
    if (mode == 2) {
        loadSpeechBig(D_00482DF8, streamHandle);
    } else if (mode == 4) {
        loadSpeechBig(D_00482E10, streamHandle);
    } else if (mode == 8) {
        loadSpeechBig(D_00482E28, streamHandle);
    } else {
        loadSpeechBig(D_00482E40, streamHandle);
    }
    Unknown572C = mode;
    if (restart) {
        static_cast<cSpeechSys*>(this)->SPEECH_Init();
        static_cast<cSpeechSys*>(this)->SPEECH_CreateChannel(0, 0, (int)D_004A3568, (int)GetCurrAppliedVolumePtr(keVolumeControl_Character, 0), 1, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", GetSpeechVolumeIdentifier__FP9cSSXAudioiPc);
#ifdef SKIP_ASM
// cSSXAudio's slot of the speech system GetSpeechVolumeIdentifier (unnamed): speech instance 0 is classed by its
// file name: "DJ_" is the DJ control in game (2) and 11 in the front end, "PA_" the PA (3), "Arcade" 10, anything else
// the character (4). Other instances give -1.
int GetSpeechVolumeIdentifier(cSSXAudio* audio, int channel, char* name)
{
    if (channel == 0) {
        if (name[0] == 'D' && name[1] == 'J' && name[2] == '_') {
            if (cAudioInterface::isInGame()) {
                audio->Unknown5738 = 2;
            } else {
                audio->Unknown5738 = 11;
            }
        } else if (name[0] == 'P' && name[1] == 'A' && name[2] == '_') {
            audio->Unknown5738 = 3;
        } else if (name[0] == 'A' && name[1] == 'r' && name[2] == 'c' && name[3] == 'a' && name[4] == 'd' &&
                   name[5] == 'e') {
            audio->Unknown5738 = 10;
        } else {
            audio->Unknown5738 = 4;
        }
        return audio->Unknown5738;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", SpeechVolumeCallback);
#ifdef SKIP_ASM
// The applied volume of a control (unnamed): only when the first flag is clear; control 2 ducks the music first,
// control 11 has its own value.
extern "C" float* SpeechVolumeCallback(cSSXAudio* audio, int skip, eVolumeControl control, int channel)
{
    if (!skip) {
        if (control == 2) {
            audio->DuckToStream(0, 0.99990249f, 0.64999938f);
        }
        if (control == 11) {
            return &audio->Unknown5730;
        }
        return audio->GetCurrAppliedVolumePtr(control, channel);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", GetSpeechInstanceBank__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::GetSpeechInstanceBank(int unknown)
{
    if (unknown == 0) {
        return Unknown5738;
    }
    return -1;
}
#endif
