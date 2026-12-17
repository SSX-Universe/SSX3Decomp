#include "common.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"
#include "sound/speechsys.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"
#include "ai/ridermetrix.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "scripter/ssxscriptengine.h"
#include "main/gamemodeman.h"
#include "sound/bankmonitor.h"
#include "sound/streamsys.h"
#include "sound/crowdsys.h"
#include "sound/musicsys.h"
#include "sound/monitor.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"
#include "be/beintoption.h"
#include "be/beintplayer.h"
#include <stdio.h>
#include "confman/cmaudio.h"

// How close a camera must be for the rider speech events (small data; unnamed).
extern float gSpeechRepeatDelay;

// A cSSXAudio method as a monitor callback (the retail member pointers have a delta of 0).
#define SPEECH_CALLBACK(method) \
    reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::method)

INCLUDE_ASM("sound/ssxSpeech", IsCharacterSpeechOn__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsCharacterSpeechOn()
{
    if (GetCurrSetVolume(keVolumeControl_Character) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsDJSpeechOn__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsDJSpeechOn()
{
    if (ReplayMode() || GetCurrSetVolume(keVolumeControl_DJ) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsPASpeechOn__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsPASpeechOn()
{
    if (GetCurrSetVolume(keVolumeControl_PA) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsArcadeSpeechOn__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsArcadeSpeechOn()
{
    if (GetCurrSetVolume(keVolumeControl_ArcadeSpeech) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetSpeechLanguageMask__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::GetSpeechLanguageMask()
{
    unsigned int language = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))->getOptions().iLanguage;
    switch (language) {
    case 0:
        return 0x1;
    case 1:
        return 0x2;
    case 2:
        return 0x4;
    case 3:
        return 0x8;
    }
    return 0x1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetSpeakerBit__Fii);
#ifdef SKIP_ASM
int GetSpeakerBit(int identity, int flag)
{
    if (flag == 0) {
        switch (identity) {
        case 6:
            return 0x1;
        case 3:
            return 0x2;
        case 0:
            return 0x4;
        case 8:
            return 0x8;
        case 1:
            return 0x10;
        case 4:
            return 0x20;
        case 9:
            return 0x80;
        case 7:
            return 0x40;
        case 5:
            return 0x100;
        case 2:
            return 0x200;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderSpeakerBit__FP6cRider);
#ifdef SKIP_ASM
int GetRiderSpeakerBit(cRider* rider)
{
    int identity = rider->getIdentity();
    return GetSpeakerBit(identity, rider->getCheatIdentity());
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetGruntIdentity__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetGruntIdentity(cRider* rider)
{
    switch (rider->getCheatIdentity()) {
    case 0:
        return rider->getIdentity();
    case 14:
    case 16:
    case 21:
        return 6;
    default:
        return 7;
    }
}
#endif

INCLUDE_RODATA("sound/ssxSpeech", D_00482E88);

INCLUDE_RODATA("sound/ssxSpeech", D_00482E98);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EA8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EB8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EC8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482ED8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EE8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EF8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F08);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F18);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F28);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F38);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F48);

INCLUDE_ASM("sound/ssxSpeech", LoadGruntBank__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::LoadGruntBank(int unused)
{
    char fileName[64];
    switch (GetGruntIdentity(cAudioInterface::getAI()->getRider(0))) {
    case 6:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_eli.bnk");
        break;
    case 3:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_mac.bnk");
        break;
    case 0:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_mob.bnk");
        break;
    case 8:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_psy.bnk");
        break;
    case 1:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_kao.bnk");
        break;
    case 4:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_zoe.bnk");
        break;
    case 9:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_vig.bnk");
        break;
    case 7:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_nat.bnk");
        break;
    case 5:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_grf.bnk");
        break;
    case 2:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_ari.bnk");
        break;
    default:
        sprintf(fileName, "%s%s", "data/audio/", "GRNT_none.bnk");
        break;
    }
    GetStreamSys()->BANK_SyncLoad(0xE, fileName, 0);
    sprintf(fileName, "%s%s", "data/audio/", "GRNT_AI.bnk");
    GetStreamSys()->BANK_SyncLoad(0xF, fileName, 0);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", UnloadGruntBanks__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::UnloadGruntBanks()
{
    GetStreamSys()->BANK_UnLoad(0xE);
    GetStreamSys()->BANK_UnLoad(0xF);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetGruntBank__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetGruntBank(cRider* rider)
{
    return rider->getAIIndex() != 0 ? 0xF : 0xE;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayGrunt__9cSSXAudioP6cRiderii);
#ifdef SKIP_ASM
// A rider says one line of the given kind (unnamed): picks the grunt bank and patch, sets up the play options and
// plays it. Unless forced, someone other than a local human stays quiet while already speaking.
void cSSXAudio::PlayGrunt(cRider* rider, int length, int allowAI)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        if (!rider->isLocalHuman() && !allowAI) {
            if (IsSpeechPlaying(rider->getIdentity())) {
                return;
            }
        }
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        if (PlayHistoryExists(3, 0)) {
            return;
        }
        PurgeSpeechIfPlaying(rider->getIdentity());
        int bank = GetGruntBank(rider);
        int patch;
        if (bank == 0xE) {
            if (length == 1) {
                patch = (GetStreamSys()->SndRand() & 0x7FFF) * 3 / 0x7FFFu;
            } else if (length == 0) {
                patch = (GetStreamSys()->SndRand() & 0x7FFF) * 3 / 0x7FFFu + 3;
            } else {
                patch = mGruntCycle;
                mGruntCycle = patch + 1;
                if (mGruntCycle >= 6) {
                    mGruntCycle = 0;
                }
            }
        } else if (length == 1) {
            patch = GetGruntIdentity(rider) * 2 + 1;
        } else {
            patch = GetGruntIdentity(rider) * 2;
        }
        bool twoPlayer = false;
        if (rider->isLocalHuman()) {
            cBE::getBE()->getInterface(kInt_Newrace);
            if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
                twoPlayer = ReplayMode() == 0;
            }
        }
        int volume = GetGruntVol(rider);
        static_cast<cBankSys*>(this)->OPTS_Open();
        cBankSys::mBank[static_cast<cBankSys*>(this)->mInst] = bank;
        cBankSys::mPatch[static_cast<cBankSys*>(this)->mInst] = patch;
        GetStreamSys()->OPTS_Vol(volume);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(rider));
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Character, rider->getIdentity()));
        if (rider->isLocalHuman()) {
            GetStreamSys()->OPTS_Radius(cfm_sav::Audio_Speech_kCharSpeechRadius, -1.0f);
        } else {
            GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        }
        GetStreamSys()->OPTS_Position(&rider->getPosition());
        if (twoPlayer) {
            GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
            GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = rider->ViewIndex;
        }
        int slot = SFX_End();
        PlayHistoryAdd(3, slot, GetStreamSys()->mCounter + 50, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", BigAirSpeech__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A rider about to be in the air for a long time (unnamed).
void cSSXAudio::BigAirSpeech(cRider* rider)
{
    if (IsCharacterSpeechOn() && !IsInBackcountry() && !ReplayMode()) {
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        if (rider->AirPredictor->TotalAirTime < cfm_sav::Audio_Speech_kBigAirMinFlightTime) {
            return;
        }
        bool other = false;
        if (rider->isComputer() || !rider->Local) {
            other = true;
        }
        if (other && GetFocusRider(-1) != rider) {
            return;
        }
        bool done = rider->PostFinishSec >= 0.0f;
        if (done) {
            return;
        }
        cSpeechSys* speech = GetSpeechSys();
        if (speech->SPEECH_IsReady(0)) {
            int speaker = GetRiderSpeakerBit(rider);
            if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(newRace->getLocation()->locationID);
                if (track == 1) {
                    if (speech->SPEECH_AddEntry(0, 0x2084, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2084), 2, speaker, 3);
                    }
                } else if (track == 2) {
                    if (speech->SPEECH_AddEntry(0, 0x2083, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2083), 2, speaker, 3);
                    }
                } else {
                    if (speech->SPEECH_AddEntry(0, 0x2091, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2091), 2, speaker, 3);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayReactionSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::PlayReactionSpeech(cRider* rider, int flag)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        bool other = false;
        if (rider->isComputer() || !rider->Local) {
            other = true;
        }
        if (other && GetFocusRider(-1) != rider) {
            return;
        }
        int speaker = GetRiderSpeakerBit(rider);
        if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
            if (flag) {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(newRace->getLocation()->locationID);
                if (track == 1) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2090, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2090), 1, speaker);
                    }
                } else if (track == 2) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x209B, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x209B), 1, speaker);
                    }
                } else {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x209D, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x209D), 1, speaker);
                    }
                }
            } else {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(newRace->getLocation()->locationID);
                if (track == 1) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2082, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2082), 1, speaker);
                    }
                } else if (track == 2) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x209A, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x209A), 1, speaker);
                    }
                } else {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x209C, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                                     false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x209C), 1, speaker);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayWipeoutEndSpeech__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::PlayWipeoutEndSpeech(cRider* rider)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        bool other = false;
        if (rider->isComputer() || !rider->Local) {
            other = true;
        }
        if (other && GetFocusRider(-1) != rider) {
            return;
        }
        if (GetSpeechSys()->SPEECH_IsReady(0)) {
            int speaker = GetRiderSpeakerBit(rider);
            int kind = (IsInHub() || IsFreeride()) ? 1 : 3;
            if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(newRace->getLocation()->locationID);
                if (track == 1) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2088, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f,
                                              0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2088), 2, speaker, kind);
                    }
                } else if (track == 2) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20A0, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f,
                                              0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20A0), 2, speaker, kind);
                    }
                } else {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20A1, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f,
                                              0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20A1), 2, speaker, kind);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PositionChangeSpeech__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
// A rider passing another one close by, going somewhat faster (unnamed).
void cSSXAudio::PositionChangeSpeech(cRider* rider, cRider* other)
{
    if (IsCharacterSpeechOn()) {
        bool playing = ScriptEngine->mPlayingNISList != keNISList_Num;
        if (playing || ReplayMode()) {
            return;
        }
        if (rider->getCheatIdentity() || other->getCheatIdentity()) {
            return;
        }
        if (cAudioInterface::getGame()->getAI()->getAITick() - mEventStartTick < 600) {
            return;
        }
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        bool otherFinished = other->PostFinishSec >= 0.0f;
        if (otherFinished) {
            return;
        }
        bool riderAway = false;
        if (rider->isComputer() || !rider->Local) {
            riderAway = true;
        }
        bool otherAway = false;
        if (other->isComputer() || !other->Local) {
            otherAway = true;
        }
        cRider* focus = GetFocusRider(-1);
        if (riderAway && otherAway && rider != focus && other != focus) {
            return;
        }
        cSpeechSys* speech = GetSpeechSys();
        if (speech->SPEECH_IsReady(0)) {
            int view = CameraInRange(rider->getPosition(), gSpeechRepeatDelay);
            if (view < 0) {
                return;
            }
            if (view != CameraInRange(other->getPosition(), gSpeechRepeatDelay)) {
                return;
            }
            float sine;
            float cosine;
            EA::Math::fSinCos(other->PathHeading, sine, cosine);
            t4Vector heading(cosine, sine, 0.0f, 0.0f);
            float closing = heading * rider->getVelocity() - heading * other->getVelocity();
            // 15, 40 and 30 miles per hour in cm/s.
            if (closing > 15.0f * 44.704f && closing < 40.0f * 44.704f) {
                int speaker = GetRiderSpeakerBit(rider);
                int level = 1;
                int name = GetRiderSubjectBit(other);
                int listener = GetRiderSpeakerBit(other);
                if (closing >= 30.0f * 44.704f) {
                    level = 2;
                }
                int type = GetRiderRelationship(rider, other);
                if (type == 2) {
                    if (speech->SPEECH_AddEntry(0, 0x2081, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                             false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2081), 2, speaker, level);
                    }
                    if (speech->SPEECH_AddEntry(0, 0x207F, reinterpret_cast<int>(other), other->getIdentity(), 0.0f, 0,
                                             false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x207F), 2, listener, level);
                    }
                } else if (type == 0 || type == 1) {
                    if (speech->SPEECH_AddEntry(0, 0x2080, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                             false)) {
                        name |= 0x1000;
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2080), 3, speaker, level, name);
                    }
                    if (speech->SPEECH_AddEntry(0, 0x207D, reinterpret_cast<int>(other), other->getIdentity(), 0.0f, 0,
                                             false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x207D), 2, listener, level);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayBumpSpeech__9cSSXAudioP6cRiderT1ii);
#ifdef SKIP_ASM
void cSSXAudio::PlayBumpSpeech(cRider* attacker, cRider* victim, int arg3, int knockdown)
{
    if (IsCharacterSpeechOn()) {
        bool playing = ScriptEngine->mPlayingNISList != keNISList_Num;
        if (playing || ReplayMode()) {
            return;
        }
        if (attacker->getCheatIdentity() || victim->getCheatIdentity()) {
            return;
        }
        bool finished = attacker->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        bool otherFinished = victim->PostFinishSec >= 0.0f;
        if (otherFinished) {
            return;
        }
        bool riderAway = false;
        if (attacker->isComputer() || !attacker->Local) {
            riderAway = true;
        }
        bool otherAway = false;
        if (victim->isComputer() || !victim->Local) {
            otherAway = true;
        }
        cRider* focus = GetFocusRider(-1);
        if (riderAway && otherAway && attacker != focus && victim != focus) {
            return;
        }
        PlayGrunt(victim, keCharGruntLength_Short, 1);
        cSpeechSys* speech = GetSpeechSys();
        if (speech->SPEECH_IsReady(0)) {
            bool otherSeen = CameraInRange(victim->getPosition(), gSpeechRepeatDelay) >= 0;
            bool riderSeen = CameraInRange(attacker->getPosition(), gSpeechRepeatDelay) >= 0;
            if (!otherSeen && !riderSeen) {
                return;
            }
            int speaker = GetRiderSpeakerBit(attacker);
            int listener = GetRiderSpeakerBit(victim);
            if (!knockdown && !arg3) {
                int type = GetRiderRelationship(attacker, victim);
                if (type == 2) {
                    if (speech->SPEECH_AddEntry(0, 0x208F, reinterpret_cast<int>(victim), victim->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x208F), 2, listener, 3);
                    }
                    if (speech->SPEECH_AddEntry(0, 0x208A, reinterpret_cast<int>(attacker), attacker->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x208A), 2, speaker, 3);
                    }
                } else if (type == 1) {
                    if (speech->SPEECH_AddEntry(0, 0x207E, reinterpret_cast<int>(victim), victim->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x207E), 2, listener, 3);
                    }
                    if (speech->SPEECH_AddEntry(0, 0x208A, reinterpret_cast<int>(attacker), attacker->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x208A), 2, speaker, 3);
                    }
                } else if (type == 0) {
                    if (speech->SPEECH_AddEntry(0, 0x2078, reinterpret_cast<int>(victim), victim->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2078), 2, listener, 3);
                    }
                    if (speech->SPEECH_AddEntry(0, 0x208E, reinterpret_cast<int>(attacker), attacker->getIdentity(),
                                              0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x208E), 2, speaker, 3);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayBumpGrunt__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::PlayBumpGrunt(cRider* rider, int local)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        bool other = false;
        if (rider->isComputer() || !rider->Local) {
            other = true;
        }
        if (other && GetFocusRider(-1) != rider) {
            return;
        }
        bool finished = rider->PostFinishSec >= 0.0f;
        if (finished) {
            return;
        }
        if (GetSpeechSys()->SPEECH_IsReady(0)) {
            if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
                PlayGrunt(rider, keCharGruntLength_Cycle, 0);
                if (local && rider->isLocalHuman()) {
                    int speaker = GetRiderSpeakerBit(rider);
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2077, reinterpret_cast<int>(rider), rider->getIdentity(),
                                                     0.0f, 0, false)) {
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2077), 1, speaker);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PurgeSpeechIfPlaying__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::PurgeSpeechIfPlaying(int value)
{
    cSpeechSys* speech = GetSpeechSys();
    int stream = speech->SPEECH_GetStreamHandle(0);
    int handle = GetStreamSys()->STREAM_GetCurrActiveSampleHandle(stream);
    if (handle < 0) {
        return 1;
    }
    cBankMonitorInstance* instance = GetStreamSys()->BANKMONITOR_GetHandle(handle, MONITOR_STREAM);
    if (!instance) {
        return 0;
    }
    if ((int)instance->mPtr == value) {
        SPEECH_Purge(speech, 0);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSpeechPlaying__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::IsSpeechPlaying(int value)
{
    int stream = GetSpeechSys()->SPEECH_GetStreamHandle(0);
    int handle = GetStreamSys()->STREAM_GetCurrActiveSampleHandle(stream);
    if (handle < 0) {
        return 0;
    }
    cBankMonitorInstance* instance = GetStreamSys()->BANKMONITOR_GetHandle(handle, MONITOR_STREAM);
    if (!instance) {
        return 0;
    }
    return (int)instance->mPtr == value;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayRiderBCChallenge__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
void cSSXAudio::PlayRiderBCChallenge(cRider* rider, cRider* other)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (!rider) {
            rider = cAudioInterface::getAI()->getRider(1);
        }
        if (!other) {
            other = cAudioInterface::getAI()->getRider(0);
        }
        if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
            if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20D3, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                             false)) {
                int speaker = GetRiderSpeakerBit(rider);
                int listener = GetRiderSubjectBit(other);
                gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20D3), 3, speaker, listener, 4);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayRiderHey__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
void cSSXAudio::PlayRiderHey(cRider* rider, cRider* other)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
            if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20D4, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                             false)) {
                int speaker = GetRiderSpeakerBit(rider);
                int listener = GetRiderSubjectBit(other);
                gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20D4), 2, speaker, listener);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", RiderSpeechCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cSSXAudio::RiderSpeechCallback(cMonitorInstance* instance)
{
    int index = instance->mData1;
    cRider* rider;
    if (index >= 0 && index < cAudioInterface::getAI()->getNumRiders()) {
        rider = cAudioInterface::getAI()->getRider(index);
    } else {
        rider = cAudioInterface::getAI()->getRider(0);
    }
    PlayRiderFinishLine(rider);
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayRiderFinishLine__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::PlayRiderFinishLine(cRider* rider)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
            if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20B9, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f, 0,
                                             false)) {
                int speaker = GetRiderSpeakerBit(rider);
                int place = GetRiderPlaceBit(rider);
                cBE::getBE()->getInterface(kInt_Newrace);
                int kind;
                if (place == 1) {
                    kind = 1;
                } else if (IsRivalEvent()) {
                    kind = 2;
                } else if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
                    kind = 2;
                } else if (place == 2 || place == 4) {
                    kind = 4;
                } else {
                    kind = 2;
                }
                gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20B9), 2, speaker, kind);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayBoardPressWipeoutSpeech__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::PlayBoardPressWipeoutSpeech(cRider* rider)
{
    if (IsCharacterSpeechOn() && !ReplayMode()) {
        bool other = false;
        if (rider->isComputer() || !rider->Local) {
            other = true;
        }
        if (other && GetFocusRider(-1) != rider) {
            return;
        }
        if (GetSpeechSys()->SPEECH_IsReady(0)) {
            if (CameraInRange(rider->getPosition(), gSpeechRepeatDelay) >= 0) {
                if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20B8, reinterpret_cast<int>(rider), rider->getIdentity(), 0.0f,
                                                 0, false)) {
                    int speaker = GetRiderSpeakerBit(rider);
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20B8), 1, speaker);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayRiderPostSelection__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayRiderPostSelection(int identity)
{
    if (IsCharacterSpeechOn()) {
        cSpeechSys* speech = GetSpeechSys();
        if (speech->SPEECH_IsReady(0)) {
            cBE::getBE()->getInterface(kInt_Newrace);
            if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_WORLDCIRCUIT) {
                if (speech->SPEECH_AddEntry(0, 0x20BC, 0, identity, 0.0f, 0, true)) {
                    int rider = GetSpeakerBit(identity, 0);
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20BC), 1, rider);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayRiderCustomize__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayRiderCustomize(int identity)
{
    if (IsCharacterSpeechOn()) {
        cSpeechSys* speech = GetSpeechSys();
        if (speech->SPEECH_IsReady(0)) {
            if (speech->SPEECH_AddEntry(0, 0x20BD, 0, identity, 0.0f, 0, true)) {
                int rider = GetSpeakerBit(identity, 0);
                gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20BD), 1, rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderRelationship__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
int cSSXAudio::GetRiderRelationship(cRider* rider, cRider* other)
{
    if (cAudioInterface::getAI()->getNumRiders() == 2) {
        return 2;
    }
    if (rider->isLocalHuman() && other->isLocalHuman()) {
        return 2;
    }
    int aggression = cBEAggressionInterface::getThis()->getAggression(rider->getAIIndex(), other->getAIIndex());
    int reverse = cBEAggressionInterface::getThis()->getAggression(other->getAIIndex(), rider->getAIIndex());
    int result = 2;
    if (aggression < kAGG_MOD && reverse < kAGG_MOD) {
        int hit = cBEAggressionInterface::getThis()->getState(rider->getAIIndex(), other->getAIIndex());
        if (hit == kAGG_FRIEND) {
            result = 0;
        } else if (hit == kAGG_NEUTRAL) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", OnInSeqKeyEvent__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::OnInSeqKeyEvent(int event)
{
    if (event == 0) {
        PlayPreEventSpeech();
        if (!mSongPlaying) {
            PickRandomSong();
            GetStreamSys()->MONITOR_Create(10, SPEECH_CALLBACK(MusicRequestCallback), 0, 3, 1, 0, 0);
        }
        return 1;
    } else if (event == 1) {
        PlayPARiderIntro();
        return 1;
    } else if (event == 2) {
        PlayPARiderRaceIntro();
        return 1;
    } else if (event == 3) {
        PlayPAMedalRunIntro();
        return 1;
    } else if (event == 7) {
        PlayPAMedals();
        return 1;
    } else if (event == 8) {
        PlayDJHubWeather();
        return 1;
    } else if (event == 10) {
        PlayDJHubCharStories();
        return 1;
    } else if (event == 12) {
        PlayDJEventIntro(-1);
        return 1;
    } else if (event == 14) {
        PlayDJFirstSpoke();
        return 1;
    } else if (event == 15) {
        PlayPAVenueIntro();
        return 1;
    } else if (event == 5) {
        PlayPAFinishLine(cAudioInterface::getAI()->getRider(0));
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", OnInSeqKeyEvent__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::OnInSeqKeyEvent(int event, cRider* rider)
{
    switch (event) {
    case 2:
        PlayRiderFinishLine(rider);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", OnInSeqKeyEvent__9cSSXAudioiii);
#ifdef SKIP_ASM
int cSSXAudio::OnInSeqKeyEvent(int event, int arg1, int arg2)
{
    if (event == 0) {
        PlayRiderBCChallenge(reinterpret_cast<cRider*>(arg1), reinterpret_cast<cRider*>(arg2));
        return 1;
    } else if (event == 1) {
        PlayRiderHey(reinterpret_cast<cRider*>(arg1), reinterpret_cast<cRider*>(arg2));
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", OnEndObjectUse__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::OnEndObjectUse()
{
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetLocationBit__9cSSXAudioii);
#ifdef SKIP_ASM
int cSSXAudio::GetLocationBit(int location, int unknown)
{
    switch (location) {
    case kLOCATION_ARA1:
        return 0x1;
    case kLOCATION_BRA2:
        return 0x2;
    case kLOCATION_CRA3:
        return 0x4;
    case kLOCATION_DRA4:
        return 0x8;
    case kLOCATION_ERA5:
        return 0x10;
    case kLOCATION_ASS1:
        return 0x40;
    case kLOCATION_DSS2:
        return 0x80;
    case kLOCATION_ESS3:
        return 0x100;
    case kLOCATION_ABA1:
        return 0x200;
    case kLOCATION_CBA2:
        return 0x400;
    case kLOCATION_EBA3:
        return 0x800;
    case kLOCATION_BHP1:
        return 0x1000;
    case kLOCATION_CHP2:
        return 0x2000;
    case kLOCATION_EHP3:
        return 0x4000;
    case kLOCATION_ABC1:
        return 0x8000;
    case kLOCATION_DBC2:
        return 0x10000;
    case kLOCATION_EBC3:
        return 0x20000;
    }
    if (unknown != -1) {
        if (location == kLOCATION_HUB_A) {
            if (unknown == 0xe) {
                return 0x1;
            }
            if (unknown == 0xf) {
                return 0x40;
            }
            if (unknown == 0x10) {
                return 0x200;
            }
        } else if (location == kLOCATION_HUB_B) {
            if (unknown == 0xe) {
                return 0x2;
            }
            if (unknown == 0x11) {
                return 0x1000;
            }
        } else if (location == kLOCATION_HUB_C) {
            if (unknown == 0xe) {
                return 0x4;
            }
            if (unknown == 0x10) {
                return 0x400;
            }
            if (unknown == 0x11) {
                return 0x2000;
            }
        } else if (location == kLOCATION_HUB_D) {
            if (unknown == 0xe) {
                return 0x8;
            }
            if (unknown == 0xf) {
                return 0x80;
            }
        } else if (location == kLOCATION_HUB_E) {
            if (unknown == 0xe) {
                return 0x10;
            }
            if (unknown == 0xf) {
                return 0x100;
            }
            if (unknown == 0x10) {
                return 0x800;
            }
            if (unknown == 0x11) {
                return 0x4000;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderSubjectBit__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetRiderSubjectBit(cRider* rider)
{
    int identity = rider->getIdentity();
    return GetSubjectBit(identity, rider->getCheatIdentity());
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetSubjectBit__9cSSXAudioii);
#ifdef SKIP_ASM
int cSSXAudio::GetSubjectBit(int identity, int flag)
{
    if (flag == 0) {
        switch (identity) {
        case 6:
            return 0x1;
        case 3:
            return 0x2;
        case 0:
            return 0x4;
        case 8:
            return 0x8;
        case 1:
            return 0x10;
        case 4:
            return 0x20;
        case 9:
            return 0x40;
        case 7:
            return 0x80;
        case 5:
            return 0x100;
        case 2:
            return 0x200;
        }
    }
    return 0x1000;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetLocationPeak__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::GetLocationPeak(int index)
{
    switch (index) {
    case 0:
    case 1:
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 18:
        return 1;
    case 2:
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 19:
    case 20:
        return 2;
    case 4:
    case 7:
    case 10:
    case 13:
    case 16:
    case 21:
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderPlaceBit__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// The speech event bit for the rider's finishing place: in a multiplayer race, 1 to 0x10 for the first five
// (0x200 beyond, and 1 or 2 outside a race event); otherwise from the ranked place (0x200 for the sixth). Ported
// from DevvyDont's matching body.
int cSSXAudio::GetRiderPlaceBit(cRider* rider)
{
    int bit;
    int place;

    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
        if (IsRaceEvent()) {
            place = rider->RaceRanking;
            if (place == 0) {
                bit = 0x1;
            } else if (place == 1) {
                bit = 0x2;
            } else if (place == 2) {
                bit = 0x4;
            } else if (place == 3) {
                bit = 0x8;
            } else {
                bit = place == 4 ? 0x10 : 0x200;
            }
        } else {
            place = rider->RaceRanking;
            bit = place == 0 ? 0x1 : 0x2;
        }
        return bit;
    } else {
        // Retail selects case 5's bit on a condition the compiler folded to true (li 1; movn): a local flag that
        // is constant here. Testing the place instead gives a run-time compare.
        int sixthIsLast = 1;
        switch (cGameModeMan::iRanking[0]) {
        case 0:
            bit = 0x1;
            break;
        case 1:
            bit = 0x2;
            break;
        case 2:
            bit = 0x4;
            break;
        case 3:
            bit = 0x8;
            break;
        case 4:
            bit = 0x10;
            break;
        case 5:
            bit = sixthIsLast ? 0x200 : 0x20;
            break;
        case 6:
            bit = 0x40;
            break;
        case 7:
            bit = 0x80;
            break;
        case 8:
            bit = 0x100;
            break;
        case 9:
            bit = 0x200;
            break;
        default:
            bit = 0;
            break;
        }
    }
    return bit;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderGender__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetRiderGender(cRider* rider)
{
    if (rider->getCheatIdentity() == 0) {
        switch (rider->getIdentity()) {
        case 1:
        case 2:
        case 4:
        case 6:
            return 2;
        case 0:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubWeather__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubWeather()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C8, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C8), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubMtnHistory__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubMtnHistory()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C9, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C9), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubCharStories__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubCharStories()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20CA, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int rider = GetRiderSubjectBit(cAudioInterface::getAI()->getRider(0));
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20CA), 3, speaker, rider, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubGoingOns__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubGoingOns()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20E7, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20E7), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubLocalStories__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubLocalStories()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20E8, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20E8), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubTerrainInfo__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubTerrainInfo(int location)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20E9, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int place = location == -1 ? GetLocationPeak(static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID)
                                       : GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20E9), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJResultsEventIntro__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJResultsEventIntro(int value)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20CC, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int place = GetLocationBit(value, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20CC), 3, speaker, place, 3);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJEventIntro__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJEventIntro(int value)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20CC, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationBit(location, value);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20CC), 3, speaker, place, 3);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJFirstSpoke__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJFirstSpoke()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20BA, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20BA), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJRadioBigIntro__9cSSXAudioii);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJRadioBigIntro(int arg1, int arg2)
{
    if (IsDJSpeechOn()) {
        SPEECH_Purge(GetSpeechSys(), 0);
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20E5, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int first = arg1 ? 1 : 2;
            if (Unknown5794) {
                Unknown5794 = 0;
            }
            int second = !arg2 ? 1 : 2;
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20E5), 3, speaker, first, second);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJRadioBigOutro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJRadioBigOutro()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20E6, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20E6), 1, speaker);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJArtistIntro__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJArtistIntro(int index)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20CF, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int lowBit = 0;
            int highBit = 0;
            if (index >= 0 && index != 999) {
                if (index < 100) {
                    lowBit = 1 << index;
                } else {
                    index -= 100;
                    highBit = 1 << index;
                }
            }
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20CF), 4, speaker, 3, lowBit, highBit);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHubCharProgress__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHubCharProgress()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2102, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int rider = GetRiderSubjectBit(cAudioInterface::getAI()->getRider(0));
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2102), 3, speaker, rider, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJPeakBoss__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJPeakBoss()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x210B, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int rival = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getRival();
            int rider = GetSubjectBit(rival, 0);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x210B), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJBCIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJBCIntro()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x212B, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationPeak(location);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x212B), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJTextMessage__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJTextMessage()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x212C, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int previous = mDJTextMessageState;
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x212C), 2, speaker, previous);
        }
        mDJTextMessageState = 1;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJFreeRideIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJFreeRideIntro()
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x212D, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationBit(location, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x212D), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJAggression__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJAggression(int value)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x212E, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int place = GetLocationBit(value, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x212E), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJHighTrickScore__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::PlayDJHighTrickScore(int value)
{
    if (IsDJSpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x212F, 0, 10, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int place = GetLocationBit(value, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x212F), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayDJBanter__9cSSXAudioi);
#ifdef SKIP_ASM
// Plays the next announcement of the current rotation: a queued one, the one asked for, or a random one that has not
// played yet (unnamed). A non-zero shortList keeps the rotation to its first five.
void cSSXAudio::PlayDJBanter(int shortList)
{
    int choice = 0;
    if (!mFirstTimeOnPeak && !Unknown6258) {
        mFirstTimeOnPeak = 1;
        mNextDJBanter = 3;
        mDJBanterPlayedMask |= 0x80;
        Unknown578C = 0;
    } else {
        if (PlayResultsSpeech()) {
            return;
        }
        if (mNextDJBanter != -1 && !Unknown6258) {
            choice = mNextDJBanter;
            mNextDJBanter = -1;
        } else {
            int count = !shortList ? 8 : 5;
            int left = 0;
            for (int i = 0; i < count; i++) {
                left += ((mDJBanterPlayedMask >> i) ^ 1) & 1;
            }
            if (!left) {
                mDJBanterPlayedMask = 0;
                left = count;
                cBENewPlayerInterface* players =
                    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
                signed char character = players->getRiderCharID(players->getHumanRider(false));
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
                int track = GetLocationPeak(newRace->getLocation()->locationID);
                int location = kLOCATION_ABC1;
                if (track != 1) {
                    location = track == 2 ? kLOCATION_DBC2 : kLOCATION_EBC3;
                }
                cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
                bool first = reward->getTrackMedal(0, character, kGAMEEVENT_RIVALTIME, location) != kMEDAL_NONE;
                bool second = reward->getTrackMedal(0, character, kGAMEEVENT_RIVALPOINTS, location) != kMEDAL_NONE;
                if (first && second) {
                    mDJBanterPlayedMask |= 8;
                }
            }
            int pick = (GetStreamSys()->SndRand() & 0x7FFF) * left / 0x7FFFu + 1;
            int found = 0;
            while (found < pick) {
                found += ((mDJBanterPlayedMask >> choice) ^ 1) & 1;
                if (found < pick) {
                    choice++;
                }
            }
        }
    }
    mDJBanterPlayedMask |= 1 << choice;
    switch (choice) {
    case 0:
        PlayDJHubCharStories();
        break;
    case 1:
        PlayDJHubTerrainInfo(-1);
        break;
    case 2:
        PlayDJHubWeather();
        break;
    case 3:
        PlayDJPeakBoss();
        break;
    case 4:
        PlayDJTextMessage();
        break;
    case 5:
        PlayDJHubGoingOns();
        break;
    case 6:
        PlayDJHubLocalStories();
        break;
    case 7:
        PlayDJHubMtnHistory();
        break;
    }
    GetSpeechSys()->SPEECH_Choose(0);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StartGateDropSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StartGateDropSpeech()
{
    PlayDJRadioBigIntro(0, 0);
    GetSpeechSys()->SPEECH_Choose(0);
    mPlayDJArtistIntro = 1;
    mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPreEventSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPreEventSpeech()
{
    if (IsPASpeechOn()) {
        if (!IsFreeride()) {
            cBE::getBE()->getInterface(kInt_Newrace);
            if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
                if (SSXApp->GameModeMan->iHeatNum < 2 && !PlayHistoryExists(0, 0)) {
                    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C0, 0, 11, 0.0f, 0, false)) {
                        int speaker = GetSpeechLanguageMask();
                        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C0), 2, speaker, 1);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPARiderIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPARiderIntro()
{
    if (IsPASpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C1, 0, 11, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int rider = GetRiderSubjectBit(cAudioInterface::getAI()->getRider(0));
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C1), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPARiderRaceIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPARiderRaceIntro()
{
    if (IsPASpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C2, 0, 11, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int rider = GetRiderSubjectBit(cAudioInterface::getAI()->getRider(0));
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C2), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPAMedalRunIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPAMedalRunIntro()
{
    if (IsPASpeechOn() && !ReplayMode()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C3, 0, 11, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationBit(location, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C3), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", FinishPASpeech__9cSSXAudioP6cRiderbi);
#ifdef SKIP_ASM
bool cSSXAudio::FinishPASpeech(cRider* rider, bool flag, int viewPort)
{
    if (!IsPASpeechOn() || ReplayMode()) {
        return true;
    }
    if (IsRivalEvent() && rider) {
        GetStreamSys()->MONITOR_Create(1000, SPEECH_CALLBACK(RiderSpeechCallback), 0, rider->getAIIndex(), 0, 0, 0);
        return true;
    }
    if (IsPeakChallengeEvent()) {
        return true;
    }
    if (flag && !GetSpeechSys()->SPEECH_IsReady(0)) {
        return false;
    }
    bool given = true;
    if (!rider) {
        if (!IsRaceEvent()) {
            return true;
        }
        if (IsFreeride()) {
            return true;
        }
        rider = GetFocusRider(viewPort);
        given = false;
    }
    if (rider->getCheatIdentity()) {
        return true;
    }
    if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C4, 0, 0xB, 0.0f, 0, false)) {
        int speaker = GetSpeechLanguageMask();
        int identity = GetRiderSubjectBit(rider);
        int place;
        if (given) {
            place = GetRiderPlaceBit(rider);
        } else {
            switch (rider->RaceRanking) {
            case 0:
                place = 0x1;
                break;
            case 1:
                place = 0x2;
                break;
            case 2:
                place = 0x4;
                break;
            case 3:
                place = 0x8;
                break;
            case 4:
                place = 0x10;
                break;
            case 5:
                place = 0x200;
                break;
            default:
                place = 0;
                break;
            }
        }
        gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C4), 3, speaker, identity, place);
    }
    return true;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPAFinishLine__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::PlayPAFinishLine(cRider* rider)
{
    if (IsPASpeechOn() && !ReplayMode() && !rider->getCheatIdentity()) {
        if (IsRivalEvent()) {
            GetStreamSys()->MONITOR_Create(1000, SPEECH_CALLBACK(RiderSpeechCallback), 0, rider->getAIIndex(), 0, 0, 0);
        } else {
            if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C5, 0, 0xB, 0.0f, 0, false)) {
                int speaker = GetSpeechLanguageMask();
                int identity = GetRiderSubjectBit(rider);
                int place = GetRiderPlaceBit(rider);
                gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C5), 3, speaker, identity, place);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPAMedals__9cSSXAudio);
#ifdef SKIP_ASM
// A finishing place (0 to 2) as a speech event bit; PlayPAMedals only matches with it as an inline.
static inline int resultBit(int result)
{
    if (result == 0) {
        return 1;
    }
    if (result == 1) {
        return 2;
    }
    return result == 2 ? 4 : 0;
}

void cSSXAudio::PlayPAMedals()
{
    if (IsPASpeechOn() && !ReplayMode()) {
        int index = 0;
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            index = cGameModeMan::iRanking[1] < cGameModeMan::iRanking[0];
        }
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20C7, 0, 0xB, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int identity = GetRiderSubjectBit(cAudioInterface::getAI()->getRider(index));
            cBERewardInterface* rewards =
                static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
            int place;
            if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_MULTIPLAYER && rewards->mLastEventMedal == kMEDAL_PLATINUM) {
                place = 8;
            } else {
                place = resultBit(cGameModeMan::iRanking[index]);
            }
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20C7), 3, speaker, identity, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayPAVenueIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PlayPAVenueIntro()
{
    if (IsPASpeechOn()) {
        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20BB, 0, 0xB, 0.0f, 0, false)) {
            int speaker = GetSpeechLanguageMask();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = GetLocationBit(location, -1);
            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20BB), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", CrowdTrickCallback__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cSSXAudio::CrowdTrickCallback(cMonitorInstance* instance)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(instance->mData1, &status);
    SNDSYS_leavecritical();
    if (result >= 0 && status.state == 3) {
        reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayTrick(0, 0);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayBoostSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::PlayBoostSpeech(cRider* rider, int value)
{
    if (IsArcadeSpeechOn()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && rider == GetFocusRider(-1) && !ReplayMode()) {
                if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20A7, 0, 12, 0.0f, 0, false)) {
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20A7), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayFinishSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::PlayFinishSpeech(cRider* rider, int value)
{
    if (IsArcadeSpeechOn()) {
        if (rider) {
            if (value != 2) {
                bool finished = rider->PostFinishSec >= 0.0f;
                if (finished) {
                    return;
                }
            }
            if (rider == GetFocusRider(-1) && !ReplayMode()) {
                if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20A8, 0, 12, 0.0f, 0, false)) {
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20A8), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayCheckpointSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::PlayCheckpointSpeech(cRider* rider, int value)
{
    if (IsArcadeSpeechOn()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished) {
                if (value == 1 || rider == GetFocusRider(-1)) {
                    if (!ReplayMode() && value != 0) {
                        if (GetSpeechSys()->SPEECH_AddEntry(0, 0x20A9, 0, 12, 0.0f, 0, false)) {
                            gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x20A9), 1, value);
                        }
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", ArcadeUberSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::ArcadeUberSpeech(cRider* rider, int value)
{
    if (IsArcadeSpeechOn()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && !ReplayMode()) {
                if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2133, 0, 12, 0.0f, 0, false)) {
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2133), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", ArcadeIconSpeech__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::ArcadeIconSpeech(cRider* rider, int value)
{
    if (IsArcadeSpeechOn()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && !ReplayMode()) {
                if (GetSpeechSys()->SPEECH_AddEntry(0, 0x2145, 0, 12, 0.0f, 0, false)) {
                    gSPCH_AddEvent(SPCH_MakeEventSpec(1, 0, 0x2145), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsInHub__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsInHub()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    return IsHubLocation(newRace->getLocation()->locationID);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsHubLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsHubLocation(int location)
{
    return location >= kLOCATION_HUB_A && location <= kLOCATION_HUB_E;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsInBackcountry__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsInBackcountry()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    return IsBackcountryLocation(newRace->getLocation()->locationID);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsBackcountryLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsBackcountryLocation(int location)
{
    return location >= kLOCATION_ABC1 && location <= kLOCATION_EBC3;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsFreeride__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsFreeride()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_FREERIDE;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsRaceEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsRaceEvent()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (IsRaceLocation(newRace->getLocation()->locationID)) {
        return 1;
    }
    char mode = cBENewRaceInterface::newRace.cGameMode;
    if (mode == kGAMEMODE_RACE) {
        return 1;
    }
    return mode == kGAMEMODE_TIMECHALLENGE;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsRaceLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsRaceLocation(int location)
{
    return static_cast<unsigned int>(location) < 5;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSlopestyleEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsSlopestyleEvent()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (IsSlopestyleLocation(newRace->getLocation()->locationID)) {
        return 1;
    }
    char mode = cBENewRaceInterface::newRace.cGameMode;
    if (mode == kGAMEMODE_SLOPESTYLE) {
        return 1;
    }
    int result = 0;
    if (mode == kGAMEMODE_PNTSCHALLENGE) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSlopestyleLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsSlopestyleLocation(int location)
{
    return location >= kLOCATION_ASS1 && location <= kLOCATION_ESS3;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsBigAirEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsBigAirEvent()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (IsBigAirLocation(newRace->getLocation()->locationID)) {
        return 1;
    }
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_BIGAIR;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsBigAirLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsBigAirLocation(int location)
{
    return location >= kLOCATION_ABA1 && location <= kLOCATION_EBA3;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSuperpipeEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsSuperpipeEvent()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (IsSuperpipeLocation(newRace->getLocation()->locationID)) {
        return 1;
    }
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_HALFPIPE;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSuperpipeLocation__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::IsSuperpipeLocation(int location)
{
    return location >= kLOCATION_BHP1 && location <= kLOCATION_EHP3;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsRivalEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsRivalEvent()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    // Two returns: with one shared case label the compiler makes a range check, which retail doesn't have.
    switch (cBENewRaceInterface::newRace.cGameEvent) {
    case kGAMEEVENT_RIVALTIME:
        return 1;
    case kGAMEEVENT_RIVALPOINTS:
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsRivalTimeEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsRivalTimeEvent()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    return cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsPeakChallengeEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsPeakChallengeEvent()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= kGAMEEVENT_TIME_PEAK1) {
        if (gameEvent < kGAMEEVENT_FREERIDE) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsTimeChallengeEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsTimeChallengeEvent()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= kGAMEEVENT_TIME_PEAK1) {
        if (gameEvent < kGAMEEVENT_POINTS_PEAK1) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsPointsChallengeEvent__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsPointsChallengeEvent()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= kGAMEEVENT_POINTS_PEAK1) {
        if (gameEvent < kGAMEEVENT_FREERIDE) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", UpdateQueuedSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::UpdateQueuedSpeech()
{
    if (mPlayDJRadioBigIntro) {
        PlayDJRadioBigIntro(0, 0);
        mPlayDJRadioBigIntro = 0;
    } else if (mPlayDJBCIntro) {
        PlayDJBCIntro();
        mPlayDJBCIntro = 0;
    } else if (mPlayDJFirstSpoke) {
        PlayDJFirstSpoke();
        mPlayDJFirstSpoke = 0;
    } else if (mPlayDJTextMessage) {
        PlayDJTextMessage();
        mPlayDJTextMessage = 0;
    } else if (mPlayDJFreeRideIntro) {
        PlayDJFreeRideIntro();
        mPlayDJFreeRideIntro = 0;
    } else if (mPlayRiderBCChallenge) {
        PlayRiderBCChallenge(0, 0);
        mPlayRiderBCChallenge = 0;
    } else if (mPlayDJArtistIntro) {
        PlayDJArtistIntro(mArtistIntroSEDValue);
        mPlayDJArtistIntro = 0;
    } else if (mPlayDJBanter) {
        PlayDJBanter(0);
        mPlayDJBanter = 0;
    } else if (mPlayDJZoneBanter) {
        PlayDJBanter(0);
        mPlayDJZoneBanter = 0;
    } else if (mPlayDJNewLocationBanter) {
        PlayDJBanter(1);
        mPlayDJNewLocationBanter = 0;
    } else if (mPlayDJEventIntro) {
        PlayDJEventIntro(mDJEventIntroCode);
        mPlayDJEventIntro = 0;
    } else if (mPlayDJRadioBigOutro) {
        PlayDJRadioBigOutro();
        mPlayDJRadioBigOutro = 0;
    }
    if (mPlayRiderFinishLine) {
        cRider* rider = cAudioInterface::getAI()->getRider(mFinishLineRider);
        if (rider) {
            PlayRiderFinishLine(rider);
        }
        mPlayRiderFinishLine = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", ResetSpeechFlags__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResetSpeechFlags()
{
    mPlayDJRadioBigOutro = 0;
    mPlayRiderFinishLine = 0;
    mPlayDJBanter = 0;
    mPlayDJZoneBanter = 0;
    mPlayDJNewLocationBanter = 0;
    mPlayDJEventIntro = 0;
    Unknown5760 = 0;
    mPlayDJRadioBigIntro = 0;
    mPlayDJFirstSpoke = 0;
    mPlayDJFreeRideIntro = 0;
    mPlayDJArtistIntro = 0;
    mPlayDJTextMessage = 0;
    mPlayDJBCIntro = 0;
    mPlayRiderBCChallenge = 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", ResetResultsSpeech__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::ResetResultsSpeech(int resetAll)
{
    mPlayResults = 0;
    mResultsFinishedLastHeat = 0;
    mResultsFrags = 0;
    mResultsUbers = 0;
    mResultsRanking = -1;
    mResultsLocation = -1;
    if (resetAll) {
        mLastResultsChoice = -1;
    }
    mLastLocation = 23;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", OnFinishResultsSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::OnFinishResultsSpeech()
{
    if (SSXApp->GameModeMan->iHeatNum == 1) {
        ResetResultsSpeech(0);
    }
    int value = cGameModeMan::iRanking[0];
    cRider* rider = cAudioInterface::getAI()->getRider(0);
    int frags = IsRaceEvent() ? rider->RiderMetrix->getTotals().NumFrags : 0;
    int ubers = rider->RiderMetrix->getTotals().NumUberTricks;
    SetResultsSpeech(value, frags, ubers, !rider->DidNotFinish);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SetResultsSpeech__9cSSXAudioiiib);
#ifdef SKIP_ASM
void cSSXAudio::SetResultsSpeech(int value, int frags, int ubers, bool unknown)
{
    cGameModeMan* gm = SSXApp->GameModeMan;
    if (gm->bIsLastHeat || gm->iNextHeat <= gm->iHeatNum) {
        mPlayResults = 1;
        if (unknown && gm->iHeatNum == 3) {
            mResultsFinishedLastHeat = 1;
        }
        mResultsRanking = value;
        mResultsLocation = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
    }
    mResultsFrags += frags;
    mResultsUbers += ubers;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsNewLocation__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsNewLocation()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int location = newRace->getLocation()->locationID;
    if (location == mLastLocation || mLastLocation == 23) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayResultsSpeech__9cSSXAudio);
#ifdef SKIP_ASM
// Plays one of the queued announcements, avoiding the one played last when there is a choice (unnamed).
int cSSXAudio::PlayResultsSpeech()
{
    if (mPlayResults) {
        mPlayResults = 0;
        int queued[3];
        for (int i = 2; i >= 0; i--) {
            queued[i] = 0;
        }
        int count = 0;
        if (mResultsFinishedLastHeat) {
            if (!mResultsRanking) {
                queued[0] = 1;
                count++;
            }
            if (mResultsFrags >= 5) {
                queued[1] = 1;
                count++;
            }
            int limit;
            if (IsRaceLocation(mResultsLocation)) {
                limit = 0x1B;
            } else if (IsSlopestyleLocation(mResultsLocation)) {
                limit = 0x1B;
            } else {
                limit = IsSuperpipeLocation(mResultsLocation) ? 0x1B : 0x18;
            }
            if (mResultsUbers >= limit) {
                queued[2] = 1;
                count++;
            }
        }
        mResultsFinishedLastHeat = 0;
        if (!count) {
            if (Unknown6254 && mLastLocation != 0x17) {
                if (IsHubLocation(mLastLocation)) {
                    PlayDJBanter(0);
                } else if (IsBackcountryLocation(mLastLocation)) {
                    PlayDJHubTerrainInfo(mLastLocation);
                } else {
                    PlayDJResultsEventIntro(mLastLocation);
                }
                return 1;
            }
        } else {
            if (count >= 2) {
                if (mLastResultsChoice != -1) {
                    if (queued[mLastResultsChoice]) {
                        queued[mLastResultsChoice] = 0;
                        count--;
                    }
                }
            }
            int choice = -1;
            int pick = (GetStreamSys()->SndRand() & 0x7FFF) * count / 0x7FFFu + 1;
            while (pick > 0) {
                choice++;
                if (queued[choice]) {
                    pick--;
                }
            }
            switch (choice) {
            case 0:
                PlayDJHubCharProgress();
                break;
            case 1:
                PlayDJAggression(mResultsLocation);
                break;
            case 2:
                PlayDJHighTrickScore(mResultsLocation);
                break;
            }
            mLastResultsChoice = choice;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StartSpeechCooldown__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StartSpeechCooldown()
{
    mSpeechCooldown = 1;
    GetStreamSys()->MONITOR_Create(30000, SPEECH_CALLBACK(SpeechCooldownCallback), 0, 0, 0, 0, 0);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsSpeechCooldownActive__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::IsSpeechCooldownActive()
{
    if (mSpeechCooldown != 0) {
        return IsSpeechPlaying(10) != 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SpeechCooldownCallback__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::SpeechCooldownCallback()
{
    mSpeechCooldown = 0;
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StartDJIntro__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StartDJIntro()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (Unknown578C == 0 && cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        if (IsInHub()) {
            SetMusicState(0xD);
            GetStreamSys()->MONITOR_Create(2, SPEECH_CALLBACK(DJIntroCallback), 0, 2, 0, 0, 0);
        } else {
            GetStreamSys()->MONITOR_Create(2, SPEECH_CALLBACK(DJIntroCallback), 0, 4, GetMusicSys()->MUSIC_GetSongSEDValue(), 0,
                                          0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StopTrackStartSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopTrackStartSpeech()
{
    if (GetMusicSys()->MUSIC_GetState() == 0x191) {
        SPEECH_Purge(GetSpeechSys(), 0);
    }
}
#endif
