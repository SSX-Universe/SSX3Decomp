#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/crowdsys.h"
#include "sound/musicsys.h"
#include "sound/speechsys.h"

// The sound controller, cSSXAudio's base at 0x0 (PSP name; the PSP cSSXAudio also sits on cController at 0x0). On the
// PS2 it combines the crowd, music and speech systems, which share the virtual cSoundSys, cBankManager and cStreamSys.
// Its constructor (in charge of nothing virtual when cSSXAudio builds it) stores only its three virtual-base vtables
// (_vt$11cController$12cBankMonitor 0x483760, $12cBankManager 0x4837A0, $9cSoundSys 0x4837D8; July 17 names) and
// otherwise reuses its bases' own tables. See docs/notes/ssxaudio_layout.md.
class cController : public cCrowdSys, public cMusicSys, public cSpeechSys {
public:
    cController(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode);

    /* 0x5720 */ int Unknown5720; // cleared by the constructor

    // The overrides of cBankMonitor's slots 1 and 5 (in cSSXAudio's cBankMonitor vtable, 0x483648): MONITOR_Update
    // (0x2AB8E8) and BANKMONITOR_Update (0x2AB7A0), PSP names.
    void MONITOR_Update();
    void BANKMONITOR_Update(float Time);
    // PSP name (cSSXAudio::Update's fourth call on both builds): updates the async loader, the crowd, the bank
    // monitors, the music, the speech and the streams.
    void Update(float Time);
};

#endif /* SOUND_CONTROLLER_H */
