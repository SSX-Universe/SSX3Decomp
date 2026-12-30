#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"
#include "sound/speechsys.h"
#include "sound/bankmanager.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "ai/ai.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "main/game.h"
#include "ui/uiengine.h"
#include "ui/uistate.h"
#include "ui/uistatestack.h"
#include "eamath.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "bx/hashname.h"
#include "visualfx/renderstateman.h"
#include "be/beintoption.h"
#include "sound/monitor.h"
#include "ai/riderstates.h"
#include "ai/airpredictor.h"
#include "confman/cmaudio.h"

// Unnamed small data (gp+0x530 and gp+0x534).
extern int gLongJumpActive;
extern char* kpLoadingScreenAudio;

// A cSSXAudio method as a monitor callback (the retail member pointers have a delta of 0).
#define MUSIC_CALLBACK(method) \
    reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::method)

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece: kpLoadingScreenAudio's
// string is in asm .rodata, so a live definition would emit a second copy).
int gLongJumpActive = 0;
char* kpLoadingScreenAudio = "data/audio/audio.big|data\\audio\\LoadingScreen.bnk";
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3628[] = "pktrans";
char D_004A3630[] = "Peak1";
char D_004A3638[] = "Peak2";
char D_004A3640[] = "Peak3";
#endif

// The long-jump flags: set while a jump is long (over 2 s), and last frame's value (gLongJumpActive is also read by
// sound/ssxMusic).
extern int gLongJumpPredicted;
extern int gLongJumpActive;

INCLUDE_ASM("sound/ssxMusic", SetMusicMode__9cSSXAudioi);
#ifdef SKIP_ASM
// Sets the radio mode: marks the mode's played songs and picks another song when the current one no longer fits.
void cSSXAudio::SetMusicMode(int mode)
{
    if (mRadioModeID == mode) {
        return;
    }
    mRadioModeID = mode;
    switch (mode) {
    case 0:
        GetMusicSys()->MUSIC_SetActiveMap(GetMusicSys()->mDefaultActiveMap);
        SetUseDJSpeech(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (cAudioInterface::isInGame() && GetMusicSys()->mSongPlaying) {
            int song = GetMusicSys()->MUSIC_GetState();
            if (song >= 101 && song <= 103) {
                PickRandomSong();
                StartEventMusic(0, 0, -1, 0);
            }
        }
        break;
    case 1:
    case 3:
        GetMusicSys()->MUSIC_SetActiveMap(mRadioPlayList);
        SetUseDJSpeech(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (mRadioPlayList && cAudioInterface::isInGame() && GetMusicSys()->mSongPlaying) {
            int song = GetMusicSys()->MUSIC_GetState();
            if (!(song >= 1 && song <= 3)) {
                if (!GetMusicSys()->MUSIC_IsCurrentSongActive() || song == 301) {
                    PickRandomSong();
                    StartEventMusic(0, 0, -1, 0);
                }
            }
        }
        break;
    case 2:
        SetUseDJSpeech(false);
        if (cAudioInterface::isInGame()) {
            int song = GetMusicSys()->MUSIC_GetState();
            if (!(song >= 101 && song <= 103)) {
                StartEventMusic(0, 0, -1, 0);
                mInBigChallenge = 0;
                mCurBigChallengeType = kAT_None;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", SetPlaylist__9cSSXAudioUl);
#ifdef SKIP_ASM
// Takes a new request line playlist (one bit per song). In radio modes 1 and 3, while a song plays in game, picks a
// new song when the current one is no longer in the list (or the music is in state 301).
void cSSXAudio::SetPlaylist(unsigned long playlist)
{
    if (mRadioPlayList != playlist) {
        mRadioPlayList = playlist;
        if (mRadioModeID == 1 || mRadioModeID == 3) {
            GetMusicSys()->MUSIC_SetActiveMap(playlist);
            if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
                int state = GetMusicSys()->MUSIC_GetState();
                if (state != 1 && state != 2 && state != 3) {
                    if (!GetMusicSys()->MUSIC_IsCurrentSongActive() || state == 301) {
                        PickRandomSong();
                        StartEventMusic(0, 0, -1, 0);
                    }
                }
            }
        }
    } else if (mRadioModeID == 1 || mRadioModeID == 3) {
        if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
            int state = GetMusicSys()->MUSIC_GetState();
            if (state != 1 && state != 2 && state != 3) {
                if (!GetMusicSys()->MUSIC_IsCurrentSongActive() || state == 301) {
                    PickRandomSong();
                    StartEventMusic(0, 0, -1, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", MusicBeatCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// The body of cSSXAudio's cMusicSys slot 1 (the beat callback; devvy: PlayLoopBeat): plays one beat of the loop bank
// of the stream in the instance's mPtr. mData1 is the phrase start, mData2 the beat (wrapped to 0 at the song's
// beats per phrase; nothing plays when that is 0 or less), mData3 the beat length in ms. The sound gets the
// overlay volume control and the song's async level as a volume scale and the music stream's delay settings; then
// the beat advances and the monitor fires again one beat later. Returns 0.
int cSSXAudio::MusicBeatCallback(cMonitorInstance* cue)
{
    int* beatIndex = &cue->mData2;
    int phraseStart = cue->mData1;
    int beatLength = cue->mData3;
    cMusicStream* stream = static_cast<cMusicStream*>(cue->mPtr);
    cSongConfiguration* song = stream->Song;
    int bank = stream->mBank;
    int asyncLevel = song->mAsyncLevel;
    int beats = song->mBeatsPerPhrase;
    if (cue->mData2 >= beats) {
        cue->mData2 = 0;
    }
    if (cue->mData2 < beats) {
        float volume = asyncLevel;
        int beat = cue->mData2;
        while (beat < 0) {
            beat += beats;
        }
        SFX_Begin(bank, phraseStart + beat);
        GetMusicSys()->OPTS_VolControl(&mOverlayLevel);
        GetMusicSys()->OPTS_ScaleVol(volume * 0.01f);
        GetMusicSys()->mSongInstance->ApplyDelay(GetMusicSys());
        SFX_End();
        (*beatIndex)++;
        cue->mCountReset = beatLength;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxMusic", func_0028C8C0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028C8C0(int value)
{
    Unknown6250 = value;
}
#endif

// NON_MATCHING: 98.80%, register allocation only; see docs/problematic_functions.md.
INCLUDE_ASM("sound/ssxMusic", UpdateMusic__9cSSXAudio);
#ifdef SKIP_ASM
// Updates the wind and the music for the focus rider's air time, every frame (devvy: UpdateAirTimeVolume). The air
// time is the predictor's total for a finished prediction, kept while gLongJumpPredicted (a long jump is on) is set. Above
// 4 s with the song ducking to loops (and no big-air, halfpipe or rider music event) the music follows too. Outside
// replays, above 2 s, the wind volume rises and the music volume falls with the jump's progress; the wind starts on
// the first such frame (and music event 7 with the overlay). When the long jump ends the wind stops (event 8 when the
// overlay was armed) and the music volume comes back.
// 99.78%: only the FP registers of the two level clamps differ. See docs/problematic_functions.md.
void cSSXAudio::UpdateMusic()
{
    if (Unknown6250 > 0) {
        Unknown6250--;
    }
    cRider* rider = GetFocusRider(-1);
    float airTime;
    if (rider->getMotionState() == MS_Air) {
        if (rider->getAirPredictor()->isSimDone()) {
            if (gLongJumpPredicted == 1) {
                airTime = mPredictedAirTime;
            } else {
                airTime = rider->getAirPredictor()->TotalAirTime;
                mMaxAirTime = 0.0f;
                mPredictedAirTime = airTime;
            }
            goto have;
        }
        if (gLongJumpPredicted == 1) {
            airTime = mPredictedAirTime;
            goto have;
        }
    }
    airTime = 0.0f;
have:
    int play = 0;
    mOverlayLevel = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
    gLongJumpActive = gLongJumpPredicted;
    gLongJumpPredicted = 0;
    if (cfm_sav::Audio_Music_kMinFlightTime < airTime) {
        int duck = GetMusicSys()->MUSIC_GetDuckToLoops();
        if (duck == 1 && !IsBigAirEvent() && !IsSuperpipeEvent()) {
            if (!GetMusicZone()) {
                play = duck;
            }
        }
    }
    if (!ReplayMode()) {
        if (2.0f < airTime) {
            gLongJumpPredicted = 1;
            float cur = rider->getAirPredictor()->CurAirTime;
            if (cur < mMaxAirTime) {
                cur = mMaxAirTime;
            }
            mMaxAirTime = cur;
            float end;
            if (gLongJumpActive == 0) {
                end = (rider->getAirPredictor()->ApexTime - rider->getAirPredictor()->CurAirTime) * 0.5f;
                if (end < 0.5f) {
                    end = 0.5f;
                }
                end = end + cur;
                mAirRampEndTime = end;
            } else {
                end = mAirRampEndTime;
            }
            float full = 127.0f;
            float inv = 1.0f / 127.0f;
            float volume = (1.0f - airTime * 0.8425197f * 0.5f) * full;
            volume = (volume <? full) >? 20.0f;
            if (cur < end) {
                float ratio = cur / end;
                int max = 127;
                signed char level = static_cast<int>(EA::Math::fMax(EA::Math::fMin(full - ratio * 107.0f, full), 20.0f));
                if (play) {
                    float music = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
                    int aboveMin = level - 20;
                    float overlay = static_cast<float>(max - aboveMin) * (music * inv);
                    mOverlayLevel = overlay;
                    GetMusicSys()->MUSIC_SetLoopVolume(static_cast<int>(overlay * 100.0f));
                }
                level = static_cast<int>(EA::Math::fMax(EA::Math::fMin(full - (full - volume) * ratio, full), volume));
                mWindVolume = static_cast<float>(max - level) * inv;
                if (play) {
                    GetMusicSys()->MUSIC_SetVolume(level);
                }
            } else {
                mWindVolume = (full - volume) * inv;
                if (play) {
                    GetMusicSys()->MUSIC_SetVolume(static_cast<int>(volume));
                    float music = *GetCurrAppliedVolumePtr(keVolumeControl_Music, 0);
                    mOverlayLevel = music;
                    GetMusicSys()->MUSIC_SetLoopVolume(static_cast<int>(music * 100.0f));
                }
            }
            mWindVolume = mWindVolume * *GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0);
            if (gLongJumpActive == 0) {
                BeginWind();
                if (play) {
                    if (GetMusicSys()->MUSIC_StartLoopBank() && IsMusicModeOn()) {
                        GetMusicSys()->MUSIC_Event(7);
                    }
                }
            }
            return;
        }
    }
    if (gLongJumpActive == 1) {
        EndWind();
        if (GetMusicSys()->MUSIC_IsTransitioning()) {
            if (IsMusicModeOn()) {
                GetMusicSys()->MUSIC_Event(8);
            }
            GetMusicSys()->MUSIC_ClearBeatMonitor();
        }
    }
    GetMusicSys()->MUSIC_SetVolume(127);
    GetMusicSys()->MUSIC_SetLoopVolume(static_cast<int>(mOverlayLevel * 100.0f));
}
#endif

INCLUDE_ASM("sound/ssxMusic", PlayPeakTransition__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPeakTransition()
{
    GetMusicSys()->MUSIC_Play("pktrans", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
    GetMusicSys()->SetStreamVolume(0x191);
    GetMusicSys()->MUSIC_EventIfChanged(1);
    GetMusicSys()->SetControl(0x7F);
}
#endif

INCLUDE_RODATA("sound/ssxMusic", D_00482A00);

INCLUDE_ASM("sound/ssxMusic", PlayPodiumTheme__9cSSXAudio);
#ifdef SKIP_ASM
// Plays the theme of the character who won the final heat with a medal.
void cSSXAudio::PlayPodiumTheme()
{
    if (ReplayMode() || mRadioModeID == 2) {
        return;
    }
    cGameModeMan* gameModeMan = SSXApp->GameModeMan;
    if (gameModeMan->iHeatNum == 3 && cGameModeMan::iRanking[0] < 3) {
        int code = -1;
        switch (gameModeMan->iCharacters[cGameModeMan::iCharRank[0]]) {
        case 0:
            code = 10;
            break;
        case 1:
            code = 2;
            break;
        case 2:
            code = 8;
            break;
        case 3:
            code = 1;
            break;
        case 4:
            code = 5;
            break;
        case 5:
            code = 9;
            break;
        case 6:
            code = 3;
            break;
        case 7:
            code = 7;
            break;
        case 8:
            code = 4;
            break;
        case 9:
            code = 6;
            break;
        }
        if (code >= 0) {
            mSongBeforePodium = GetMusicSys()->CurrentSong;
            GetMusicSys()->MUSIC_Play("chartune", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
            GetMusicSys()->SetStreamVolume(0xC9);
            GetMusicSys()->MUSIC_EventIfChanged(code);
            GetMusicSys()->MUSIC_SetState(1);
            GetMusicSys()->SetControl(0x7F);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", StartEventMusic__9cSSXAudioiiii);
#ifdef SKIP_ASM
// Starts the event's music. With world painter ambience (mode 2) it plays the peak's ambience song; on a hub it
// plays the peak song, unless unknown2 or unknown4 is set; otherwise the request line playlist, with song
// unknown1 (0x24 on a hub when unknown4 is set). unknown3 is the track, or -1 for the current location's.
void cSSXAudio::StartEventMusic(int unknown1, int unknown2, int unknown3, int unknown4)
{
    if (ReplayMode() && !mReplayMusicStarted) {
        return;
    }
    mPathfinderCanChangeVolume = 0;
    mMusicZoneOwner = -1;
    mMusicZone = 0;
    mLastExitedMusicZone = 0;
    if (mRadioModeID == 2) {
        int track;
        if (unknown3 == -1) {
            cBENewRaceInterface* race =
                static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
            track = GetLocationPeak(race->getLocation()->locationID);
        } else {
            track = unknown3;
        }
        if (track == 1) {
            GetMusicSys()->MUSIC_Play("Peak1Amb", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Ambient, 0), 0);
            GetMusicSys()->SetStreamVolume(0x65);
        } else if (track == 2) {
            GetMusicSys()->MUSIC_Play("Peak2Amb", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Ambient, 0), 0);
            GetMusicSys()->SetStreamVolume(0x66);
        } else {
            GetMusicSys()->MUSIC_Play("Peak3Amb", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Ambient, 0), 0);
            GetMusicSys()->SetStreamVolume(0x67);
        }
        GetMusicSys()->MUSIC_RequestLoopBank();
        mPathfinderCanChangeVolume = 1;
        GetMusicSys()->MUSIC_SetLoopEnabled(0);
        GetMusicSys()->SetControl(0x7F);
        return;
    }
    tBELocationDB location =
        *static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getLocation();
    if (location.locationID >= kLOCATION_HUB_A && !unknown2 && !unknown4 && !IsPeakChallengeEvent()) {
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
        int track = GetLocationPeak(race->getLocation()->locationID);
        if (track == 1) {
            GetMusicSys()->MUSIC_Play("Peak1", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
            GetMusicSys()->SetStreamVolume(1);
        } else if (track == 2) {
            GetMusicSys()->MUSIC_Play("Peak2", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
            GetMusicSys()->SetStreamVolume(2);
        } else {
            GetMusicSys()->MUSIC_Play("Peak3", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
            GetMusicSys()->SetStreamVolume(3);
        }
        GetMusicSys()->MUSIC_SetLoopEnabled(1);
        GetMusicSys()->MUSIC_EventIfChanged(0xC);
        GetMusicSys()->SetControl(0x7F);
        return;
    }
    GetMusicSys()->MUSIC_Play(0, 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
    mLastEventSong = CurrentSong;
    mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
    GetMusicSys()->MUSIC_SetLoopEnabled(1);
    if (unknown4 && location.locationID >= kLOCATION_HUB_A) {
        unknown1 = 0x24;
    }
    GetMusicSys()->MUSIC_EventIfChanged(unknown1);
    ResetMusicLevel(GetFocusRider(-1));
}
#endif

INCLUDE_ASM("sound/ssxMusic", PickRandomSong__9cSSXAudio);
#ifdef SKIP_ASM
// Steps a random number of songs on, ending on another song than mLastEventSong where it can.
void cSSXAudio::PickRandomSong()
{
    int previous = mLastEventSong;
    int numSongs = GetMusicSys()->mNumFESongs;
    GetMusicSys()->CurrentSong = (GetStreamSys()->SndRand() & 0x7FFF) * numSongs / 0x7FFFu;
    int steps = (GetStreamSys()->SndRand() & 0x7FFF) * 10 / 0x7FFFu + 1;
    for (int i = 0; i < steps; i++) {
        GetMusicSys()->MUSIC_NextSong(1, GetSongGroup());
    }
    if (previous == GetMusicSys()->CurrentSong) {
        GetMusicSys()->MUSIC_NextSong(1, GetSongGroup());
        if (previous == GetMusicSys()->CurrentSong) {
            GetMusicSys()->MUSIC_NextSong(0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", PlayPeakSong__9cSSXAudioi);
#ifdef SKIP_ASM
// Picks the song for the rider's kind and starts it unless it is already the current one.
void cSSXAudio::PlayPeakSong(int index)
{
    if (mTransportTrack != 0x17) {
        int current = GetMusicSys()->MUSIC_GetState();
        int kind = GetLocationPeak(index);
        int song = 0x65;
        if (kind != 1) {
            song = kind == 2 ? 0x66 : 0x67;
        }
        if (song != current) {
            StartEventMusic(0, 0, kind, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", EnterMusicZone__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
// Sends a music code for the rider the music follows, taking up the focus rider when there is none.
void cSSXAudio::EnterMusicZone(int code, cRider* rider)
{
    if (!mInBigChallenge && !mBigChallengeStarting && mMusicZone != code) {
        bool owner = false;
        if (mMusicZoneOwner == -1) {
            if (rider == GetFocusRider(-1)) {
                owner = true;
                mMusicZoneOwner = rider->getAIIndex();
            }
        } else {
            owner = rider->getAIIndex() == mMusicZoneOwner;
        }
        if (owner) {
            if (mMusicZone) {
                GetMusicSys()->MUSIC_EventIfChanged(mMusicZone + 1);
            }
            mMusicZone = code;
            mLastExitedMusicZone = 0;
            GetMusicSys()->MUSIC_EventIfChanged(code);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", ExitMusicZone__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::ExitMusicZone(int code, cRider* rider)
{
    if (mLastExitedMusicZone != code) {
        bool owner = false;
        if (mMusicZoneOwner != -1) {
            owner = rider->getAIIndex() == mMusicZoneOwner;
        }
        if (owner) {
            if (mMusicZone == code) {
                mLastExitedMusicZone = code;
            } else {
                ReleaseMusicZone(rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", ReleaseMusicZone__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Releases the rider the music follows (any rider without one) and ends its music code.
bool cSSXAudio::ReleaseMusicZone(cRider* rider)
{
    bool released = false;
    if (rider == 0) {
        mMusicZoneOwner = -1;
        released = true;
    } else if (mMusicZoneOwner != -1 && rider->getAIIndex() == mMusicZoneOwner) {
        mMusicZoneOwner = -1;
        released = true;
    }
    if (released && mMusicZone) {
        GetMusicSys()->MUSIC_EventIfChanged(mMusicZone + 1);
        mMusicZone = 0;
        mLastExitedMusicZone = 0;
    }
    return released;
}
#endif

INCLUDE_ASM("sound/ssxMusic", GetMusicZone__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::GetMusicZone()
{
    return mMusicZone;
}
#endif

INCLUDE_ASM("sound/ssxMusic", GetSongGroup__9cSSXAudio);
#ifdef SKIP_ASM
// The song group for the current location.
int cSSXAudio::GetSongGroup()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int location = race->getLocation()->locationID;
    int group;
    if (IsTimeChallengeEvent()) {
        group = 0;
    } else if (IsPointsChallengeEvent()) {
        group = 1;
    } else if (IsRaceLocation(location)) {
        group = 0;
    } else if (IsSlopestyleLocation(location)) {
        group = 1;
    } else if (IsBigAirLocation(location)) {
        group = 2;
    } else {
        group = IsSuperpipeLocation(location) ? 3 : 4;
    }
    return group;
}
#endif

INCLUDE_ASM("sound/ssxMusic", IsMusicModeOn__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::IsMusicModeOn()
{
    if (mRadioModeID == 0 || mRadioModeID == 1 || mRadioModeID == 3) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/ssxMusic", ReactToWPMusicEvent__9cSSXAudioP6cRiderP13tWPInGameData);
#ifdef SKIP_ASM
// Reacts to a world painter music trigger (the data of the 0x625C queries). A trigger of the same type and value
// as the last one (0x6264, 0x6268) does not restart its music or speech.
void cSSXAudio::ReactToWPMusicEvent(cRider* rider, tWPInGameData* data)
{
    if (!data) {
        return;
    }
    int update = 1;
    switch (data->Type()) {
    case -1:
        if (mLastWPMusicType == 1 || mLastWPMusicType == 2) {
            update = cAudioInterface::bxAudio()->ReleaseMusicZone(rider);
        }
        Unknown6270 = 1;
        break;
    case 0: {
        if (rider != GetFocusRider(-1)) {
            return;
        }
        int value = data->Value();
        if (value == 0) {
            cMusicSys* music = GetMusicSys();
            if (!mSongPlaying) {
                StartEventMusic(0, 0, -1, 0);
            } else {
                music->MUSIC_EventIfChanged(value);
            }
        } else if (value == 11) {
            if (!IsPeakChallengeEvent()) {
                if (Unknown6270 && SetMusicState(11)) {
                    GetMusicSys()->MUSIC_EventIfChanged(11);
                    GetStreamSys()->MONITOR_Create(0x7D0, MUSIC_CALLBACK(MusicRequestCallback), 0, 0, mUseDJSpeech ? 1 : 0, 0,
                                                  0);
                    if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                        if (!mFirstTimeOnPeak) {
                            GetStreamSys()->MONITOR_Create(0x5DC, MUSIC_CALLBACK(DJIntroCallback), 0, 0, 0, 0, 0);
                        } else {
                            GetStreamSys()->MONITOR_Create(0x5DC, MUSIC_CALLBACK(DJIntroCallback), 0, 1, 0, 0, 0);
                        }
                    }
                    Unknown6270 = 0;
                }
            } else if (Unknown6270 && SetMusicState(11)) {
                if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                    StartRandomSong(0);
                }
                Unknown6270 = 0;
            }
        } else if (value == 13) {
            if (SetMusicState(13)) {
                if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                    if (!IsPeakChallengeEvent()) {
                        mPlayDJZoneBanter = 1;
                    }
                }
                GetMusicSys()->MUSIC_EventIfChanged(13);
            }
        } else if (value == 14 || value == 15) {
            if (SetMusicState(value)) {
                if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                    if (!IsPeakChallengeEvent()) {
                        mDJEventIntroCode = value;
                        mPlayDJEventIntro = 1;
                        mPlayDJRadioBigOutro = 1;
                    }
                }
            }
        } else if (value == 16 || value == 17) {
            if (SetMusicState(value)) {
                if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                    if (!IsPeakChallengeEvent()) {
                        mDJEventIntroCode = value;
                        mPlayDJEventIntro = 1;
                        mPlayDJRadioBigOutro = 1;
                    }
                }
            }
        } else if (value == 18) {
            if (IsFreeride() && !IsPeakChallengeEvent() && Unknown6270 && SetMusicState(18)) {
                if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                    StartRandomSong(0);
                }
                Unknown6270 = 0;
            }
        } else if (value == 42) {
            if (mLastWPMusicType != data->Type() || mLastWPMusicValue != data->Value()) {
                GetMusicSys()->MUSIC_Event(42);
            }
        } else {
            GetMusicSys()->MUSIC_EventIfChanged(value);
        }
        break;
    }
    case 1:
        EnterMusicZone(data->Value(), rider);
        break;
    case 2:
        ExitMusicZone(data->Value(), rider);
        break;
    }
    if (update) {
        mLastWPMusicType = data->Type();
        mLastWPMusicValue = data->Value();
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", SetMusicState__9cSSXAudioi);
#ifdef SKIP_ASM
// Sets the value at 0x629C; true when it changes.
bool cSSXAudio::SetMusicState(int value)
{
    int old = mMusicState;
    mMusicState = value;
    return old != value;
}
#endif

INCLUDE_ASM("sound/ssxMusic", ResetMusicState__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResetMusicState()
{
    mMusicState = -1;
}
#endif

INCLUDE_ASM("sound/ssxMusic", StartRandomSong__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::StartRandomSong(int unknown)
{
    int result = 0;
    if (!IsSpeechPlaying(10)) {
        if (!mUseDJSpeech) {
            GetMusicSys()->MUSIC_FadeOut(2.0f);
        }
        GetMusicSys()->MUSIC_EventIfChanged(0x12);
        result = 1;
        PickRandomSong();
        GetStreamSys()->MONITOR_Create(0x7D0, MUSIC_CALLBACK(MusicRequestCallback), 0, 1, 1, 0, 0);
        GetStreamSys()->MONITOR_Create(0x5DC, MUSIC_CALLBACK(DJIntroCallback), 0, 3, GetMusicSys()->MUSIC_GetSongSEDValue(), 0, 0);
    } else if (unknown == 0) {
        GetStreamSys()->MONITOR_Create(0x64, MUSIC_CALLBACK(TryStartRandomSong), 0, 0, 0, 0, 0);
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxMusic", TryStartRandomSong__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::TryStartRandomSong()
{
    return StartRandomSong(1) != 0;
}
#endif

INCLUDE_ASM("sound/ssxMusic", MusicRequestCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// Monitor callback: posts a music request (0x6274, with the monitor first data word at 0x6278) when there is no
// music stream or it has stopped (-1), or when the monitor second data word is 1.
int cSSXAudio::MusicRequestCallback(cMonitorInstance* instance)
{
    cMusicStream* stream = GetMusicSys()->mSongInstance;
    if (!stream || stream->GetPosition() == -1) {
        mMusicRequestPending = 1;
        mMusicRequestCode = instance->mData1;
        return 1;
    }
    switch (instance->mData2) {
    case 1:
        mMusicRequestPending = instance->mData2;
        mMusicRequestCode = instance->mData1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxMusic", UpdateMusicRequest__9cSSXAudio);
#ifdef SKIP_ASM
// Runs the music request the MusicRequestCallback monitor callback posted (0x6274, with its code at 0x6278): starts the
// peak song of the track, or a song through StartEventMusic.
void cSSXAudio::UpdateMusicRequest()
{
    if (!mMusicRequestPending) {
        return;
    }
    int code = mMusicRequestCode;
    if (code == 0) {
        if (IsMusicModeOn()) {
            int track;
            if (mTransportTrack == 23) {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                track = GetLocationPeak(race->getLocation()->locationID);
            } else {
                track = GetLocationPeak(mTransportTrack);
                mTransportTrack = 23;
            }
            if (track == 1) {
                GetMusicSys()->MUSIC_Play("Peak1", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                GetMusicSys()->SetStreamVolume(1);
            } else if (track == 2) {
                GetMusicSys()->MUSIC_Play("Peak2", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                GetMusicSys()->SetStreamVolume(2);
            } else {
                GetMusicSys()->MUSIC_Play("Peak3", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                GetMusicSys()->SetStreamVolume(3);
            }
            GetMusicSys()->MUSIC_EventIfChanged(0xC);
            GetMusicSys()->SetControl(0x7F);
        }
    } else if (code == 2) {
        if (IsMusicModeOn() && mTransportTrack != 23) {
            if (IsBackcountryLocation(mTransportTrack)) {
                PickRandomSong();
                StartEventMusic(0x24, 1, -1, 0);
            } else {
                int track = GetLocationPeak(mTransportTrack);
                if (track == 1) {
                    GetMusicSys()->MUSIC_Play("Peak1", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                    GetMusicSys()->SetStreamVolume(1);
                } else if (track == 2) {
                    GetMusicSys()->MUSIC_Play("Peak2", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                    GetMusicSys()->SetStreamVolume(2);
                } else {
                    GetMusicSys()->MUSIC_Play("Peak3", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 0);
                    GetMusicSys()->SetStreamVolume(3);
                }
                GetMusicSys()->MUSIC_EventIfChanged(0xC);
                GetMusicSys()->SetControl(0x7F);
            }
            mTransportTrack = 23;
        }
    } else if (code == 4) {
        StartEventMusic(0, 0, -1, 0);
    } else if (IsMusicModeOn()) {
        if (mMusicRequestCode == 3) {
            StartEventMusic(0x24, 0, -1, 0);
        } else {
            StartEventMusic(0, 0, -1, 0);
        }
    }
    mMusicRequestPending = 0;
}
#endif

INCLUDE_ASM("sound/ssxMusic", MusicTransitionCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cSSXAudio::MusicTransitionCallback(cMonitorInstance* instance)
{
    GetMusicSys()->MUSIC_EventIfChanged(instance->mData1);
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxMusic", DJIntroCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// A speech monitor callback: ends the current speech stream and updates the speech state for the event in the
// monitor's first data word.
int cSSXAudio::DJIntroCallback(cMonitorInstance* instance)
{
    if (instance->mData1 == 0) {
        cSpeechSys* speech = GetSpeechSys();
        SPEECH_Purge(speech, 0);
        PlayDJRadioBigIntro(1, 0);
        speech->SPEECH_Choose(0);
        if (!IsPeakChallengeEvent()) {
            mPlayDJFirstSpoke = 1;
            cBENewRaceInterface* race =
                static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
            int track = GetLocationPeak(race->getLocation()->locationID);
            if (track == 1) {
                mPlayDJTextMessage = track;
                mDJTextMessageState = 2;
                mFirstTimeOnTrack[14] = 0;
            }
        }
    } else if (instance->mData1 == 1 || instance->mData1 == 2) {
        SPEECH_Purge(GetSpeechSys(), 0);
        if (instance->mData1 == 2) {
            PlayDJRadioBigIntro(0, 1);
        } else {
            PlayDJRadioBigIntro(1, 1);
        }
        GetSpeechSys()->SPEECH_Choose(0);
        if (!IsPeakChallengeEvent()) {
            mPlayDJBanter = 1;
        }
    } else if (instance->mData1 == 3 || instance->mData1 == 5 || instance->mData1 == 4) {
        if (instance->mData2 != -1) {
            if (instance->mData1 == 3 || instance->mData1 == 4) {
                SPEECH_Purge(GetSpeechSys(), 0);
                if (instance->mData1 == 4) {
                    PlayDJRadioBigIntro(0, 0);
                } else {
                    PlayDJRadioBigIntro(1, 0);
                }
                GetSpeechSys()->SPEECH_Choose(0);
            }
            if (!IsPeakChallengeEvent()
                && static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                       ->isPeakLocked(0, kPEAK_2)) {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int location = race->getLocation()->locationID;
                int track = GetLocationPeak(location);
                if (track == 1) {
                    int first = mFirstTimeOnTrack[location];
                    if (first == track) {
                        if (IsRaceLocation(location) || IsSlopestyleLocation(location)) {
                            mPlayDJFreeRideIntro = first;
                        }
                        mFirstTimeOnTrack[location] = 0;
                    }
                }
            }
            mPlayDJArtistIntro = 1;
            mArtistIntroSEDValue = instance->mData2;
        }
    } else if (instance->mData1 == 7) {
        cSpeechSys* speech = GetSpeechSys();
        SPEECH_Purge(speech, 0);
        PlayDJRadioBigIntro(1, 0);
        speech->SPEECH_Choose(0);
        mPlayDJBCIntro = 1;
        mPlayDJArtistIntro = 1;
        mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
        if (GetLocationPeak(race->getLocation()->locationID) == 2) {
            mFirstTimeOnTrack[15] = 0;
        } else {
            mFirstTimeOnTrack[16] = 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxMusic", func_0028E888__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028E888()
{
    if (Unknown6254) {
        OnScriptMusicEvent(0x13, 1);
        Unknown6254 = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", OnScriptMusicEvent__9cSSXAudioii);
#ifdef SKIP_ASM
void cSSXAudio::OnScriptMusicEvent(int code, int unknown)
{
    if (code == 19 && unknown && Unknown627C) {
        if (IsInBackcountry() && !Unknown578C) {
            if (IsMusicModeOn()) {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                int mode = race->getGameMode();
                if (mode != kGAMEMODE_TIMECHALLENGE && mode != kGAMEMODE_PNTSCHALLENGE) {
                    if (!Unknown6258) {
                        GetStreamSys()->MONITOR_Create(0, MUSIC_CALLBACK(DJIntroCallback), 0, 4,
                                                      GetMusicSys()->MUSIC_GetSongSEDValue(), 0, 0);
                    } else {
                        GetStreamSys()->MONITOR_Create(0, MUSIC_CALLBACK(DJIntroCallback), 0, 5,
                                                      GetMusicSys()->MUSIC_GetSongSEDValue(), 0, 0);
                    }
                    GetMusicSys()->MUSIC_EventIfChanged(0);
                }
            }
        } else if (Unknown578C) {
            if (IsMusicModeOn()) {
                int peak = 1;
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(race->getLocation()->locationID);
                if (!mUseDJSpeech) {
                    GetMusicSys()->MUSIC_FadeOut(2.0f);
                }
                if (track == peak) {
                    if (SetMusicState(11)) {
                        GetStreamSys()->MONITOR_Create(0xBB8, MUSIC_CALLBACK(MusicRequestCallback), 0, 0, 1, 0, 0);
                        GetStreamSys()->MONITOR_Create(0x9C4, MUSIC_CALLBACK(DJIntroCallback), 0, 0, 0, 0, 0);
                    }
                } else {
                    ResetMusicState();
                    PickRandomSong();
                    GetStreamSys()->MONITOR_Create(0x7D0, MUSIC_CALLBACK(MusicRequestCallback), 0, 1, 1, 0, 0);
                    GetStreamSys()->MONITOR_Create(0x5DC, MUSIC_CALLBACK(DJIntroCallback), 0, 7, 0, 0, 0);
                }
            }
        } else if (IsInHub() && !Unknown6258) {
            PlayDJRadioBigIntro(0, 1);
            GetSpeechSys()->SPEECH_Choose(0);
            mPlayDJBanter = 1;
        }
        Unknown6258 = 0;
    } else if (code == 20) {
        if (!unknown) {
            return;
        }
        cMusicSys* music = GetMusicSys();
        Unknown6258 = 0;
        mPlayDJTextMessage = 0;
        Unknown6254 = 1;
        mLastLocation = mTransportTrack;
        ResetMusicState();
        Unknown578C = 0;
        ResetSpeechFlags();
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(MusicRequestCallback));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(DJIntroCallback));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(TryStartRandomSong));
        StopTone(cfm_sav::Audio_SFX_kTrackBankFadeTime); // retail 0x40A0F5A1; no natural expression found
        WipeoutSlideEnd(cAudioInterface::getAI()->Riders[0]);
        WipeoutTumbleEnd(cAudioInterface::getAI()->Riders[0]);
        EndUberSpin(0);
        if (IsMusicModeOn()) {
            int restart = 1;
            if (!IsFreeride() && (IsRaceEvent() || IsSlopestyleEvent()) && SSXApp->GameModeMan->iHeatNum >= 2) {
                PickRandomSong();
                restart = 0;
                GetStreamSys()->MONITOR_Create(10, MUSIC_CALLBACK(MusicRequestCallback), 0, 3, 1, 0, 0);
            }
            if (mTransportTrack == 23 || !IsBackcountryLocation(mTransportTrack) || mFirstTimeOnTrack[mTransportTrack] != 1) {
                if (restart && mTransportTrack != 23) {
                    PickRandomSong();
                    GetStreamSys()->MONITOR_Create(10, MUSIC_CALLBACK(MusicRequestCallback), 0, 2, 1, 0, 0);
                }
                if (IsNewLocation() && !IsSpeechCooldownActive()) {
                    PlayDJRadioBigIntro(0, 1);
                    GetSpeechSys()->SPEECH_Choose(0);
                    mPlayDJNewLocationBanter = 1;
                    Unknown6258 = 1;
                }
            } else {
                if (!IsSpeechCooldownActive()) {
                    SPEECH_Purge(GetSpeechSys(), 0);
                }
                GetMusicSys()->MUSIC_Play("pktrans", 0xC, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
                GetMusicSys()->SetStreamVolume(0x191);
                if (GetLocationPeak(mTransportTrack) == 2) {
                    GetMusicSys()->MUSIC_EventIfChanged(2);
                } else {
                    GetMusicSys()->MUSIC_EventIfChanged(3);
                }
                GetMusicSys()->SetControl(0x7F);
                GetMusicSys()->MUSIC_Pause();
            }
        } else {
            PlayPeakSong(mTransportTrack);
            music->MUSIC_EventIfChanged(0x1E);
        }
        Unknown627C = 1;
    } else if (code >= 21 && code <= 25) {
        if (IsMusicModeOn()) {
            PickRandomSong();
            GetMusicSys()->MUSIC_FadeOut(1.0f);
            GetStreamSys()->MONITOR_Create(0xBB8, MUSIC_CALLBACK(MusicRequestCallback), 0, 3, 1, 0, 0);
        }
    } else {
        GetMusicSys()->MUSIC_EventIfChanged(code);
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", RestartMusic__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::RestartMusic()
{
    Unknown6258 = 0;
    mPlayDJTextMessage = 0;
    ResetMusicState();
    Unknown578C = 0;
    PickRandomSong();
    GetStreamSys()->MONITOR_Create(10, MUSIC_CALLBACK(MusicRequestCallback), 0, 2, 1, 0, 0);
}
#endif

INCLUDE_ASM("sound/ssxMusic", UpdateMusicFadeIn__9cSSXAudio);
#ifdef SKIP_ASM
// Ramps the music volume up, more slowly the higher the focus rider's character level.
void cSSXAudio::UpdateMusicFadeIn()
{
    if (static_cast<unsigned int>(GetMusicSys()->MUSIC_GetState() - 1) < 3) {
        GetMusicSys()->SetControl(0x7F);
        return;
    }
    if (Unknown6288 != 2) {
        Unknown6288 = 2;
        mMusicFadeInTick = 0;
    }
    cRider* rider = GetFocusRider(-1);
    int length = 0x320;
    int level = GetCharacterLevel(rider);
    if (level == 1) {
        length = 0x3E8;
    } else if (level == 2) {
        length = 0x4B0;
    }
    float fraction = static_cast<float>(mMusicFadeInTick) / static_cast<float>(length);
    if (mMusicFadeInTick < length) {
        mMusicFadeInTick++;
    } else {
        mMusicFadeInTick = length;
    }
    fraction = (fraction <? 1.0f) >? 0.0f; // g++ min and max operators; fMin and fMax don't match here
    GetMusicSys()->SetControl(static_cast<int>(fraction * 127.0f));
}
#endif

INCLUDE_ASM("sound/ssxMusic", ResetMusicLevel__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Restarts the fade-in. The start tick is chosen by the rider's character level, but it is 0 for every level: retail
// still tests the level against 0 and loads the 1 of the next test (compare the lengths in UpdateMusicFadeIn). The
// repeated 0 is deliberate (user approved, 2026-12-31): no form without it matches.
void cSSXAudio::ResetMusicLevel(cRider* rider)
{
    int level = GetCharacterLevel(rider);
    int tick = 0;
    if (level == 0) {
        tick = 0;
    } else if (level == 1) {
        tick = 0;
    } else if (level == 2) {
        tick = 0;
    }
    mMusicFadeInTick = tick;
}
#endif

INCLUDE_RODATA("sound/ssxMusic", D_00482A38);

INCLUDE_RODATA("sound/ssxMusic", D_00482A48);

INCLUDE_RODATA("sound/ssxMusic", D_00482A58);

INCLUDE_ASM("sound/ssxMusic", SetFrontEndMusicState__9cSSXAudioi);
#ifdef SKIP_ASM
// Changes the music state and sends the music event for it.
void cSSXAudio::SetFrontEndMusicState(int state)
{
    if (state != mFrontEndMusicState) {
        mFrontEndMusicState = state;
        int event;
        switch (state) {
        case 0:
            event = GetMusicSys()->mLastEvent == -1 ? 0 : 9;
            break;
        case 1:
            event = 1;
            break;
        case 3:
            event = 3;
            break;
        case 4:
            event = 4;
            break;
        case 5:
            event = 5;
            break;
        case 6:
            event = 6;
            break;
        case 7:
            event = 7;
            break;
        case 8:
            event = 8;
            break;
        case 2:
        case 9:
            event = 2;
            break;
        default:
            event = -1;
            break;
        }
        if (event >= 0) {
            GetMusicSys()->MUSIC_EventIfChanged(event);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", ReplayMusicStart__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ReplayMusicStart()
{
    mReplayMusicStarted = 0;
    mReplayMusicWasPlaying = 0;
    if (!GetMusicSys()->mSongPlaying || GetMusicSys()->MUSIC_GetState() == 0xC9) {
        if (IsMusicModeOn()) {
            if (GetMusicSys()->MUSIC_GetState() == 0xC9) {
                GetMusicSys()->CurrentSong = mSongBeforePodium;
            }
            GetStreamSys()->MONITOR_Create(10, MUSIC_CALLBACK(MusicRequestCallback), 0, 3, 1, 0, 0);
        }
        mReplayMusicStarted = 1;
    } else {
        mReplayMusicWasPlaying = 1;
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", ReplayMusicStop__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ReplayMusicStop()
{
    if (mReplayMusicStarted) {
        GetMusicSys()->MUSIC_Stop();
        mReplayMusicWasPlaying = 0;
    } else {
        if (mReplayMusicWasPlaying) {
            GetMusicSys()->MUSIC_EventIfChanged(0x24);
        }
        mReplayMusicWasPlaying = 0;
    }
    mReplayMusicStarted = 0;
}
#endif

INCLUDE_ASM("sound/ssxMusic", MUSIC_Event__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::MUSIC_Event(int value)
{
    GetMusicSys()->cMusicSys::MUSIC_Event(value);
    if (GetMusicSys()->MUSIC_GetState() == -1 && (value == 10 || value == 11 || value == 18)) {
        if (gLongJumpActive == 1) {
            GetMusicSys()->MUSIC_Event(8);
        }
        GetMusicSys()->mSongPlaying = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", MUSIC_EventIfChanged__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::MUSIC_EventIfChanged(int value)
{
    int result = GetMusicSys()->cMusicSys::MUSIC_EventIfChanged(value);
    if (GetMusicSys()->MUSIC_GetState() == -1 && (value == 10 || value == 11 || value == 18)) {
        if (gLongJumpActive == 1) {
            GetMusicSys()->MUSIC_Event(8);
        }
        GetMusicSys()->mSongPlaying = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxMusic", MUSIC_Play__9cSSXAudioPCciPfi);
#ifdef SKIP_ASM
void cSSXAudio::MUSIC_Play(const char* name, int bank, float* volControl, int load)
{
    GetMusicSys()->cMusicSys::MUSIC_Play(name, bank, volControl, load);
    if (GetCurrAppliedVolume(keVolumeControl_Music, 0) > 0.0f) {
        if (SSXApp->getGame() && SSXApp->getGame()->getUI()) {
            cUIStateStack* stack = SSXApp->getGame()->getUI()->getStateStack();
            if (stack) {
                cUIState* hud = stack->findState(GetHashValue32("hud"));
                if (hud) {
                    hud->handleEvent(5, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", StopMapMusic__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopMapMusic()
{
    if (IsMusicModeOn()) {
        GetMusicSys()->MUSIC_Stop();
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", SetMapLocation__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::SetMapLocation(int location)
{
    mTransportTrack = location;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race && race->getLocation()->locationID == mTransportTrack) {
        RestartMusic();
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", EnterMap__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::EnterMap()
{
    mPausedSFXForMapScreen = 0;
    if (!mAudioPaused && cAudioInterface::isInGame()) {
        if (!mSpeechCooldown) {
            PauseSFX();
            mPausedSFXForMapScreen = 1;
        }
        MenuSound(keMenuSoundType_IGForward);
        if (mRadioModeID != 2) {
            cMusicSys* music = GetMusicSys();
            music->MUSIC_FadeOut(1.0f);
            StartLoadScreenLoop();
            music->MUSIC_EventIfChanged(0);
            music->SetControl(0x7F);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", ExitMap__9cSSXAudiob);
#ifdef SKIP_ASM
void cSSXAudio::ExitMap(bool restart)
{
    if (mPausedSFXForMapScreen) {
        ResumeSFX();
        mPausedSFXForMapScreen = 0;
    }
    if (mLoadScreenLoopHandle >= 0) {
        StopLoadScreenLoop(1.0f);
        if (restart && IsInHub()) {
            StartEventMusic(0, 0, -1, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", LoadTransitionBank__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::LoadTransitionBank()
{
    GetStreamSys()->BANK_SyncLoad(0xD, kpLoadingScreenAudio, 0);
}
#endif

INCLUDE_ASM("sound/ssxMusic", MusicDeInit__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::MusicDeInit()
{
    StopLoadScreenLoop(0.0f);
    GetStreamSys()->BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/ssxMusic", StartLoadScreenLoop__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the load screen's looping sound (bank 13, patch 0) on the music volume.
void cSSXAudio::StartLoadScreenLoop()
{
    int bank = 13;
    static_cast<cBankSys*>(this)->OPTS_Open();
    cBankSys::mBank[static_cast<cBankSys*>(this)->mInst] = bank;
    cBankSys::mPatch[static_cast<cBankSys*>(this)->mInst] = 0;
    GetStreamSys()->OPTS_Vol(127);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Music, 0));
    mLoadScreenLoopHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxMusic", StopLoadScreenLoop__9cSSXAudiof);
#ifdef SKIP_ASM
// Stops the bank sound at 0x62A8, if one is playing.
void cSSXAudio::StopLoadScreenLoop(float fadeTime)
{
    if (mLoadScreenLoopHandle >= 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mLoadScreenLoopHandle, fadeTime, MONITOR_BANK);
        mLoadScreenLoopHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", NextMapSong__9cSSXAudio);
#ifdef SKIP_ASM
// Moves on to the next song when a session point on the map is confirmed.
void cSSXAudio::NextMapSong()
{
    if (IsMusicModeOn()) {
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(MusicRequestCallback));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(DJIntroCallback));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(TryStartRandomSong));
        int state = GetMusicSys()->MUSIC_GetState();
        if (static_cast<unsigned int>(state - 1) < 3 || state == 0x191 || !GetMusicSys()->mSongPlaying) {
            SetMusicState(0x12);
            mResetSpeechOnResume = 1;
            GetMusicSys()->MUSIC_Stop();
            PickRandomSong();
            StartEventMusic(0, 0, -1, 0);
            GetStreamSys()->MONITOR_Create(0xBB8, MUSIC_CALLBACK(DJIntroCallback), 0, 4, GetMusicSys()->MUSIC_GetSongSEDValue(), 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxMusic", StopMusic__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopMusic()
{
    GetMusicSys()->MUSIC_Stop();
}
#endif

INCLUDE_ASM("sound/ssxMusic", RestartFrontEndMusic__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the character select music again and puts back the music state (unnamed).
void cSSXAudio::RestartFrontEndMusic()
{
    GetMusicSys()->MUSIC_Play("charsel", 12, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
    GetMusicSys()->SetStreamVolume(301);
    GetMusicSys()->MUSIC_EventIfChanged(mFrontEndMusicState);
}
#endif
