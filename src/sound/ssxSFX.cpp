#include "common.h"
#include <stdio.h>
#include <string.h>
#include "sound/icepick/worldsound.h"
#include "sound/icepick/worldtriggermanager.h"
#include "object/instancenode.h"
#include "sound/musicsys.h"
#include "main/gamestate.h"
#include "sound/banksys.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "be/berules.h"
#include "be/beintmission.h"
#include "snd.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "ai/rider.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"
#include "main/game.h"
#include "replay/replay.h"
#include "eamath.h"
#include "ai/control/wipeoutcontrol.h"
#include "sound/crowdsys.h"
#include "ai/airpredictor.h"
#include "sound/ssxaudio.h"
#include "filesys.h"
#include "confman/cmaudio.h"

// The numbered audio curves TABLE_Scale(int, float) picks from (PSP: AudioTable[4]). This unit's .data.
AudioTable gAudioTables[4] = {
    { { 200.0f, 400.0f, 550.0f, 800.0f, 800.0f }, { 33.0f, 70.0f, 100.0f, 127.0f, 127.0f } },
    { { 100.0f, 1000.0f, 2000.0f, 4000.0f, 4000.0f }, { 20.0f, 70.0f, 100.0f, 127.0f, 127.0f } },
    { { 500.0f, 1000.0f, 1500.0f, 2000.0f, 2000.0f }, { 0.0f, 10.0f, 20.0f, 40.0f, 40.0f } },
    { { 500.0f, 1000.0f, 1500.0f, 2000.0f, 2500.0f }, { 60.0f, 75.0f, 90.0f, 100.0f, 127.0f } },
};

INCLUDE_ASM("sound/ssxSFX", TABLE_Scale__FP10AudioTablef);
#ifdef SKIP_ASM
// Linear interpolation along the curve; below the first point its value, from the last point on the last value.
float TABLE_Scale(AudioTable* table, float input)
{
    for (int i = 1; i < 5; i++) {
        if (table->x[i - 1] <= input && input < table->x[i]) {
            float dy = table->y[i] - table->y[i - 1];
            return table->y[i - 1] + (input - table->x[i - 1]) * dy / (table->x[i] - table->x[i - 1]);
        }
    }
    if (input < table->x[0]) {
        return table->y[0];
    }
    if (table->x[4] <= input) {
        return table->y[4];
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/ssxSFX", TABLE_Scale__Fif);
#ifdef SKIP_ASM
extern AudioTable gAudioTables[]; // the numbered audio curves (see docs/unnamed_symbols.md)

float TABLE_Scale(int tableIndex, float input)
{
    return TABLE_Scale(&gAudioTables[tableIndex], input);
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetGruntVol__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// The volume of a rider's grunts, from curve 3 by the rider's speed.
int cSSXAudio::GetGruntVol(cRider* pRider)
{
    int vol = (int)TABLE_Scale(3, ~pRider->getVelocity());
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    return vol;
}
#endif

INCLUDE_ASM("sound/ssxSFX", SFX_Play2D__9cSSXAudioii);
#ifdef SKIP_ASM
// Plays a sound of the bank with no position, on volume control 5.
int cSSXAudio::SFX_Play2D(int Bank, int Patch)
{
    static_cast<cBankSys*>(this)->SFX_Begin(Bank, Patch);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", SetCurTrickPower__9cSSXAudioP6cRiderf);
#ifdef SKIP_ASM
// Records the trick power of the rider each view follows.
void cSSXAudio::SetCurTrickPower(cRider* pRider, float value)
{
    if (GetFocusRider(0) == pRider) {
        mCurTrickPower[0] = value;
    } else if (GetNumViews() == 2 && GetFocusRider(1) == pRider) {
        mCurTrickPower[1] = value;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetCrowdTrickLevel__9cSSXAudioiPiT2);
#ifdef SKIP_ASM
// 3 normally; in the air with at most 3 seconds left, 0 to 2 by how much trick power the view's rider has.
int cSSXAudio::GetCrowdTrickLevel(int view, int*, int*)
{
    int result = 3;
    cRider* rider = GetFocusRider(view);

    if (rider->getMotionState() != MS_Air) {
        return 3;
    }
    float power = mCurTrickPower[view];
    float timeLeft = rider->AirPredictor->isSimDone() ? rider->AirPredictor->getAirTimeLeft() : 4.0f;
    if (timeLeft <= 3.0f && power > 0.0f) {
        if (power < 0.25f) {
            result = 0;
        } else if (power < 0.5f) {
            result = 1;
        } else {
            result = 2;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginWind__9cSSXAudio);
#ifdef SKIP_ASM
// HandleWind as a play callback (a pointer to member kept in .sdata).
extern tSndPlayCallback D_004A3680[];

// Starts the wind loop once; its volume is mWindVolume.
void cSSXAudio::BeginWind()
{
    if (!mWindPlaying) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 32);
        GetStreamSys()->OPTS_VolControl(&mWindVolume);
        GetStreamSys()->OPTS_CloseOnEnd(false);
        GetStreamSys()->OPTS_Callback(D_004A3680[0]);
        SFX_End();
        mWindPlaying = true;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", EndWind__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::EndWind()
{
    GetStreamSys()->BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cSSXAudio::HandleWind));
    mWindVolume = 0.0f;
    mWindPlaying = false;
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleWind__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cSSXAudio::HandleWind(cBankMonitorInstance* Inst, float Time)
{
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayThunder__9cSSXAudiof);
#ifdef SKIP_ASM
// Plays patch 16 of bank 8 again, stopping the last one first if its record is still there.
void cSSXAudio::PlayThunder(float distance)
{
    SNDSYS_entercritical();
    bool over = SNDover(mThunderHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        GetStreamSys()->BANKMONITOR_StopHandle(mThunderHandle, 0.0f, MONITOR_BANK);
    }
    static_cast<cBankSys*>(this)->SFX_Begin(8, 16);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    mThunderHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", Surface__9cSSXAudioP6cRider);

#ifdef SKIP_ASM
// Maps the surface under the rider to a sound surface group.
int cSSXAudio::Surface(cRider* Rider)
{
    int Type;
    if (Rider->getMotionState() == MS_Railslide) {
        Type = mRailType;
    } else {
        Type = Rider->SurfaceType;
    }
    switch (Type) {
    case 2:
    case 3:
    case 13:
        return 1;
    case 1:
        return 2;
    case 4:
        return 3;
    case 7:
    case 8:
    case 18:
        return 7;
    case 9:
        return 5;
    case 10:
        return 4;
    case 11:
        return 8;
    case -1:
    case 19:
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetBoardBank__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::GetBoardBank(int Snow)
{
    if (Snow > 3) {
        return 1;
    }
    return 16;
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginChatter__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// HandleChatter as a play callback (a pointer to member kept in .sdata).
extern tSndPlayCallback D_004A3688[];

// Starts a local human's board chatter loop, silent until HandleChatter sets its volume.
void cSSXAudio::BeginChatter(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        bool twoPlayer = false;
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
        static_cast<cBankSys*>(this)->SFX_Begin(GetBoardBank(0), 0);
        GetStreamSys()->OPTS_Vol(0);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Callback(D_004A3688[0]);
        GetStreamSys()->OPTS_Ptr(Rider);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        GetStreamSys()->OPTS_CloseOnEnd(false);
        if (twoPlayer) {
            GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
            GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
        }
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginGlide__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
// HandleGlide and the computer riders' glide handler as play callbacks (pointers to member kept in .sdata).
extern tSndPlayCallback D_004A3690[];
extern tSndPlayCallback D_004A3698[];

// Starts a rider's glide loop for the surface, silent until its handler sets the volume. Computer riders get
// their own program and no viewport.
void cSSXAudio::BeginGlide(cRider* Rider, int Snow)
{
    if (Rider->isLocalHuman()) {
        bool twoPlayer = false;
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
        static_cast<cBankSys*>(this)->SFX_Begin(GetBoardBank(Snow), Snow * 8 + 4);
        GetStreamSys()->OPTS_Vol(0);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Callback(D_004A3690[0]);
        GetStreamSys()->OPTS_Ptr(Rider);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        GetStreamSys()->OPTS_CloseOnEnd(false);
        GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        if (twoPlayer) {
            GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
            GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
        }
        SFX_End();
    } else {
        static_cast<cBankSys*>(this)->SFX_Begin(GetBoardBank(Snow), Snow * 8 + 6);
        GetStreamSys()->OPTS_Vol(0);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Callback(D_004A3698[0]);
        GetStreamSys()->OPTS_CloseOnEnd(false);
        GetStreamSys()->OPTS_Ptr(Rider);
        GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginCarve__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
// HandleCarve as a play callback (a pointer to member kept in .sdata).
extern tSndPlayCallback D_004A36A0[];

// Starts a local human's carve loop for the surface, silent until HandleCarve sets its volume.
void cSSXAudio::BeginCarve(cRider* Rider, int Snow)
{
    if (Rider->isLocalHuman()) {
        bool twoPlayer = false;
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
        static_cast<cBankSys*>(this)->SFX_Begin(GetBoardBank(Snow), Snow * 8 + 3);
        GetStreamSys()->OPTS_Vol(0);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Callback(D_004A36A0[0]);
        GetStreamSys()->OPTS_CloseOnEnd(false);
        GetStreamSys()->OPTS_Ptr(Rider);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        if (twoPlayer) {
            GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
            GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
        }
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginAllRiderSound__9cSSXAudio);
#ifdef SKIP_ASM
// Restarts the sounds of every rider in the event.
void cSSXAudio::BeginAllRiderSound()
{
    StopAllRiderSounds();
    for (int i = 0; i < cAudioInterface::getAI()->getNumRiders(); i++) {
        BeginRiderSound(cAudioInterface::getAI()->getRider(i));
    }
    mWindVolume = 0.0f;
}
#endif

INCLUDE_ASM("sound/ssxSFX", BeginRiderSound__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::BeginRiderSound(cRider* Rider)
{
    eMotionState state = Rider->getMotionState();
    int surface = Surface(Rider);
    Rider->LastMotionType[0] = state;
    Rider->LastMotionType[1] = state;
    Rider->LastSnowType[0] = surface;
    Rider->LastSnowType[1] = surface;
    BeginChatter(Rider);
    BeginGlide(Rider, surface);
    BeginCarve(Rider, surface);
}
#endif

INCLUDE_ASM("sound/ssxSFX", StopRiderSound__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::StopRiderSound(cRider* Rider)
{
    GetStreamSys()->BANKMONITOR_DestroyAllWithPtr(Rider);
    GetStreamSys()->MONITOR_DestroyAll(
        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
}
#endif

INCLUDE_ASM("sound/ssxSFX", StopAllRiderSounds__9cSSXAudio);
#ifdef SKIP_ASM
#define BANK_CALLBACK(method) reinterpret_cast<tSndPlayCallback>(&cSSXAudio::method)

// Stops the wind and every sound a rider's monitors drive, and the turbo sound.
void cSSXAudio::StopAllRiderSounds()
{
    EndWind();
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleChatter));
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleGlide));
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleAIGlide));
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleCarve));
    GetStreamSys()->MONITOR_DestroyAll(
        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
    if (mTurboRef > 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
        mTurboRef = 0;
    }
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleWipeoutSlide));
    GetStreamSys()->BANKMONITOR_DestroyAll(BANK_CALLBACK(HandleWipeoutTumble));
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleChatter__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The board chatter loop: its program sets the volume and pitch on the ground; silent in a wipeout, past the
// finish line and while the game is paused.
void cSSXAudio::HandleChatter(cBankMonitorInstance* Inst, float Time)
{
    cRider* rider = static_cast<cRider*>(Inst->GetPtr());
    int vol = 0;
    int pitch = 0x40;
    if (rider->getMotionState() == MS_Ground) {
        ChatterProgram(rider, vol, pitch);
    }
    if (rider->getMotionState() == MS_Wipeout) {
        vol = 0;
    }
    if (rider->isPastFinishLine()) {
        vol = 0;
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    Inst->UpdateVol(vol);
    Inst->PitchUpdate(pitch);
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleGlide__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The human riders' glide loop: restarts it when the surface changes, else runs the surface's program; in the
// air or a handplant a hard surface is remembered as 9. Silent in a wipeout and while the game is paused.
void cSSXAudio::HandleGlide(cBankMonitorInstance* Inst, float Time)
{
    cRider* rider = static_cast<cRider*>(Inst->GetPtr());
    int state = rider->getMotionState();
    if (state != rider->LastMotionType[0]) {
        rider->LastMotionType[0] = state;
    }
    int vol = 0;
    int pitch = 0x40;
    if (state == MS_Air || state == MS_Handplant) {
        if (GetSurfaceProgramType(rider->LastSnowType[0], rider) == 2) {
            rider->LastSnowType[0] = eST_Wood_Surface;
        }
    } else {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[0]) {
            rider->LastSnowType[0] = surface;
            Inst->Reset();
            BeginGlide(rider, surface);
        } else {
            GlideProgram(Surface(rider), rider, vol, pitch);
        }
    }
    if (rider->getMotionState() == MS_Wipeout) {
        vol = 0;
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    Inst->UpdateVol(vol);
    Inst->PitchUpdate(pitch);
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleAIGlide__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The computer riders' glide loop: only on the ground or a rail, with no wipeout check.
void cSSXAudio::HandleAIGlide(cBankMonitorInstance* Inst, float Time)
{
    cRider* rider = static_cast<cRider*>(Inst->GetPtr());
    int state = rider->getMotionState();
    if (state != rider->LastMotionType[0]) {
        rider->LastMotionType[0] = state;
    }
    int vol = 0;
    int pitch = 0x40;
    if (state == MS_Ground || state == MS_Railslide) {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[0]) {
            rider->LastSnowType[0] = surface;
            Inst->Reset();
            BeginGlide(rider, Surface(rider));
        }
        AIGlideProgram(Surface(rider), rider, vol, pitch);
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    Inst->UpdateVol(vol);
    Inst->PitchUpdate(pitch);
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleCarve__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The carve loop, like HandleGlide with the second surface slot.
void cSSXAudio::HandleCarve(cBankMonitorInstance* Inst, float Time)
{
    cRider* rider = static_cast<cRider*>(Inst->GetPtr());
    int vol = 0;
    int pitch = 0x40;
    int state = rider->getMotionState();
    if (state == MS_Air || state == MS_Handplant) {
        if (GetSurfaceProgramType(rider->LastSnowType[1], rider) == 2) {
            rider->LastSnowType[1] = eST_Wood_Surface;
        }
    } else {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[1]) {
            rider->LastSnowType[1] = surface;
            Inst->Reset();
            BeginCarve(rider, Surface(rider));
        } else {
            CarveProgram(Surface(rider), rider, vol, pitch);
        }
    }
    if (rider->getMotionState() == MS_Wipeout) {
        vol = 0;
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    Inst->UpdateVol(vol);
    Inst->PitchUpdate(pitch);
}
#endif

INCLUDE_ASM("sound/ssxSFX", ChatterProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The board chatter's volume and pitch (in 1/4096) from the rider's audio speed.
void cSSXAudio::ChatterProgram(cRider* Rider, int& Volume, int& Bend)
{
    float speed = Rider->AudioSpeed;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterSpeed0,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterSpeed1,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterSpeed2,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterSpeed3,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterVol0,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterVol1,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterVol2,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterVol3,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBendSpeed0,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBendSpeed1,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBendSpeed2,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBendSpeed3,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBendSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBend0,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBend1,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBend2,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBend3,
            cfm_sav::Audio_SFX_Board_Chatter_kBoardChatterBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, speed);
    Bend = (int)(TABLE_Scale(&pitchTable, speed) * 4096.0f);
}
#endif

INCLUDE_ASM("sound/ssxSFX", GlideProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::GlideProgram(int Surface, cRider* Rider, int& Volume, int& Bend)
{
    Volume = 0;
    Bend = 0x1000;
    int type = GetSurfaceProgramType(Surface, Rider);
    if (type == 0) {
        HardGlideProgram(Rider, Volume, Bend);
    } else if (type == 1) {
        SoftGlideProgram(Rider, Volume, Bend);
    } else if (type == 2) {
        RailGlideProgram(Rider, Volume, Bend);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", AIGlideProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::AIGlideProgram(int Surface, cRider* Rider, int& Volume, int& Bend)
{
    Volume = 0;
    Bend = 0x1000;
    int type = GetSurfaceProgramType(Surface, Rider);
    if (type == 0) {
        AIHardGlideProgram(Rider, Volume, Bend);
    } else if (type == 1) {
        AISoftGlideProgram(Rider, Volume, Bend);
    } else if (type == 2) {
        AIRailGlideProgram(Rider, Volume, Bend);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", CarveProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::CarveProgram(int Surface, cRider* Rider, int& Volume, int& Bend)
{
    Volume = 0;
    Bend = 0x1000;
    int type = GetSurfaceProgramType(Surface, Rider);
    if (type == 0) {
        HardCarveProgram(Rider, Volume, Bend);
    } else if (type == 1) {
        SoftCarveProgram(Rider, Volume, Bend);
    } else if (type == 2) {
        RailCarveProgram(Rider, Volume, Bend);
    }
}
#endif

INCLUDE_RODATA("sound/ssxSFX", D_00482AF8);

INCLUDE_RODATA("sound/ssxSFX", D_00482B20);

INCLUDE_ASM("sound/ssxSFX", GetSurfaceProgramType__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetSurfaceProgramType(int Surface, cRider* pRider)
{
    int type;
    switch (Surface) {
    case 3:
        type = pRider->getMotionState() == MS_Railslide ? 2 : 0;
        break;
    case 1:
    case 2:
        type = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        type = 2;
        break;
    case 0:
    default:
        type = 0;
        break;
    }
    return type;
}
#endif

INCLUDE_ASM("sound/ssxSFX", HardGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// Volume and pitch from the pressure the rider puts on the board (less while edging or braking, and less below
// a tenth of full speed), eased towards a quarter of each change bigger than 0.1.
void cSSXAudio::HardGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    float pressure = Rider->AudioPressure;
    pressure *= 1.0f - (Rider->AudioEdging + Rider->AudioBraking);
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        pressure = pressure * speed * 10.0f;
    }
    int index = Rider->getAIIndex();
    float last = mLastGlide[index];
    float delta = last - pressure;
    if (fabsf(delta) > 0.1f) {
        if (pressure < last) {
            pressure = last - delta * 0.25f;
        } else if (last < pressure) {
            pressure = last + (pressure - last) * 0.25f;
        }
    }
    mLastGlide[index] = pressure;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideInput0,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideInput1,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideInput2,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideInput3,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideVol0,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideVol1,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideVol2,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideVol3,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBendInput0,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBendInput1,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBendInput2,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBendInput3,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBend0,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBend1,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBend2,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBend3,
            cfm_sav::Audio_SFX_Board_Glide_Hard_kHardBoardGlideBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, pressure);
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif

INCLUDE_ASM("sound/ssxSFX", SoftGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// As HardGlideProgram, with this surface's curves.
void cSSXAudio::SoftGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    float pressure = Rider->AudioPressure;
    pressure *= 1.0f - (Rider->AudioEdging + Rider->AudioBraking);
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        pressure = pressure * speed * 10.0f;
    }
    int index = Rider->getAIIndex();
    float last = mLastGlide[index];
    float delta = last - pressure;
    if (fabsf(delta) > 0.1f) {
        if (pressure < last) {
            pressure = last - delta * 0.25f;
        } else if (last < pressure) {
            pressure = last + (pressure - last) * 0.25f;
        }
    }
    mLastGlide[index] = pressure;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideInput0,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideInput1,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideInput2,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideInput3,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideVol0,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideVol1,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideVol2,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideVol3,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBendInput0,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBendInput1,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBendInput2,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBendInput3,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBend0,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBend1,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBend2,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBend3,
            cfm_sav::Audio_SFX_Board_Glide_Soft_kSoftBoardGlideBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, pressure);
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif

INCLUDE_ASM("sound/ssxSFX", RailGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// As HardGlideProgram, with this surface's curves.
void cSSXAudio::RailGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    float pressure = Rider->AudioPressure;
    pressure *= 1.0f - (Rider->AudioEdging + Rider->AudioBraking);
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        pressure = pressure * speed * 10.0f;
    }
    int index = Rider->getAIIndex();
    float last = mLastGlide[index];
    float delta = last - pressure;
    if (fabsf(delta) > 0.1f) {
        if (pressure < last) {
            pressure = last - delta * 0.25f;
        } else if (last < pressure) {
            pressure = last + (pressure - last) * 0.25f;
        }
    }
    mLastGlide[index] = pressure;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideInput0,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideInput1,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideInput2,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideInput3,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideVol0,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideVol1,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideVol2,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideVol3,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBendInput0,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBendInput1,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBendInput2,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBendInput3,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBend0,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBend1,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBend2,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBend3,
            cfm_sav::Audio_SFX_Board_Glide_Rail_kRailBoardGlideBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, pressure);
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif

INCLUDE_ASM("sound/ssxSFX", AIHardGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AIHardGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    HardGlideProgram(Rider, Volume, Bend);
}
#endif

INCLUDE_ASM("sound/ssxSFX", AISoftGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AISoftGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    SoftGlideProgram(Rider, Volume, Bend);
}
#endif

INCLUDE_ASM("sound/ssxSFX", AIRailGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AIRailGlideProgram(cRider* Rider, int& Volume, int& Bend)
{
    RailGlideProgram(Rider, Volume, Bend);
}
#endif

INCLUDE_ASM("sound/ssxSFX", HardCarveProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The volume follows how hard the rider edges and brakes (eased, quicker going down), the pitch the pressure;
// below a tenth of full speed the volume drops with the speed.
void cSSXAudio::HardCarveProgram(cRider* Rider, int& Volume, int& Bend)
{
    float pressure = Rider->AudioPressure;
    float carve = Rider->AudioEdging + Rider->AudioBraking;
    int index = Rider->getAIIndex();
    float last = mLastCarveEdging[index];
    float delta = last - carve;
    if (fabsf(delta) > 0.1f) {
        if (carve < last) {
            carve = last - delta * 0.5f;
        } else if (last < carve) {
            carve = last + (carve - last) * 0.125f;
        }
    }
    mLastCarveEdging[index] = carve;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveInput0,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveInput1,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveInput2,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveInput3,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveVol0,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveVol1,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveVol2,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveVol3,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBendInput0,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBendInput1,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBendInput2,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBendInput3,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBend0,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBend1,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBend2,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBend3,
            cfm_sav::Audio_SFX_Board_Carve_Hard_kHardBoardCarveBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, carve);
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        Volume = (int)((float)Volume * speed * 10.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", SoftCarveProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// As HardCarveProgram, but the low-speed cut applies to the carve amount before it is eased.
void cSSXAudio::SoftCarveProgram(cRider* Rider, int& Volume, int& Bend)
{
    float carve = Rider->AudioEdging + Rider->AudioBraking;
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        carve = carve * speed * 10.0f;
    }
    float pressure = Rider->AudioPressure;
    int index = Rider->getAIIndex();
    float last = mLastCarveEdging[index];
    float delta = last - carve;
    if (fabsf(delta) > 0.1f) {
        if (carve < last) {
            carve = last - delta * 0.5f;
        } else if (last < carve) {
            carve = last + (carve - last) * 0.125f;
        }
    }
    mLastCarveEdging[index] = carve;
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveInput0,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveInput1,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveInput2,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveInput3,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveVol0,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveVol1,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveVol2,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveVol3,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveVol4,
        },
    };
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBendInput0,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBendInput1,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBendInput2,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBendInput3,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBend0,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBend1,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBend2,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBend3,
            cfm_sav::Audio_SFX_Board_Carve_Soft_kSoftBoardCarveBend4,
        },
    };
    Volume = (int)TABLE_Scale(&volTable, carve);
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif

INCLUDE_ASM("sound/ssxSFX", RailCarveProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// On a rail the carve sound plays at full volume (cut below a tenth of full speed); the carve amount is still
// eased and stored, and the pitch follows the pressure.
void cSSXAudio::RailCarveProgram(cRider* Rider, int& Volume, int& Bend)
{
    float pressure = Rider->AudioPressure;
    float carve = Rider->AudioEdging + Rider->AudioBraking;
    int index = Rider->getAIIndex();
    float last = mLastCarveEdging[index];
    float delta = last - carve;
    if (fabsf(delta) > 0.1f) {
        if (carve < last) {
            carve = last - delta * 0.5f;
        } else if (last < carve) {
            carve = last + (carve - last) * 0.125f;
        }
    }
    mLastCarveEdging[index] = carve;
    Volume = 127;
    AudioTable pitchTable = {
        {
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBendInput0,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBendInput1,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBendInput2,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBendInput3,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBendInput4,
        },
        {
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBend0,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBend1,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBend2,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBend3,
            cfm_sav::Audio_SFX_Board_Carve_Rail_kRailBoardCarveBend4,
        },
    };
    Bend = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
    float speed = Rider->AudioSpeed;
    if (speed < 0.1f) {
        Volume = (int)((float)Volume * speed * 10.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", Lift__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A rider left the ground. For the rider being listened to, the takeoff sound for the surface replaces the
// last one; its volume follows the rider's speed.
// 98.76%: retail keeps the clamp's second test as a branch where this build uses a conditional move (see
// docs/problematic_functions.md).
void cSSXAudio::Lift(cRider* Rider)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (Rider->isLocalHuman()) {
        view = Rider->getViewIndex();
    }
    if (GetFocusRider(view) == Rider) {
        int vol;
        if (SNDOPTS_MIN((int)(Rider->getAudioSpeed_0_to_1() * 127.0f), 127) < 64) {
            vol = 64;
        } else {
            vol = 127;
            if ((int)(Rider->getAudioSpeed_0_to_1() * 127.0f) < vol) {
                vol = (int)(Rider->getAudioSpeed_0_to_1() * 127.0f);
            }
        }
        SNDSYS_entercritical();
        bool over = SNDover(mCharLiftHandle) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            GetStreamSys()->BANKMONITOR_StopHandle(mCharLiftHandle, 0.0f, MONITOR_BANK);
        }
        bool twoPlayer = false;
        if (Rider->isLocalHuman()) {
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
                twoPlayer = ReplayMode() == 0;
            }
        }
        static_cast<cBankSys*>(this)->SFX_Begin(10, Surface(Rider) * 8 + 2);
        GetStreamSys()->OPTS_Vol(vol);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
        GetStreamSys()->OPTS_Position(Rider->getPositionPointer());
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        if (twoPlayer) {
            GetStreamSys()->OPTS_TwoPlayerPan(true);
            GetStreamSys()->OPTS_TwoPlayerSide(Rider->getViewIndex());
        }
        mCharLiftHandle = SFX_End();
    }
    LiftWithAirTime(Rider);
}
#endif

INCLUDE_ASM("sound/ssxSFX", LiftWithAirTime__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// While the air prediction runs the rider needs a lift sound; once it is done, the long-air speech and, for the
// rider in focus after more than 2 seconds of air, the crowd's cheer.
void cSSXAudio::LiftWithAirTime(cRider* Rider)
{
    bool simDone = Rider->getAirPredictor()->isSimDone();
    if (!simDone) {
        SetNeedLift(Rider->getAIIndex(), true);
        return;
    }
    int view = -1;
    SetNeedLift(Rider->getAIIndex(), false);
    float airTime = Rider->getAirPredictor()->TotalAirTime;
    BigAirSpeech(Rider);
    if (ReplayMode()) {
        view = 0;
    } else if (Rider->isLocalHuman()) {
        view = Rider->ViewIndex;
    }
    if (GetFocusRider(view) == Rider && 2.0f < airTime) {
        reinterpret_cast<cCrowdSys*>(this)->CROWD_StartAnticipate(view);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateLift__9cSSXAudio);
#ifdef SKIP_ASM
// Plays the lift sound for each rider that still needs it; a slot without a rider is cleared.
void cSSXAudio::UpdateLift()
{
    for (int i = 0; i < 6; i++) {
        if (mNeedLift[i] && i < cAudioInterface::getAI()->getNumRiders()) {
            cRider* rider = cAudioInterface::getAI()->getRider(i);
            if (rider) {
                LiftWithAirTime(rider);
            } else {
                mNeedLift[i] = false;
            }
        } else {
            mNeedLift[i] = false;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetNeedLift__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::GetNeedLift(int index)
{
    if (index < 6) {
        return mNeedLift[index];
    }
    return false;
}
#endif

INCLUDE_ASM("sound/ssxSFX", SetNeedLift__9cSSXAudioib);
#ifdef SKIP_ASM
void cSSXAudio::SetNeedLift(int index, bool value)
{
    if (index < 6) {
        mNeedLift[index] = value;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", ResetLift__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResetLift()
{
    for (int i = 5; i >= 0; i--) {
        mNeedLift[i] = false;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", Land__9cSSXAudioP6cRiderf);
#ifdef SKIP_ASM
// A rider landed. For the rider being listened to the crowd reacts to the landing speed; the landing sound for
// the surface then replaces the last one when the rider is a local human or a camera is in range, its volume
// from the rider's last landing speed.
void cSSXAudio::Land(cRider* Rider, float PowerupGained)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (Rider->isLocalHuman()) {
        view = Rider->ViewIndex;
    }
    if (GetFocusRider(view) == Rider) {
        if (PowerupGained <= 0.0f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_StopAnticipate(view);
        } else if (PowerupGained < 0.25f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayTrick(0, view);
        } else if (PowerupGained < 0.65f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayTrick(1, view);
        } else {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayTrick(2, view);
        }
    }
    if (Rider->isComputer() || !Rider->isLocal()) {
        if (CameraInRange(Rider->getPosition(), 100.0f) < 0) {
            return;
        }
    }
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Land_kLandSpeed0,
            cfm_sav::Audio_SFX_Land_kLandSpeed1,
            cfm_sav::Audio_SFX_Land_kLandSpeed2,
            cfm_sav::Audio_SFX_Land_kLandSpeed3,
            cfm_sav::Audio_SFX_Land_kLandSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Land_kLandVol0,
            cfm_sav::Audio_SFX_Land_kLandVol1,
            cfm_sav::Audio_SFX_Land_kLandVol2,
            cfm_sav::Audio_SFX_Land_kLandVol3,
            cfm_sav::Audio_SFX_Land_kLandVol4,
        },
    };
    int vol = (int)TABLE_Scale(&volTable, Rider->LastLandSpeed);
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (Rider->isLocalHuman()) {
        patch = Surface(Rider) * 8 + 1;
    } else {
        patch = Surface(Rider) * 8 + 5;
    }
    SNDSYS_entercritical();
    bool over = SNDover(mCharLandHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        GetStreamSys()->BANKMONITOR_StopHandle(mCharLandHandle, 0.0f, MONITOR_BANK);
    }
    bool twoPlayer = false;
    if (Rider->isLocalHuman()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
    }
    static_cast<cBankSys*>(this)->SFX_Begin(10, patch);
    GetStreamSys()->OPTS_Vol(vol);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Board, 0));
    GetStreamSys()->OPTS_Radius(30.0f, -1.0f);
    GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
    GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
    if (twoPlayer) {
        GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
        GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
    }
    mCharLandHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayPauseSound__9cSSXAudio);
#ifdef SKIP_ASM
// Plays the pause sound: the one cBankSys virtual (slot 1), with both arguments 0.
void cSSXAudio::PlayPauseSound()
{
    SFX_Play2D(0, 0);
}
#endif

INCLUDE_RODATA("sound/ssxSFX", D_00482B78);

INCLUDE_RODATA("sound/ssxSFX", D_00482BA0);

INCLUDE_RODATA("sound/ssxSFX", D_00482BC8);

INCLUDE_RODATA("sound/ssxSFX", D_00482BF0);

INCLUDE_RODATA("sound/ssxSFX", D_00482C18);

INCLUDE_RODATA("sound/ssxSFX", D_00482C40);

INCLUDE_RODATA("sound/ssxSFX", D_00482C68);

INCLUDE_RODATA("sound/ssxSFX", D_00482C90);

INCLUDE_RODATA("sound/ssxSFX", D_00482CB8);

INCLUDE_RODATA("sound/ssxSFX", D_00482CE0);

INCLUDE_RODATA("sound/ssxSFX", D_00482D08);

INCLUDE_RODATA("sound/ssxSFX", D_00482D30);

INCLUDE_ASM("sound/ssxSFX", MenuSound__9cSSXAudio14eMenuSoundType);
#ifdef SKIP_ASM
// Plays the sound for a menu event; the front-end and in-game menus share their sounds, and the text scrolling
// and selecting events have none on the PS2.
void cSSXAudio::MenuSound(eMenuSoundType type)
{
    int sound = -1;
    switch (type) {
    case keMenuSoundType_FEScrollText:
    case keMenuSoundType_FESelectText:
        sound = -1;
        break;
    case keMenuSoundType_FEChallenge:
        sound = 0x10;
        break;
    case keMenuSoundType_FEMail:
        sound = 0x11;
        break;
    case keMenuSoundType_FEForward:
    case keMenuSoundType_IGForward:
        sound = 3;
        break;
    case keMenuSoundType_FEBack:
    case keMenuSoundType_IGBack:
        sound = 4;
        break;
    case keMenuSoundType_FELeftRight:
    case keMenuSoundType_IGLeftRight:
        sound = 2;
        break;
    case keMenuSoundType_FEUpDown:
    case keMenuSoundType_IGUpDown:
        sound = 1;
        break;
    case keMenuSoundType_FEError:
    case keMenuSoundType_IGError:
        sound = 0xD;
        break;
    case keMenuSoundType_IGOverlayPopup:
        sound = 0x12;
        break;
    case keMenuSoundType_SnowSwoosh:
        sound = 7;
        break;
    }
    if (sound != -1) {
        SFX_Play2D(0, sound);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayHistoryExists__9cSSXAudioii);
#ifdef SKIP_ASM
// Whether the history holds a sound for this instance and mesh that is still playing (or had no handle).
int cSSXAudio::PlayHistoryExists(int Ptr, int Hull)
{
    int used = mPlayHistory.Used();
    for (int i = 0; i < used; i += 5) {
        int entryInstance = mPlayHistory.Peek(i);
        int entryMesh = mPlayHistory.Peek(i + 4);
        if (Ptr != entryInstance || Hull != entryMesh) {
            continue;
        }
        int handle = mPlayHistory.Peek(i + 1);
        if (handle == 0 || GetStreamSys()->BANKMONITOR_GetHandle(handle, MONITOR_BANK)) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayHistoryUpdate__9cSSXAudio);
#ifdef SKIP_ASM
// Goes through the history once: entries whose sound has ended are dropped, entries whose time has not come
// (or that have no time) go back on the end, and the others are dropped, stopping the sound if they ask for it.
void cSSXAudio::PlayHistoryUpdate()
{
    int count = mPlayHistory.Used() / 5;
    for (int i = 0; i < count; i++) {
        int instance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int time = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        int mesh = mPlayHistory.Pop();
        if (handle < 0) {
            continue;
        }
        if (handle != 0 && !GetStreamSys()->BANKMONITOR_GetHandle(handle, MONITOR_BANK)) {
            continue;
        }
        if (GetStreamSys()->mCounter < time) {
            mPlayHistory.Push(instance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
            mPlayHistory.Push(mesh);
        } else if (time == -1) {
            mPlayHistory.Push(instance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
            mPlayHistory.Push(mesh);
        } else if (stop) {
            GetStreamSys()->BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayHistoryAdd__9cSSXAudioiiiii);
#ifdef SKIP_ASM
// Adds an entry, first dropping (and stopping) the oldest when the history is full.
void cSSXAudio::PlayHistoryAdd(int Ptr, int Handle, int Time, int Looping, int Hull)
{
    if (mPlayHistory.Full()) {
        mPlayHistory.Pop();
        GetStreamSys()->BANKMONITOR_StopHandle(mPlayHistory.Pop(), 0.0f, MONITOR_BANK);
        mPlayHistory.Pop();
        mPlayHistory.Pop();
        mPlayHistory.Pop();
    }
    mPlayHistory.Push(Ptr);
    mPlayHistory.Push(Handle);
    mPlayHistory.Push(Time);
    mPlayHistory.Push(Looping);
    mPlayHistory.Push(Hull);
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayHistoryUpdateTime__9cSSXAudioiii);
#ifdef SKIP_ASM
// Gives the history entries of this instance and mesh a new time.
void cSSXAudio::PlayHistoryUpdateTime(int instance, int time, int mesh)
{
    int count = mPlayHistory.Used(); // as retail: not divided by the 5 words of an entry
    for (int i = 0; i < count; i++) {
        int entryInstance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int entryTime = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        int entryMesh = mPlayHistory.Pop();
        if (instance == entryInstance && mesh == entryMesh) {
            entryTime = time;
        }
        mPlayHistory.Push(entryInstance);
        mPlayHistory.Push(handle);
        mPlayHistory.Push(entryTime);
        mPlayHistory.Push(stop);
        mPlayHistory.Push(entryMesh);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayHistoryTimeout__9cSSXAudioi);
#ifdef SKIP_ASM
// Drops the history entries of this instance, stopping the sounds that ask for it.
void cSSXAudio::PlayHistoryTimeout(int instance)
{
    int count = mPlayHistory.Used(); // as retail: not divided by the 5 words of an entry
    for (int i = 0; i < count; i++) {
        int entryInstance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int entryTime = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        int entryMesh = mPlayHistory.Pop();
        if (instance == entryInstance) {
            if (stop) {
                GetStreamSys()->BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
            }
            continue;
        }
        mPlayHistory.Push(entryInstance);
        mPlayHistory.Push(handle);
        mPlayHistory.Push(entryTime);
        mPlayHistory.Push(stop);
        mPlayHistory.Push(entryMesh);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", CollisionSound__9cSSXAudioPC6cRiderP15tInstanceRecordi);
#ifdef SKIP_ASM
// A rider hit an instance with sounds: if the camera is within 100 and this mesh hasn't sounded recently, plays
// the mesh's sound (or the first one) at a volume from the rider's speed, and remembers it for 1000 ticks.
void cSSXAudio::CollisionSound(const cRider* Rider, tInstanceRecord* pInst, int CollisionHull)
{
    if (!pInst->m_pInstanceAudio) {
        return;
    }
    cRider* being = const_cast<cRider*>(Rider);
    if (CameraInRange(being->getPosition(), 100.0f) < 0) {
        return;
    }
    if (PlayHistoryExists(reinterpret_cast<int>(pInst), CollisionHull)) {
        return;
    }
    int vol = (int)TABLE_Scale(0, ~being->getVelocity());
    tInstanceAudioData* data = pInst->m_pInstanceAudio->m_pAudioData;
    if (vol >= 128) {
        vol = 127;
    }
    if (vol <= -1) {
        vol = 0;
    }
    int* sounds = reinterpret_cast<int*>(data->Unknown08);
    if (CollisionHull >= data->NumUnknown00) {
        CollisionHull = 0;
    }
    if (sounds[CollisionHull]) {
        sounds = &sounds[CollisionHull];
    }
    int handle = gWorldTriggerManager->HandleCollision(reinterpret_cast<int>(pInst), *sounds, Rider, vol);
    if (handle < 0) {
        return;
    }
    PlayHistoryAdd(reinterpret_cast<int>(pInst), handle, GetStreamSys()->mCounter + 1000, 0, CollisionHull);
}
#endif

INCLUDE_ASM("sound/ssxSFX", Wipeout__9cSSXAudioP6cRiderf);
#ifdef SKIP_ASM
// The rider being listened to wiped out: the crowd reacts to how much boost was lost.
void cSSXAudio::Wipeout(cRider* Rider, float PowerupLost)
{
    int viewport = -1;
    if (ReplayMode()) {
        viewport = 0;
    } else if (Rider->isLocalHuman()) {
        viewport = Rider->ViewIndex;
    }
    if (GetFocusRider(viewport) == Rider) {
        if (EA::Math::fAbs(PowerupLost) <= 0.0f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_StopAnticipate(viewport);
        } else if (EA::Math::fAbs(PowerupLost) < 0.25f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayFall(0, viewport);
        } else if (EA::Math::fAbs(PowerupLost) < 0.65f) {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayFall(1, viewport);
        } else {
            reinterpret_cast<cCrowdSys*>(this)->CROWD_PlayFall(2, viewport);
        }
        ResetMusicLevel(Rider);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutStart__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cSSXAudio::WipeoutStart(cRider* rider) {}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutHit__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A wiping-out rider hit the ground: when the rider is a local human or a camera is in range, a hit sound with
// the volume from the rider's last landing speed; powder snow has its own sound, anything else one of three
// random ones. The two powder tests share one body but read the surface in two ways: written on one
// expression GCC folds them into a range test, which retail doesn't have.
void cSSXAudio::WipeoutHit(cRider* Rider)
{
    if (Rider->isComputer() || !Rider->isLocal()) {
        if (CameraInRange(Rider->getPosition(), 100.0f) < 0) {
            return;
        }
    }
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol4,
        },
    };
    int vol = (int)TABLE_Scale(&volTable, Rider->LastLandSpeed);
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int bank = 0;
    int patch;
    eSurfaceType surface = Rider->SurfaceType;
    if (surface == eST_Snow_Powder || Rider->SurfaceType == eST_Snow_DeepPowder) {
        bank = 10;
        patch = 9;
    } else {
        patch = (GetStreamSys()->SndRand() & 0x7FFF) * 3 / 0x7FFFu + 0x30;
    }
    bool twoPlayer = false;
    if (Rider->isLocalHuman()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
    }
    static_cast<cBankSys*>(this)->SFX_Begin(bank, patch);
    GetStreamSys()->OPTS_Vol(vol);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
    GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
    if (twoPlayer) {
        GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
        GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
    }
    SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutSlideStart__9cSSXAudioP15cWipeoutControl);
#ifdef SKIP_ASM
// The wipeout slide's play callback (a pointer to member kept in .sdata).
extern tSndPlayCallback D_004A36B0[];

// Starts the rider's wipeout slide loop, unless one is playing. Riders that aren't local humans' own need a
// camera within 100 units. The volume follows the landing speed.
void cSSXAudio::WipeoutSlideStart(cWipeoutControl* Rider)
{
    if (Rider->GetWipeoutSlideHandle() >= 0) {
        return;
    }
    if (Rider->isComputer() || !Rider->isLocal()) {
        if (CameraInRange(Rider->getPosition(), 100.0f) < 0) {
            return;
        }
    }
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol4,
        },
    };
    int vol = (int)TABLE_Scale(&volTable, Rider->LastLandSpeed);
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch = 0x33; // the PSP uses 0x54
    bool twoPlayer = false;
    if (Rider->isLocalHuman()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
    }
    static_cast<cBankSys*>(this)->SFX_Begin(0, patch);
    GetStreamSys()->OPTS_Vol(vol);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    GetStreamSys()->OPTS_Position(Rider->getPositionPointer());
    GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
    GetStreamSys()->OPTS_Ptr(Rider);
    GetStreamSys()->OPTS_Callback(D_004A36B0[0]);
    GetStreamSys()->OPTS_CloseOnEnd(false);
    if (twoPlayer) {
        GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
        GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
    }
    Rider->SetWipeoutSlideHandle(SFX_End());
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleWipeoutSlide__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cSSXAudio::HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time)
{
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutSlideEnd__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Fades out the rider's wipeout slide sound.
void cSSXAudio::WipeoutSlideEnd(cRider* Rider)
{
    if (Rider->mWipeoutSlideHandle >= 0) {
        cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(Rider->mWipeoutSlideHandle, 0.75f, MONITOR_BANK);
        Rider->mWipeoutSlideHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutTumbleStart__9cSSXAudioP15cWipeoutControl);
#ifdef SKIP_ASM
// Starts a wiping-out rider's tumble sound (unless one is already playing) when the rider is a local human or a
// camera is in range; its volume comes from the rider's last landing speed and HandleWipeoutTumble updates it.
void cSSXAudio::WipeoutTumbleStart(cWipeoutControl* Rider)
{
    if (Rider->mWipeoutTumbleHandle >= 0) {
        return;
    }
    if (Rider->isComputer() || !Rider->isLocal()) {
        if (CameraInRange(Rider->getPosition(), 100.0f) < 0) {
            return;
        }
    }
    AudioTable volTable = {
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitSpeed4,
        },
        {
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol0,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol1,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol2,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol3,
            cfm_sav::Audio_SFX_Wipeout_Hit_kWipeoutHitVol4,
        },
    };
    int vol = (int)TABLE_Scale(&volTable, Rider->LastLandSpeed);
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int bank = 0;
    int patch = 0x34;
    bool twoPlayer = false;
    if (Rider->isLocalHuman()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            twoPlayer = ReplayMode() == 0;
        }
    }
    static_cast<cBankSys*>(this)->SFX_Begin(bank, patch);
    GetStreamSys()->OPTS_Vol(vol);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
    GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
    GetStreamSys()->OPTS_Ptr(Rider);
    GetStreamSys()->OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cSSXAudio::HandleWipeoutTumble));
    GetStreamSys()->OPTS_CloseOnEnd(false);
    if (twoPlayer) {
        GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
        GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = Rider->ViewIndex;
    }
    Rider->mWipeoutTumbleHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleWipeoutTumble__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cSSXAudio::HandleWipeoutTumble(cBankMonitorInstance* Inst, float Time)
{
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutTumbleEnd__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Fades out the rider's wipeout tumble sound.
void cSSXAudio::WipeoutTumbleEnd(cRider* Rider)
{
    if (Rider->mWipeoutTumbleHandle >= 0) {
        cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(Rider->mWipeoutTumbleHandle, 0.75f, MONITOR_BANK);
        Rider->mWipeoutTumbleHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", WipeoutEnd__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cSSXAudio::WipeoutEnd(cRider* rider) {}
#endif

INCLUDE_ASM("sound/ssxSFX", WorldSound__9cSSXAudioP15tInstanceRecordi);
#ifdef SKIP_ASM
// Plays a world object's sound at the object, unless it played in the last moments. The sound number picks
// the bank: under 100 bank 2, 100-149 bank 8, 150-199 bank 9, the rest bank 4.
void cSSXAudio::WorldSound(tInstanceRecord* pInst, int Patch)
{
    if (Patch == 0) {
        return;
    }
    if (Patch == 102) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getLocation()->locationID == kLOCATION_ARA1) {
            return;
        }
    }
    if (mLoadScreenLoopHandle >= 0) {
        return;
    }
    if (PlayHistoryExists(reinterpret_cast<int>(pInst), 0)) {
        return;
    }
    int maxVol = 80;
    t4Vector pos = pInst->m_fmTransform.getOffset();
    int bank = 2;
    int patch;
    if (Patch < 100) {
        patch = Patch;
    } else if (Patch < 150) {
        patch = Patch - 100;
        bank = 8;
    } else if (Patch < 200) {
        patch = Patch - 150;
        bank = 9;
    } else {
        patch = Patch - 200;
        bank = 4;
    }
    static_cast<cBankSys*>(this)->SFX_Begin(bank, patch);
    GetStreamSys()->OPTS_Vol(127);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    GetStreamSys()->OPTS_Position(&pos);
    GetStreamSys()->OPTS_StaticPos();
    GetStreamSys()->OPTS_Radius(300.0f, -1.0f);
    GetStreamSys()->OPTS_Viewport(GetClosestCamera(&pos));
    GetStreamSys()->OPTS_MapToMaxVol(maxVol);
    int handle = SFX_End();
    PlayHistoryAdd(reinterpret_cast<int>(pInst), handle, GetStreamSys()->mCounter + 50, 0, 0);
}
#endif

INCLUDE_ASM("sound/ssxSFX", AttachSound__9cSSXAudioP15tInstanceRecordii);
#ifdef SKIP_ASM
// Attaches a looping bank sound to a world instance (at its root transform, one of its animated meshes, or
// its own transform), replacing the same sound already on it. Sound ids pick the bank in ranges of 50-100
// as in the play-at-instance sounds above.
void cSSXAudio::AttachSound(tInstanceRecord* pInst, int Patch, int Mesh)
{
    if (Patch == 0) {
        return;
    }
    if (Patch == 102) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getLocation()->locationID == kLOCATION_ARA1) {
            return;
        }
    }
    if (mLoadScreenLoopHandle >= 0) {
        return;
    }
    if (pInst->m_pActiveNode == 0) {
        return;
    }
    int i;
    for (i = 0; i < 30; i++) {
        if (AttachedSounds[i].used == true && AttachedSounds[i].inst == pInst && AttachedSounds[i].patch == Patch) {
            GetStreamSys()->BANKMONITOR_StopHandle(AttachedSounds[i].handle, 0.0f, MONITOR_BANK);
            AttachedSounds[i].used = false;
            break;
        }
    }
    for (i = 0; i < 30; i++) {
        if (!AttachedSounds[i].used) {
            AttachedSounds[i].used = true;
            break;
        }
    }
    if (i == 30) {
        return;
    }
    AttachedSounds[i].inst = pInst;
    if (Mesh == -1) {
        AttachedSounds[i].pos = pInst->m_pActiveNode->getRootTransform()->getOffset();
    } else if (pInst->m_pActiveNode->hasAnimMats()) {
        AttachedSounds[i].pos = pInst->m_pActiveNode->getAnimMat(Mesh)->getOffset();
    } else {
        AttachedSounds[i].pos = pInst->m_fmTransform.getOffset();
    }
    AttachedSounds[i].mesh = Mesh;
    int bank;
    int patch;
    if (Patch < 100) {
        bank = 2;
        patch = Patch;
    } else if (Patch < 150) {
        bank = 8;
        patch = Patch - 100;
    } else if (Patch < 200) {
        bank = 9;
        patch = Patch - 150;
    } else {
        bank = 4;
        patch = Patch - 200;
    }
    AttachedSounds[i].patch = Patch;
    float radius = 300.0f;
    int maxVol = 80;
    if (Patch == 201) {
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace));
        if (race->getLocation()->locationID == kLOCATION_ABA1) {
            radius = 400.0f;
            maxVol = 50;
        }
    }
    static_cast<cBankSys*>(this)->SFX_Begin(bank, patch);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    GetStreamSys()->OPTS_Position(&AttachedSounds[i].pos);
    GetStreamSys()->OPTS_Radius(radius, -1.0f);
    GetStreamSys()->OPTS_MapToMaxVol(maxVol);
    AttachedSounds[i].handle = SFX_End();
}
#endif

INCLUDE_ASM("sound/ssxSFX", DetachSound__9cSSXAudioP15tInstanceRecordii);
#ifdef SKIP_ASM
// Stops the sound attached to the instance. mesh is not looked at.
void cSSXAudio::DetachSound(tInstanceRecord* pInst, int Patch, int Mesh)
{
    for (int i = 0; i < 30; i++) {
        if (AttachedSounds[i].used == true && AttachedSounds[i].inst == pInst && AttachedSounds[i].patch == Patch) {
            GetStreamSys()->BANKMONITOR_StopHandle(AttachedSounds[i].handle, 0.0f, MONITOR_BANK);
            AttachedSounds[i].used = false;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", InitAttachedSounds__9cSSXAudio);
#ifdef SKIP_ASM
// Marks every attached sound slot free.
void cSSXAudio::InitAttachedSounds()
{
    int i;

    for (i = 29; i >= 0; i--) {
        AttachedSounds[i].used = false;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateAttachedSounds__9cSSXAudio);
#ifdef SKIP_ASM
// Moves each attached sound with its instance (or the mesh it is attached to); a sound whose instance has
// no active node any more is stopped.
void cSSXAudio::UpdateAttachedSounds()
{
    for (int i = 0; i < 30; i++) {
        if (AttachedSounds[i].used == true) {
            cInstanceNode* node = AttachedSounds[i].inst->m_pActiveNode;
            if (node == 0) {
                GetStreamSys()->BANKMONITOR_StopHandle(AttachedSounds[i].handle, 0.0f, MONITOR_BANK);
                AttachedSounds[i].used = false;
            } else {
                if (AttachedSounds[i].mesh == -1) {
                    AttachedSounds[i].pos = node->getRootTransform()->getOffset();
                } else if (node->hasAnimMats()) {
                    AttachedSounds[i].pos =
                        AttachedSounds[i].inst->m_pActiveNode->getAnimMat(AttachedSounds[i].mesh)->getOffset();
                } else {
                    AttachedSounds[i].pos = AttachedSounds[i].inst->m_fmTransform.getOffset();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", ResetAttachedSounds__9cSSXAudio);
#ifdef SKIP_ASM
// Stops every attached sound.
void cSSXAudio::ResetAttachedSounds()
{
    for (int i = 0; i < 30; i++) {
        if (AttachedSounds[i].used == true) {
            GetStreamSys()->BANKMONITOR_StopHandle(AttachedSounds[i].handle, 0.0f, MONITOR_BANK);
            AttachedSounds[i].used = false;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", Punch__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
// A punch thrown by or at a local human, played at the puncher unless one played in the last moments.
void cSSXAudio::Punch(cRider* Rider, cRider* Opponent)
{
    if (Rider->isLocalHuman() || Opponent->isLocalHuman()) {
        if (!PlayHistoryExists(5, 0)) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 90);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
            GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
            GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
            int slot = SFX_End();
            PlayHistoryAdd(5, slot, GetStreamSys()->mCounter + 50, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", RiderCollision__9cSSXAudioP6cRiderT1);
#ifdef SKIP_ASM
// Two riders hit each other near a camera, one of them a local human: played at the first rider, as loud as
// their speeds add up to, unless one played in the last moments.
void cSSXAudio::RiderCollision(cRider* Rider, cRider* Opponent)
{
    float range = 100.0f;
    if (CameraInRange(Rider->getPosition(), range) < 0) {
        return;
    }
    if (!InCameraView(Rider->getPosition(), range)) {
        return;
    }
    if (Rider->isLocalHuman() || Opponent->isLocalHuman()) {
        if (!PlayHistoryExists(7, 0)) {
            int patch = 54;
            int speed = (int)~(Rider->getVelocity() + Opponent->getVelocity());
            int vol = (int)TABLE_Scale(1, speed);
            static_cast<cBankSys*>(this)->SFX_Begin(0, patch);
            GetStreamSys()->OPTS_Vol(vol);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
            GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
            GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
            GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
            int slot = SFX_End();
            PlayHistoryAdd(7, slot, GetStreamSys()->mCounter + 50, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", WallCollision__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human hit a wall: played at the rider, unless one played in the last moments.
void cSSXAudio::WallCollision(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        if (!PlayHistoryExists(6, 0)) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 54);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
            GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
            GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
            GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
            int slot = SFX_End();
            PlayHistoryAdd(6, slot, GetStreamSys()->mCounter + 50, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", KnockdownSFX__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// The delayed callback (a cController member; not identified). Eight bytes of constant data.
extern int (cController::*D_004A3678[])(cController&, cMonitorInstance*);

void cSSXAudio::KnockdownSFX(cRider* pRider)
{
    if (pRider->isLocalHuman()) {
        GetStreamSys()->MONITOR_Create(250, D_004A3678[0], GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0), 0,
                                      0x72, 0x7F, 0);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", TurboUseCheck__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// The turbo monitor's callback: always keeps the instance.
int cSSXAudio::TurboUseCheck(cMonitorInstance* Inst)
{
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSFX", TurboOn__9cSSXAudioP6cRiderb);
#ifdef SKIP_ASM
// A local human's turbo came on: starts the looping turbo sound if it isn't running, and plays the start
// sound when asked to.
void cSSXAudio::TurboOn(cRider* Rider, bool JustOn)
{
    if (ReplayMode()) {
        return;
    }
    if (Rider->isLocalHuman()) {
        GetStreamSys()->MONITOR_DestroyAll(
            reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
        int loopPatch = 122;
        if (mTurboRef == 0) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, loopPatch);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
            mTurboHandle = SFX_End();
        }
        if (JustOn) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 74);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
            SFX_End();
        }
        mTurboRef++;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", TurboOff__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Stops the turbo sound once the last local human's turbo ends.
void cSSXAudio::TurboOff(cRider* Rider)
{
    if (ReplayMode()) {
        return;
    }
    if (!Rider->isLocalHuman()) {
        return;
    }
    if (--mTurboRef > 0) {
        return;
    }
    if (mTurboRef == 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
    }
    mTurboRef = 0;
}
#endif

INCLUDE_ASM("sound/ssxSFX", TurboDeny__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human asked for turbo with none left: drops the turbo monitor and plays the deny sound.
void cSSXAudio::TurboDeny(cRider* Rider)
{
    if (ReplayMode()) {
        return;
    }
    if (Rider->isLocalHuman()) {
        GetStreamSys()->MONITOR_DestroyAll(
            reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
        static_cast<cBankSys*>(this)->SFX_Begin(0, 108);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", MaxPowerEvent__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human reached an uber state: plays the sound after a delay, queues the speech for the state, and
// restarts the turbo use check if no turbo is on.
void cSSXAudio::MaxPowerEvent(cRider* Rider)
{
    if (ReplayMode()) {
        return;
    }
    if (!Rider->isLocalHuman()) {
        return;
    }
    if (Rider->isPastFinishLine()) {
        return;
    }
    GetStreamSys()->MONITOR_Create(400, D_004A3678[0], GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0), 0,
                                  0x6B, 0x7F, 0);
    if (Rider->UberState == eUS_SuperUberMax) {
        PlayFinishSpeech(Rider, 16);
    } else if (Rider->UberState >= eUS_SuperUberCapable) {
        PlayFinishSpeech(Rider, 8);
    } else {
        PlayFinishSpeech(Rider, 4);
    }
    GetStreamSys()->MONITOR_DestroyAll(
        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
    if (mTurboRef == 0) {
        GetStreamSys()->MONITOR_Create(
            3000, reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck),
            Rider, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", LoseMaxPowerEvent__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human's uber state ran out: plays the sound, unless the game is paused or not in the race state.
void cSSXAudio::LoseMaxPowerEvent(cRider* Rider)
{
    if (ReplayMode()) {
        return;
    }
    if (Rider->isLocalHuman()) {
        bool play = true;
        if (Rider->isPastFinishLine()) {
            play = false;
        }
        if (cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI()) {
            play = false;
        }
        if (cAudioInterface::getGame()->mCurrentStateID != kGFSM_Riding) {
            play = false;
        }
        if (play) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 105);
            GetStreamSys()->OPTS_Vol(127);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
            SFX_End();
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UberRailDeny__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human tried an uber rail trick they can't do: plays the deny sound.
void cSSXAudio::UberRailDeny(cRider* Rider)
{
    if (ReplayMode()) {
        return;
    }
    if (Rider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 108);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", ChangePosition__9cSSXAudioP6cRiderN21ii);
#ifdef SKIP_ASM
// A local human (or the rider being watched) changed race position: plays the position sound when the rider
// took the lead, and the pass speech for whoever was passed.
void cSSXAudio::ChangePosition(cRider* Rider, cRider* pPrevPosRider, cRider* pNextPosRider, int OldPos, int NewPos)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGameMode != kGAMEMODE_RACE) {
        if (!IsRivalTimeEvent()) {
            return;
        }
    }
    if (cAudioInterface::getGame()->mCurrentStateID != kGFSM_Riding) {
        return;
    }
    if (!Rider->isLocalHuman()) {
        if (GetFocusRider(-1) != Rider) {
            return;
        }
    }
    // Retail reads the player count before it asks for the AI again.
    int riders = cAudioInterface::getAI()->getNumPlayers();
    riders += cAudioInterface::getAI()->NumberOfComputersAllocated;
    if (riders < 2) {
        return;
    }
    if (NewPos == 0 && !PlayHistoryExists(1, 0) && !ReplayMode()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 109);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        int slot = SFX_End();
        PlayHistoryAdd(1, slot, GetStreamSys()->mCounter + 200, 0, 0);
    }
    if (NewPos < OldPos) {
        if (pPrevPosRider) {
            PositionChangeSpeech(Rider, pPrevPosRider);
        }
    } else {
        if (pNextPosRider) {
            PositionChangeSpeech(pNextPosRider, Rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayerResetEvent__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A rider was put back on the track: plays the reset sound for a local human and ends the rider's wipeout
// and turbo sounds.
void cSSXAudio::PlayerResetEvent(cRider* pRider)
{
    if (pRider->isLocalHuman()) {
        if (!ReplayMode()) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 123);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
            SFX_End();
        }
    }
    WipeoutSlideEnd(pRider);
    WipeoutTumbleEnd(pRider);
    if (mTurboRef > 0) {
        TurboOff(pRider);
    }
    if (pRider == GetFocusRider(-1)) {
        ResetMusicLevel(pRider);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", Tweak__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human tweaked a grab.
void cSSXAudio::Tweak(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 119);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PointsEvent__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
// A local human's trick points changed: plays the points sound each time the count passes a hundred.
void cSSXAudio::PointsEvent(cRider* pRider, int Points)
{
    if (ReplayMode()) {
        return;
    }
    if (pRider->isLocalHuman()) {
        int value = Points % 100;
        if (value < mPointsLastValue) {
            SNDSYS_entercritical();
            bool over = SNDover(mPointsEventHandle) != 0;
            SNDSYS_leavecritical();
            if (!over) {
                GetStreamSys()->BANKMONITOR_StopHandle(mPointsEventHandle, 0.0f, MONITOR_BANK);
            }
            static_cast<cBankSys*>(this)->SFX_Begin(0, 77);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
            mPointsEventHandle = SFX_End();
        }
        mPointsLastValue = value;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", BoostBar__9cSSXAudioP6cRiderff);
#ifdef SKIP_ASM
void cSSXAudio::BoostBar(cRider* pRider, float PreviousValue, float AddingValue)
{
    bool localHuman = pRider->Human && pRider->Local;
    if (localHuman) {
        mBoostBarPitchMult[pRider->ViewIndex] = 0x1000;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateBoostBar__9cSSXAudio);
#ifdef SKIP_ASM
// The boost bar's rising tick (a monitor callback pointer to member in .sdata).
extern int (cController::*D_004A36C0[])(cController&, cMonitorInstance*);

// For each local human rider: ticks as the boost bar fills past each tenth (each tick a semitone-ish step
// higher, per view), and counts down the last seconds of uber time with a beep on each whole second, and
// on each half second in the last two, while the race runs unpaused.
void cSSXAudio::UpdateBoostBar()
{
    if (ReplayMode()) {
        return;
    }
    cBE::getBE()->getInterface(kInt_Newrace);
    int count = 1;
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
        count = 2;
    }
    for (int i = 0; i < count; i++) {
        if (!cAudioInterface::getAI()->getRider(i)->isLocalHuman()) {
            continue;
        }
        cRider* rider = cAudioInterface::getAI()->getRider(i);
        int bar = (int)EA::Math::fFloor(rider->getMetrix()->getHUDfx(6)->getAnimPercent() * 10.0f);
        if (mBoostBarPreviousValue[i] < bar && bar > 0) {
            GetStreamSys()->MONITOR_Create(150, D_004A36C0[0], GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0),
                                           0, 0x65, 0x7F, mBoostBarPitchMult[rider->ViewIndex]);
            mBoostBarPitchMult[rider->ViewIndex] += 0x100;
        }
        mBoostBarPreviousValue[i] = bar;
        int uber = (int)EA::Math::fFloor(rider->UberStateSec * 2.0f);
        if (uber > 0 && uber == mUberSecPreviousValue[i] - 1 && uber < 13 && ((uber & 1) == 0 || uber < 5)) {
            bool play = true;
            if (rider->isPastFinishLine()) {
                play = false;
            }
            if (cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI()) {
                play = false;
            }
            if (cAudioInterface::getGame()->getCurrentState() != kGFSM_Riding) {
                play = false;
            }
            if (play) {
                static_cast<cBankSys*>(this)->SFX_Begin(0, 0x68); // the PSP uses 0x93
                GetStreamSys()->OPTS_Vol(127);
                GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
                SFX_End();
            }
        }
        mUberSecPreviousValue[i] = uber;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", StartUberSpin__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human started an uber spin: restarts the looping spin sound.
void cSSXAudio::StartUberSpin(cRider* pRider)
{
    if (ReplayMode()) {
        return;
    }
    if (pRider->isLocalHuman()) {
        if (mUberSpinHandle != -1) {
            GetStreamSys()->BANKMONITOR_StopHandle(mUberSpinHandle, 0.0f, MONITOR_BANK);
        }
        static_cast<cBankSys*>(this)->SFX_Begin(0, 102);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        mUberSpinHandle = SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", EndUberSpin__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Stops the uber spin loop (for the local human rider, or unconditionally without one).
void cSSXAudio::EndUberSpin(cRider* pRider)
{
    if (pRider == 0 || pRider->isLocalHuman()) {
        if (mUberSpinHandle != -1) {
            GetStreamSys()->BANKMONITOR_StopHandle(mUberSpinHandle, 0.0f, MONITOR_BANK);
            mUberSpinHandle = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", LandedUberTrick__9cSSXAudioP6cRiderii);
#ifdef SKIP_ASM
// A local human landed uber tricks: plays the sound, and queues the speech when the total reaches four.
void cSSXAudio::LandedUberTrick(cRider* pRider, int iNum, int iPrevious)
{
    if (ReplayMode()) {
        return;
    }
    if (pRider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 103);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
        int total = iPrevious + iNum;
        if (iPrevious < 4 && total >= 4) {
            if (total < 9) {
                ArcadeUberSpeech(pRider, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateLandedUber__9cSSXAudio);
#ifdef SKIP_ASM
// Plays speech 2 when the focus rider reaches the top uber level while riding (not right after the focus moved
// to another view).
void cSSXAudio::UpdateLandedUber()
{
    if (ReplayMode()) {
        return;
    }
    cRider* rider = GetFocusRider(-1);
    if (rider->ViewIndex == mLastUberView) {
        if (rider->UberState == eUS_SuperUberMax && mLastUberState != eUS_SuperUberMax
            && cAudioInterface::getGame()->getCurrentState() == kGFSM_Riding) {
            ArcadeUberSpeech(rider, 2);
        }
    } else {
        mLastUberView = rider->ViewIndex;
    }
    mLastUberState = rider->UberState;
}
#endif

INCLUDE_ASM("sound/ssxSFX", LandedMonsterCombo__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Passes a local human rider on to ArcadeUberSpeech with 8.
void cSSXAudio::LandedMonsterCombo(cRider* pRider)
{
    if (pRider->isLocalHuman()) {
        ArcadeUberSpeech(pRider, 8);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", LoadTriggerBank__9cSSXAudioPcRi);
#ifdef SKIP_ASM
extern const char D_004A36C8[]; // ".bnk"
extern const char D_004A3590[]; // "data/"
extern const char D_004A35A8[]; // ""
extern const char D_00482DC8[]; // "%s%s%s%s"

// The case order and returns come from the GameCube build, whose copy compiles to identical code from this source with CodeWarrior.
// Loads the named bank from the world bank folder into bank 3; returns 1 once it is loaded, else -1.
int cSSXAudio::LoadTriggerBank(char* name, int& bank)
{
    bank = 3;
    if (strcmp(name, mUsedBank)) {
        switch (GetStreamSys()->mBank[bank].mBankStatus) {
        case EMPTY:
        case USED:
            mUsedBank[0] = D_004A35A8[0];
            GetStreamSys()->BANK_UnLoad(bank);
            break;
        case LOADING:
            return -1;
        }
    }
    switch (GetStreamSys()->mBank[bank].mBankStatus) {
    case USED:
        return 1;
    case LOADING:
        return -1;
    case EMPTY: {
        char path[200];
        strcpy(mUsedBank, name);
        sprintf(path, D_00482DC8, D_004A3590, mSwapBasePath, name, D_004A36C8);
        GetStreamSys()->BANK_AsyncLoad(bank, path, 0x100);
        return -1;
    }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/ssxSFX", SwapBankStopped__9cSSXAudioPc);
#ifdef SKIP_ASM
void cSSXAudio::SwapBankStopped(char* SwapBank) {}
#endif

INCLUDE_ASM("sound/ssxSFX", BindingsOn__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human's bindings sounds (patches 80 to 82), played at the rider.
void cSSXAudio::BindingsOn(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 80);
        GetStreamSys()->OPTS_Vol(127);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", BindingsOff__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::BindingsOff(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 81);
        GetStreamSys()->OPTS_Vol(127);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UndoBindings__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::UndoBindings(cRider* Rider)
{
    if (Rider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 82);
        GetStreamSys()->OPTS_Vol(127);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
        GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(Rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", CountdownStart__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::CountdownStart() {}
#endif

INCLUDE_ASM("sound/ssxSFX", CountdownBeep__9cSSXAudioi);
#ifdef SKIP_ASM
// One beep of the start countdown. At 3 the menu music starts fading out; at 1 the race music is picked and
// started.
void cSSXAudio::CountdownBeep(int beep)
{
    if (ReplayMode()) {
        return;
    }
    static_cast<cBankSys*>(this)->SFX_Begin(0, 78);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
    SFX_End();
    if (beep == 3) {
        int state = GetMusicSys()->MUSIC_GetState();
        if (state == 0xC9 || state == 1 || state == 2 || state == 3) {
            if (Unknown627C) {
                GetMusicSys()->MUSIC_FadeOut(2.0f);
            }
        }
    }
    if (beep == 1) {
        int state = GetMusicSys()->MUSIC_GetState();
        if (!GetMusicSys()->mSongPlaying || state == 0xC9 || state == 1 || state == 2 || state == 3) {
            if (Unknown627C) {
                PickRandomSong();
                StartEventMusic(0, 0, -1, 0);
                GetMusicSys()->MUSIC_Pause();
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", CountdownGateDrop__9cSSXAudio);
#ifdef SKIP_ASM
// The start gate drops: plays the gate sounds, starts the event's music and picks the opening speech.
void cSSXAudio::CountdownGateDrop()
{
    MUSIC_Resume(GetMusicSys());
    ResetMusicState();
    mEventStartTick = cAudioInterface::getGame()->getAI()->getAITick();
    SFX_Play2D(0, 98);
    if (!ReplayMode()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 94);
        GetStreamSys()->OPTS_Vol(127);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
    }
    if (Unknown627C) {
        GetMusicSys()->MUSIC_EventIfChanged(0);
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (!PlayHistoryExists(0, 0)) {
        if (race->getGamePath() == kGAMEPATH_SINGLEEVENT || race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            StartGateDropSpeech();
        } else if (SSXApp->GameModeMan->bIsLastHeat) {
            PlayPAMedalRunIntro();
            GetSpeechSys()->SPEECH_Choose(0);
            if (IsRaceEvent() || IsSlopestyleEvent()) {
                mPlayDJArtistIntro = 1;
                mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
            }
        } else if (SSXApp->GameModeMan->iHeatNum == 1) {
            mPlayDJArtistIntro = 1;
            mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
        } else if (SSXApp->GameModeMan->iHeatNum == 2) {
            if (IsRaceEvent() || IsSlopestyleEvent()) {
                mPlayDJArtistIntro = 1;
                mArtistIntroSEDValue = GetMusicSys()->MUSIC_GetSongSEDValue();
            }
        }
    }
    if (!Unknown627C) {
        if (!ReplayMode()) {
            Unknown627C = 1;
            GetMusicSys()->MUSIC_EventIfChanged(37);
        } else if (mReplayMusicWasPlaying) {
            GetMusicSys()->MUSIC_EventIfChanged(37);
        }
    }
    PlayHistoryUpdateTime(0, GetStreamSys()->mCounter + 50, 0);
    mGateDropHeat = SSXApp->GameModeMan->iHeatNum;
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateTimedEvent__9cSSXAudio);
#ifdef SKIP_ASM
// In a timed event (with checkpoints), beeps at 10, 8 and 6 seconds left and every second from 4.
void cSSXAudio::UpdateTimedEvent()
{
    if (ReplayMode()) {
        return;
    }
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    if (gameMode == 0) {
        return;
    }
    bool timed = gameMode->isTimed() && !cBERules::getNoCheckPoints();
    if (!timed) {
        return;
    }
    int elapsed = cAudioInterface::getAI()->getRaceTimeElapsed();
    int left = (gameMode->getTimeLimitSec() - elapsed) % 3600;
    if (left <= 0) {
        return;
    }
    if (left != mLastTime && left < 11) {
        if (left == 10 || left == 8 || left == 6 || left < 5) {
            GetStreamSys()->MONITOR_Create(
                0x1C2,
                reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cBankSys::Play2DCallback),
                GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0), 0, 0x4E, 0x7F, 0);
        }
    }
    mLastTime = left;
}
#endif

INCLUDE_ASM("sound/ssxSFX", PauseSFX__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PauseSFX()
{
    if (!mSFXPaused) {
        mSFXPaused = true;
        GetStreamSys()->cMonitor::mPaused = 1;
        GetStreamSys()->BANKMONITOR_Pause();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", ResumeSFX__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResumeSFX()
{
    if (mSFXPaused) {
        mSFXPaused = false;
        GetStreamSys()->BANKMONITOR_Resume();
        GetStreamSys()->cMonitor::mPaused = 0;
        GetStreamSys()->BANKMONITOR_CameraChange();
        gWorldTriggerManager->TouchAllUsed();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayIconSound__9cSSXAudio9eIconTypeP6cRiderf);
#ifdef SKIP_ASM
// A pickup icon was collected (by a local human, when a rider is given). A trick multiplier also queues the
// speech for its size.
void cSSXAudio::PlayIconSound(eIconType icon, cRider* pRider, float multiplier)
{
    if (pRider && !pRider->isLocalHuman()) {
        return;
    }
    int patch = 116;
    if (icon == keIcon_SpeedBoost) {
        patch = 112;
    } else if (icon == keIcon_TrickBoost) {
        patch = 113;
    } else if (icon == keIcon_TrickMultiplier) {
        patch = 117;
    } else if (icon == keIcon_Points) {
        patch = 118;
    }
    static_cast<cBankSys*>(this)->SFX_Begin(0, patch);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
    SFX_End();
    if (icon == keIcon_TrickMultiplier) {
        if (multiplier == 2.0f) {
            ArcadeIconSpeech(pRider, 1);
        } else if (multiplier == 3.0f) {
            ArcadeIconSpeech(pRider, 2);
        } else if (multiplier == 5.0f) {
            ArcadeIconSpeech(pRider, 4);
        } else if (multiplier == 10.0f) {
            ArcadeIconSpeech(pRider, 8);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateTrackBanks__9cSSXAudio);
#ifdef SKIP_ASM
// PSP name (a tweakable there). Retail 0x40A0F5A1; no natural expression found.
static const float kTrackBankFadeTime = cfm_sav::Audio_SFX_kTrackBankFadeTime;

// When the first rider moves onto a patch of another section: starts the tone in the first 22 sections, and
// otherwise fades out the tone and the sounds of the two attached banks.
void cSSXAudio::UpdateTrackBanks()
{
    cRider* rider = cAudioInterface::getAI()->getRider(0);
    tResourceID rid = rider->PatchRID;
    if (rid == tResourceID::Invalid()) {
        return;
    }
    if (rid.m_bfRID.m_uiSectionID == mLastPatchRID.m_bfRID.m_uiSectionID) {
        return;
    }
    mLastPatchRID = rid;
    if (rider->SectionID < 22) {
        StartTone();
    } else {
        StopTone(kTrackBankFadeTime);
        GetStreamSys()->stopBankSounds(8, kTrackBankFadeTime);
        GetStreamSys()->stopBankSounds(9, kTrackBankFadeTime);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", StartTone__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the section's looping tone from the second attached bank, if one is attached.
void cSSXAudio::StartTone()
{
    if (mTrackBankLoaded[1]) {
        static_cast<cBankSys*>(this)->SFX_Begin(9, 0);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
        mToneHandle = SFX_End();
    }
    mPlayingTone = 1;
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateTone__9cSSXAudio);
#ifdef SKIP_ASM
// Stops the tone once its sound has finished.
void cSSXAudio::UpdateTone()
{
    if (!mPlayingTone) {
        return;
    }
    SNDSYS_entercritical();
    bool over = SNDover(mToneHandle) != 0;
    SNDSYS_leavecritical();
    if (over) {
        StopTone(0.0f);
        StartTone();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", StopTone__9cSSXAudiof);
#ifdef SKIP_ASM
void cSSXAudio::StopTone(float FadeTime)
{
    if (!mPlayingTone) {
        return;
    }
    if (mToneHandle >= 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mToneHandle, FadeTime, MONITOR_BANK);
        mToneHandle = -1;
    }
    mPlayingTone = 0;
}
#endif

INCLUDE_ASM("sound/ssxSFX", SetBigChallengeStarting__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::SetBigChallengeStarting()
{
    mBigChallengeStarting = 1;
}
#endif

INCLUDE_RODATA("sound/ssxSFX", D_00482DA0);
#ifdef SKIP_ASM
// Read by WipeoutSlideStart, WipeoutTumbleStart and WipeoutHit.
extern const float D_00482DA0[10] = {100.0f, 800.0f, 1200.0f, 1400.0f, 1600.0f, 127.0f, 127.0f, 127.0f, 127.0f, 127.0f};
#endif

INCLUDE_RODATA("sound/ssxSFX", D_00482DC8);

INCLUDE_ASM("sound/ssxSFX", BigChallengeBegin__9cSSXAudioUi);
#ifdef SKIP_ASM
// Starts a big challenge: ends the first rider's wipeout and uber sounds, and switches the music to the
// challenge's song (or, while the radio is in mode 1 to 3, restarts the radio).
void cSSXAudio::BigChallengeBegin(unsigned int MissionId)
{
    mBigChallengeStarting = 0;
    WipeoutSlideEnd(cAudioInterface::getAI()->getRider(0));
    WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(0));
    EndUberSpin(0);
    if (GetMusicSys()->MUSIC_IsTransitioning()) {
        if (IsMusicModeOn()) {
            GetMusicSys()->MUSIC_Event(8);
        }
        GetMusicSys()->MUSIC_ClearBeatMonitor();
    }
    if (mRadioModeID == 2) {
        return;
    }
    int state = GetMusicSys()->MUSIC_GetState();
    if (state >= 1 && state <= 3) {
        GetStreamSys()->MONITOR_DestroyAll(
            reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::MusicRequestCallback));
        GetStreamSys()->MONITOR_DestroyAll(
            reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::DJIntroCallback));
        GetStreamSys()->MONITOR_DestroyAll(
            reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TryStartRandomSong));
        SetMusicState(0x12);
        PickRandomSong();
        StartEventMusic(0, 0, -1, 0);
        return;
    }
    int event = -1;
    mCurBigChallengeType =
        static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission))->getAudioType(MissionId);
    switch (mCurBigChallengeType) {
    case kAT_None:
        event = -1;
        break;
    case kAT_Stunt:
        event = 0x21;
        break;
    case kAT_Trick:
        event = 0x22;
        break;
    case kAT_Race:
        event = 0x26;
        break;
    case kAT_Bonus:
        event = -1;
        break;
    }
    if (GetMusicSys()->MUSIC_StartLoopBank()) {
        GetMusicSys()->MUSIC_EventIfChanged(event);
        mInBigChallenge = 1;
    }
    GetMusicSys()->MUSIC_ClearBeatMonitor();
}
#endif

INCLUDE_ASM("sound/ssxSFX", BigChallengeComplete__9cSSXAudio);
#ifdef SKIP_ASM
// The mission was completed: ends its music, plays the success sound and queues the rider's speech.
void cSSXAudio::BigChallengeComplete()
{
    if (mInBigChallenge) {
        GetMusicSys()->MUSIC_EventIfChanged(0x27);
        mCurBigChallengeType = kAT_None;
        mInBigChallenge = 0;
    }
    static_cast<cBankSys*>(this)->SFX_Begin(0, 109);
    GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
    SFX_End();
    PlayFinishSpeech(cAudioInterface::getAI()->getRider(0), 1);
}
#endif

INCLUDE_ASM("sound/ssxSFX", BigChallengeFailed__9cSSXAudiob);
#ifdef SKIP_ASM
// Ends a big challenge's sounds (with a cue when it wasn't cancelled).
void cSSXAudio::BigChallengeFailed(bool Quit)
{
    if (!mInBigChallenge) {
        return;
    }
    if (!Quit) {
        MenuSound(keMenuSoundType_IGOverlayPopup);
    }
    WipeoutSlideEnd(cAudioInterface::getAI()->getRider(0));
    WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(0));
    EndUberSpin(0);
    GetMusicSys()->MUSIC_EventIfChanged(0x27);
    mCurBigChallengeType = kAT_None;
    mInBigChallenge = 0;
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandPlantSound__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::HandPlantSound(cRider* pRider)
{
    if (pRider->isLocalHuman()) {
        static_cast<cBankSys*>(this)->SFX_Begin(0, 97);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", Avalanche__9cSSXAudiob);
#ifdef SKIP_ASM
// The avalanche loop's play callback (a pointer to member kept in .sdata).
extern tSndPlayCallback D_004A36D0[];

// Counts the avalanches in progress. The first starts the avalanche loop at the avalanche's average position
// near the focus rider; when the last ends, the loop fades out over 2 seconds and the hit sounds are forgotten.
void cSSXAudio::Avalanche(bool bStart)
{
    if (bStart) {
        if (++mAvalancheInstanceCount == 1) {
            int focus = -1;
            if (ReplayMode()) {
                focus = 0;
            }
            cRider* rider = GetFocusRider(focus);
            mpAvalancheRiderIndex = rider->getAIIndex();
            mAvalancheData = cAvalanche::getAvalancheDataByPosition(t3Vector(rider->getPosition()));
            static_cast<cBankSys*>(this)->SFX_Begin(8, 2);
            GetStreamSys()->OPTS_Vol(GetAvalancheVolume(&mAvalancheData));
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
            GetStreamSys()->OPTS_Position(&mAvalancheData.m_averagePosition);
            GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
            GetStreamSys()->OPTS_Callback(D_004A36D0[0]);
            GetStreamSys()->OPTS_Viewport(GetClosestCamera(rider));
            GetStreamSys()->OPTS_ExternalVol(true);
            mAvalancheLoopHandle = SFX_End();
        }
    } else if (--mAvalancheInstanceCount == 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mAvalancheLoopHandle, 2.0f, MONITOR_BANK);
        GetStreamSys()->BANKMONITOR_DestroyAll(D_004A36D0[0]);
        for (int i = 0; i < 3; i++) {
            mAvalancheHitHandles[i] = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetAvalancheVolume__9cSSXAudioP24tAvalanchePositionalData);
#ifdef SKIP_ASM
// The avalanche loop's volume: louder the nearer and the bigger the avalanche.
int cSSXAudio::GetAvalancheVolume(tAvalanchePositionalData* avalancheData)
{
    float volume = (100.0f - avalancheData->m_distance * 0.01f) * 1.27f * avalancheData->m_averageScale;
    volume = SNDOPTS_MAX(SNDOPTS_MIN((int)(volume * 8.466667f), 127), 0);
    return (int)volume;
}
#endif

INCLUDE_ASM("sound/ssxSFX", HandleAvalanche__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// Keeps the avalanche loop's volume up to date with the avalanche around the listening rider.
void cSSXAudio::HandleAvalanche(cBankMonitorInstance* Inst, float Time)
{
    if (mpAvalancheRiderIndex < cAudioInterface::getAI()->getNumRiders()) {
        cRider* pRider = cAudioInterface::getAI()->getRider(mpAvalancheRiderIndex);
        mAvalancheData = cAvalanche::getAvalancheDataByPosition(t3Vector(pRider->getPosition()));
        Inst->UpdateVol(GetAvalancheVolume(&mAvalancheData));
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", AvalancheGroundHit__9cSSXAudioRC8t4Vector);
#ifdef SKIP_ASM
void cSSXAudio::AvalancheGroundHit(const t4Vector& pPos) {}
#endif

INCLUDE_ASM("sound/ssxSFX", AvalancheObjectHit__9cSSXAudioRC8t4Vector);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cSSXAudio::AvalancheObjectHit(const t4Vector& pos) {}
#endif

INCLUDE_ASM("sound/ssxSFX", BonusSFX__9cSSXAudio);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cSSXAudio::BonusSFX() {}
#endif

INCLUDE_ASM("sound/ssxSFX", ResetWipeoutRecoverHit__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::ResetWipeoutRecoverHit(cRider* pRider)
{
    mLastWipeoutRecoverPercent[pRider->getViewIndex()] = 0.0f;
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayWipeoutRecoverHit__9cSSXAudioP6cRiderf);
#ifdef SKIP_ASM
// A local human's wipeout recovery bar went up: the pitch rises with how full the bar is.
void cSSXAudio::PlayWipeoutRecoverHit(cRider* pRider, float percent)
{
    if (ReplayMode()) {
        return;
    }
    if (pRider->isLocalHuman()) {
        int view = pRider->getViewIndex();
        unsigned short pitch = (int)((percent <? mLastWipeoutRecoverPercent[view]) * 5.0f) * 80 + 0x1000;
        static_cast<cBankSys*>(this)->SFX_Begin(0, 95);
        GetStreamSys()->OPTS_Vol(127);
        GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
        GetStreamSys()->OPTS_PitchMult(pitch);
        SFX_End();
        mLastWipeoutRecoverPercent[view] = percent;
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", PlayWipeoutRecoverFull__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A local human's wipeout recovery bar filled up: played once per recovery.
void cSSXAudio::PlayWipeoutRecoverFull(cRider* pRider)
{
    if (ReplayMode()) {
        return;
    }
    if (pRider->isLocalHuman()) {
        int view = pRider->getViewIndex();
        if (mLastWipeoutRecoverPercent[view] != 1.0f) {
            static_cast<cBankSys*>(this)->SFX_Begin(0, 96);
            GetStreamSys()->OPTS_Vol(127);
            GetStreamSys()->OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0));
            SFX_End();
            mLastWipeoutRecoverPercent[view] = 1.0f;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", StopRiderSounds__9cSSXAudio);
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

INCLUDE_ASM("sound/ssxSFX", OpenSpeechLanguage__9cSSXAudioi);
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
    if (mode == mSpeechLanguage) {
        return;
    }
    if (restart) {
        static_cast<cSpeechSys*>(this)->SPEECH_Deinit();
    }
    int* streamHandle = &mSpeechBigHandle;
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
    mSpeechLanguage = mode;
    if (restart) {
        static_cast<cSpeechSys*>(this)->SPEECH_Init();
        static_cast<cSpeechSys*>(this)->SPEECH_CreateChannel(0, 0, (int)D_004A3568, (int)GetCurrAppliedVolumePtr(keVolumeControl_Character, 0), 1, -1);
    }
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetSpeechVolumeIdentifier__9cSSXAudioiPc);
#ifdef SKIP_ASM
// cSSXAudio's override of the speech system's GetSpeechVolumeIdentifier: speech instance 0 is classed by its
// file name: "DJ_" is the DJ control in game (2) and 11 in the front end, "PA_" the PA (3), "Arcade" 10, anything else
// the character (4). Other instances give -1.
int cSSXAudio::GetSpeechVolumeIdentifier(int channel, char* name)
{
    if (channel == 0) {
        if (name[0] == 'D' && name[1] == 'J' && name[2] == '_') {
            if (cAudioInterface::isInGame()) {
                mSpeechVolumeID = 2;
            } else {
                mSpeechVolumeID = 11;
            }
        } else if (name[0] == 'P' && name[1] == 'A' && name[2] == '_') {
            mSpeechVolumeID = 3;
        } else if (name[0] == 'A' && name[1] == 'r' && name[2] == 'c' && name[3] == 'a' && name[4] == 'd' &&
                   name[5] == 'e') {
            mSpeechVolumeID = 10;
        } else {
            mSpeechVolumeID = 4;
        }
        return mSpeechVolumeID;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/ssxSFX", UpdateSpeechVolume__9cSSXAudioiii);
#ifdef SKIP_ASM
// cSSXAudio's override of the speech system's UpdateSpeechVolume: the applied volume of the control the
// identifier names, for speech instance 0 only; control 2 ducks the music first, control 11 has its own value.
float* cSSXAudio::UpdateSpeechVolume(int channel, int identifier, int unknown2)
{
    if (!channel) {
        if (identifier == 2) {
            DuckToStream(0, cfm_sav::Audio_Speech_kDJDuckMusicTime, cfm_sav::Audio_Speech_kDJDuckMusicLevel);
        }
        if (identifier == 11) {
            return &mFEDJVolume;
        }
        return GetCurrAppliedVolumePtr(static_cast<eVolumeControl>(identifier), unknown2);
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSFX", GetSpeechInstanceBank__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::GetSpeechInstanceBank(int unknown)
{
    if (unknown == 0) {
        return mSpeechVolumeID;
    }
    return -1;
}
#endif

INCLUDE_RODATA("sound/ssxSFX", D_00482DF8);

INCLUDE_RODATA("sound/ssxSFX", D_00482E10);

INCLUDE_RODATA("sound/ssxSFX", D_00482E28);

INCLUDE_RODATA("sound/ssxSFX", D_00482E40);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
float gSpeechRepeatDelay = 30.0f;
#endif
