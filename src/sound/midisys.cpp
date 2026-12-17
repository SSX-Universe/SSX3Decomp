#include "common.h"
#include "sound/crowdsys.h"
#include "snd.h"
#include "sound/midisys.h"

INCLUDE_ASM("sound/midisys", __8cMidiSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cBankSys(maxBanks, mode)
{
    SNDmidiinit();
    Unknown10 = new ("MIDIBANKS", 0, 0) char[0x20];
    gpMidiSys = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    delete[] Unknown10;
    gpMidiSys = 0;
    SNDmidirestore();
}
#endif

INCLUDE_RODATA("sound/midisys", D_00483148);

INCLUDE_ASM("sound/midisys", MIDI_Open__9cCrowdSysiPc);
#ifdef SKIP_ASM
// Opens a level of play options for a MIDI sound and records its bank and data in that level's 8-byte MIDIBANKS
// entry (cMidiSys::Unknown10: the bank, then the data).
void cCrowdSys::MIDI_Open(int bank, char* data)
{
    OPTS_Open();
    *reinterpret_cast<int*>(Unknown10 + mInst * 8) = bank;
    *reinterpret_cast<char**>(Unknown10 + mInst * 8 + 4) = data;
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Play__9cCrowdSys);
#ifdef SKIP_ASM
// The current level's 8-byte MIDIBANKS entry (cMidiSys::Unknown10, filled by MIDI_Open): the bank, then the data.
static inline int& midiBank(cCrowdSys* sys, int inst)
{
    return *reinterpret_cast<int*>(inst * 8 + reinterpret_cast<int>(sys->Unknown10));
}
static inline char*& midiData(cCrowdSys* sys, int inst)
{
    return *reinterpret_cast<char**>(inst * 8 + reinterpret_cast<int>(sys->Unknown10) + 4);
}

// Plays the MIDI sequence of the current play-options level (cMidiSys_PlayMidi in the DevvyDont decomp; name kept
// func_): scales its volume, starts it when its bank is loaded and it has no radius, gives it a MIDI monitor, posts
// its echoes (EchoCallback) and closes the level. Returns the sound handle, or -1.
int cCrowdSys::MIDI_Play()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
    }
    int inst = mInst;
    int handle = -1;
    int bank = BANK_Handle(midiBank(this, inst));
    if (OPTS_GetRadius() == 0.0f && bank >= 0) {
        char* data = midiData(this, inst);
        SNDSYS_entercritical();
        handle = SNDMIDI_play(OPTS_Current(), reinterpret_cast<int>(data), bank, -1);
        SNDSYS_leavecritical();
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_MIDI);
    if (monitor) {
        monitor->SetMIDI(reinterpret_cast<int>(midiData(this, inst)), bank);
    }
    cDelayOpts* delay = OPTS_GetDelay();
    if (delay->mCount > 0) {
        int delayTime = 0;
        int vol = baseVol * delay->mLevel / 100;
        while (delay->mCount > 0) {
            delay->mCount--;
            delayTime += delay->mTime;
            vol = vol * delay->mFeedback / 100;
            if (vol > 0x7F) {
                vol = 0x7F;
            }
            if (vol < 0) {
                vol = 0;
            }
            if (vol == 0) {
                break;
            }
            MONITOR_Create(delayTime,
                           reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(
                               &cCrowdSys::EchoCallback),
                           OPTS_GetVolControl(), midiBank(this, inst), reinterpret_cast<int>(midiData(this, inst)),
                           vol, 0);
        }
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/midisys", EchoCallback__9cCrowdSysP12tEchoMonitor);
#ifdef SKIP_ASM
// The monitor instance a crowd echo callback receives; only what this function uses is declared.
struct tEchoMonitor {
    char Unknown00[0x18];
    float* Unknown18; // the vol control
    int Unknown1C;    // the bank
    char* Unknown20;  // the sequence
    int Unknown24;    // the volume
};

// Monitor callback for a MIDI echo (cMidiSys_EchoCallback in the DevvyDont decomp; name kept func_): plays the
// monitor sequence again at its volume through the crowd system.
int cCrowdSys::EchoCallback(tEchoMonitor* obj)
{
    // Retail goes through gpMidiSys; MIDI_Open and MIDI_Play are declared in cCrowdSys (their names are
    // descriptive), whose base cMidiSys is at offset 0.
    static_cast<cCrowdSys*>(gpMidiSys)->MIDI_Open(obj->Unknown1C, obj->Unknown20);
    gpMidiSys->OPTS_VolControl(obj->Unknown18);
    gpMidiSys->OPTS_Vol(obj->Unknown24);
    static_cast<cCrowdSys*>(gpMidiSys)->MIDI_Play();
    return 1;
}
#endif
