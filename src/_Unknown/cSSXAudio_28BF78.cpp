#include "common.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "ai/rider.h"
#include "ai/riderstates.h"
#include "ai/airpredictor.h"
#include "eamath.h"

// The long-jump flags: set while a jump is long (over 2 s), and last frame's value (D_004A3620 is also read by
// sound/ssxMusic).
extern int D_004A361C;
extern int D_004A3620;

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028BF78__9cSSXAudioi);
#ifdef SKIP_ASM
// Sets the radio mode: marks the mode's played songs and picks another song when the current one no longer fits.
void cSSXAudio::func_0028BF78(int mode)
{
    if (Unknown608C == mode) {
        return;
    }
    Unknown608C = mode;
    switch (mode) {
    case 0:
        GetMusicSys()->func_002B4070(GetMusicSys()->Unknown400);
        func_00287558(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (cAudioInterface::isInGame() && GetMusicSys()->Unknown418) {
            int song = GetMusicSys()->func_002B49E0();
            if (song >= 101 && song <= 103) {
                func_0028D488();
                func_0028CF98(0, 0, -1, 0);
            }
        }
        break;
    case 1:
    case 3:
        GetMusicSys()->func_002B4070(Unknown6098);
        func_00287558(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (Unknown6098 && cAudioInterface::isInGame() && GetMusicSys()->Unknown418) {
            int song = GetMusicSys()->func_002B49E0();
            if (!(song >= 1 && song <= 3)) {
                if (!GetMusicSys()->func_002B4AF0() || song == 301) {
                    func_0028D488();
                    func_0028CF98(0, 0, -1, 0);
                }
            }
        }
        break;
    case 2:
        func_00287558(false);
        if (cAudioInterface::isInGame()) {
            int song = GetMusicSys()->func_002B49E0();
            if (!(song >= 101 && song <= 103)) {
                func_0028CF98(0, 0, -1, 0);
                mInBigChallenge = 0;
                mCurBigChallengeType = 0;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C2D0__9cSSXAudioUl);
#ifdef SKIP_ASM
// Takes a new request line playlist (one bit per song). In radio modes 1 and 3, while a song plays in game, picks a
// new song when the current one is no longer in the list (or the music is in state 301).
void cSSXAudio::func_0028C2D0(unsigned long playlist)
{
    if (Unknown6098 != playlist) {
        Unknown6098 = playlist;
        if (Unknown608C == 1 || Unknown608C == 3) {
            GetMusicSys()->func_002B4070(playlist);
            if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
                int state = GetMusicSys()->func_002B49E0();
                if (state != 1 && state != 2 && state != 3) {
                    if (!GetMusicSys()->func_002B4AF0() || state == 301) {
                        func_0028D488();
                        func_0028CF98(0, 0, -1, 0);
                    }
                }
            }
        }
    } else if (Unknown608C == 1 || Unknown608C == 3) {
        if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
            int state = GetMusicSys()->func_002B49E0();
            if (state != 1 && state != 2 && state != 3) {
                if (!GetMusicSys()->func_002B4AF0() || state == 301) {
                    func_0028D488();
                    func_0028CF98(0, 0, -1, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C430__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// The body of cSSXAudio's cMusicSys slot 1 (the beat callback; devvy: PlayLoopBeat): plays one beat of the loop bank
// of the stream in the instance's mPtr. mData1 is the phrase start, mData2 the beat (wrapped to 0 at the song's
// beats per phrase; nothing plays when that is 0 or less), mData3 the beat length in ms. The sound gets the
// overlay volume control and the song's async level as a volume scale and the music stream's delay settings; then
// the beat advances and the monitor fires again one beat later. Returns 0.
int cSSXAudio::func_0028C430(cMonitorInstance* cue)
{
    int* beatIndex = &cue->mData2;
    int phraseStart = cue->mData1;
    int beatLength = cue->mData3;
    tUnknownMusicStream* stream = static_cast<tUnknownMusicStream*>(cue->mPtr);
    cSongConfiguration* song = stream->Song;
    int bank = stream->Unknown34;
    int asyncLevel = song->mAsyncLevel;
    int beats = song->mBeatsPerPhrase;
    if (cue->mData2 >= beats) {
        cue->mData2 = 0;
        if (beats <= 0) {
            goto end;
        }
    }
    {
        float volume = asyncLevel;
        int beat = cue->mData2;
        while (beat < 0) {
            beat += beats;
        }
        SFX_Begin(bank, phraseStart + beat);
        GetMusicSys()->OPTS_VolControl(&Unknown60A0);
        GetMusicSys()->OPTS_ScaleVol(volume * 0.01f);
        GetMusicSys()->Unknown408->func_002B2850(GetMusicSys());
        func_002906B8();
        (*beatIndex)++;
        cue->mCountReset = beatLength;
    }
end:
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028C8C0(int value)
{
    Unknown6250 = value;
}
#endif

// NON_MATCHING: 98.80%, register allocation only; see docs/problematic_functions.md.
INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C8__9cSSXAudio);
#ifdef SKIP_ASM
// Updates the wind and the music for the focus rider's air time, every frame (devvy: UpdateAirTimeVolume). The air
// time is the predictor's total for a finished prediction, kept while D_004A361C (a long jump is on) is set. Above
// 4 s with the song ducking to loops (and no big-air, halfpipe or rider music event) the music follows too. Outside
// replays, above 2 s, the wind volume rises and the music volume falls with the jump's progress; the wind starts on
// the first such frame (and music event 7 with the overlay). When the long jump ends the wind stops (event 8 when the
// overlay was armed) and the music volume comes back.
void cSSXAudio::func_0028C8C8()
{
    if (Unknown6250 > 0) {
        Unknown6250--;
    }
    cRider* rider = GetFocusRider(-1);
    float airTime;
    if (rider->getMotionState() == MS_Air) {
        if (rider->AirPredictor->isSimDone()) {
            if (D_004A361C == 1) {
                airTime = Unknown6244;
            } else {
                airTime = rider->AirPredictor->TotalAirTime;
                Unknown6248 = 0.0f;
                Unknown6244 = airTime;
            }
            goto have;
        }
        if (D_004A361C == 1) {
            airTime = Unknown6244;
            goto have;
        }
    }
    airTime = 0.0f;
have:
    int play = 0;
    Unknown60A0 = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
    D_004A3620 = D_004A361C;
    D_004A361C = 0;
    if (3.9994986f < airTime) {
        int duck = GetMusicSys()->func_002B4878();
        if (duck == 1 && !func_002A4168() && !func_002A41D8()) {
            if (!func_0028D898()) {
                play = duck;
            }
        }
    }
    if (!ReplayMode()) {
        if (2.0f < airTime) {
            D_004A361C = 1;
            float cur = rider->AirPredictor->CurAirTime;
            if (cur < Unknown6248) {
                cur = Unknown6248;
            }
            Unknown6248 = cur;
            float end;
            if (D_004A3620 == 0) {
                end = (rider->AirPredictor->ApexTime - rider->AirPredictor->CurAirTime) * 0.5f;
                if (end < 0.5f) {
                    end = 0.5f;
                }
                end = end + cur;
                Unknown624C = end;
            } else {
                end = Unknown624C;
            }
            float full = 127.0f;
            float inv = 1.0f / 127.0f;
            airTime = (1.0f - airTime * 0.8425197f * 0.5f) * full;
            airTime = EA::Math::fMin(airTime, full);
            airTime = EA::Math::fMax(airTime, 20.0f);
            float volume = airTime;
            if (cur < end) {
                float ratio = cur / end;
                int max = 127;
                signed char level = static_cast<int>(EA::Math::fMax(EA::Math::fMin(full - ratio * 107.0f, full), 20.0f));
                if (play) {
                    float music = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
                    int aboveMin = level - 20;
                    float overlay = static_cast<float>(max - aboveMin) * (music * inv);
                    Unknown60A0 = overlay;
                    GetMusicSys()->func_002B3D10(static_cast<int>(overlay * 100.0f));
                }
                level = static_cast<int>(EA::Math::fMax(EA::Math::fMin(full - (full - volume) * ratio, full), volume));
                mWindVolume = static_cast<float>(max - level) * inv;
                if (play) {
                    GetMusicSys()->func_002B3C98(level);
                }
            } else {
                mWindVolume = (full - volume) * inv;
                if (play) {
                    GetMusicSys()->func_002B3C98(static_cast<int>(volume));
                    float music = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
                    Unknown60A0 = music;
                    GetMusicSys()->func_002B3D10(static_cast<int>(music * 100.0f));
                }
            }
            mWindVolume = mWindVolume * *GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0);
            if (D_004A3620 == 0) {
                BeginWind();
                if (play) {
                    if (GetMusicSys()->func_002B4620() && func_0028D960()) {
                        GetMusicSys()->unknownSlot3(7);
                    }
                }
            }
            return;
        }
    }
    if (D_004A3620 == 1) {
        EndWind();
        if (GetMusicSys()->func_002B46E8()) {
            if (func_0028D960()) {
                GetMusicSys()->unknownSlot3(8);
            }
            GetMusicSys()->func_002B4708();
        }
    }
    GetMusicSys()->func_002B3C98(127);
    GetMusicSys()->func_002B3D10(static_cast<int>(Unknown60A0 * 100.0f));
}
#endif
