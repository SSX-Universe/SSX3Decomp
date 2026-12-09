#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002AB958", func_002AB958__9cSSXAudiof);
#ifdef SKIP_ASM
// The audio update (unnamed): the async loader, the crowd, the bank monitors, the music, the speech and the
// streams.
void cSSXAudio::func_002AB958(float elapsed)
{
    cBankManager* banks = cMusicSys::GetBankManager();
    banks->ASYNCSYS_Update();
    cCrowdSys::func_002A6D18();
    cMusicSys::GetBankManager()->BANKMONITOR_Update(elapsed);
    cMusicSys::func_002B4388();
    cSpeechSys::func_002B0C78();
    cMusicSys::STREAM_Update();
}
#endif
