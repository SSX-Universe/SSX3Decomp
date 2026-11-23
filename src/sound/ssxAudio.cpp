#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("sound/ssxAudio", func_00284BA0);

INCLUDE_ASM("sound/ssxAudio", SSXAUDIO_Init);

INCLUDE_ASM("sound/ssxAudio", func_00284C28);

INCLUDE_ASM("sound/ssxAudio", func_00284C68);

INCLUDE_ASM("sound/ssxAudio", func_00285210);

INCLUDE_ASM("sound/ssxAudio", func_002854A8);

INCLUDE_ASM("sound/ssxAudio", func_002854F8);

INCLUDE_ASM("sound/ssxAudio", func_00285930);

INCLUDE_ASM("sound/ssxAudio", func_00285BE0);

INCLUDE_ASM("sound/ssxAudio", func_00285BF8);

INCLUDE_ASM("sound/ssxAudio", func_00285D98);

INCLUDE_ASM("sound/ssxAudio", func_00285F48);

INCLUDE_ASM("sound/ssxAudio", func_00285F80);

INCLUDE_ASM("sound/ssxAudio", func_00285FB0);

INCLUDE_ASM("sound/ssxAudio", func_002861D0);

INCLUDE_ASM("sound/ssxAudio", func_00286200);

INCLUDE_ASM("sound/ssxAudio", cSSXAudio_FrontEndLoad);

INCLUDE_ASM("sound/ssxAudio", InGameInit__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", func_00286A80);

INCLUDE_ASM("sound/ssxAudio", func_00286C00);

INCLUDE_ASM("sound/ssxAudio", func_00286CA8);

INCLUDE_ASM("sound/ssxAudio", func_00286D18);

INCLUDE_ASM("sound/ssxAudio", func_00286E20);

INCLUDE_ASM("sound/ssxAudio", func_00286EA0);

INCLUDE_ASM("sound/ssxAudio", func_002870A0);

INCLUDE_ASM("sound/ssxAudio", func_00287108);

INCLUDE_ASM("sound/ssxAudio", func_002871B0);

INCLUDE_ASM("sound/ssxAudio", func_002872A8);

INCLUDE_ASM("sound/ssxAudio", func_002873D8);

INCLUDE_ASM("sound/ssxAudio", func_00287410);

INCLUDE_ASM("sound/ssxAudio", func_00287488);

INCLUDE_ASM("sound/ssxAudio", func_00287520);

INCLUDE_ASM("sound/ssxAudio", func_00287558);

INCLUDE_ASM("sound/ssxAudio", func_002875D0);

INCLUDE_ASM("sound/ssxAudio", func_00287670);

INCLUDE_ASM("sound/ssxAudio", func_002876A0);

INCLUDE_ASM("sound/ssxAudio", func_002876D0);

INCLUDE_ASM("sound/ssxAudio", func_00287700);

INCLUDE_ASM("sound/ssxAudio", func_00287920);

INCLUDE_ASM("sound/ssxAudio", func_00287930);

INCLUDE_ASM("sound/ssxAudio", func_00287968);

INCLUDE_ASM("sound/ssxAudio", func_002879A0);

INCLUDE_ASM("sound/ssxAudio", func_002879B0);

INCLUDE_ASM("sound/ssxAudio", func_002879E0);

INCLUDE_ASM("sound/ssxAudio", func_00287A10);

INCLUDE_ASM("sound/ssxAudio", func_00287C48);

INCLUDE_ASM("sound/ssxAudio", func_00287F00);

INCLUDE_ASM("sound/ssxAudio", LoadMixes__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", func_00288370);

INCLUDE_ASM("sound/ssxAudio", func_002883B0);

INCLUDE_ASM("sound/ssxAudio", func_002887A8);

INCLUDE_ASM("sound/ssxAudio", func_002887F8);

INCLUDE_ASM("sound/ssxAudio", func_00288940);

INCLUDE_ASM("sound/ssxAudio", func_00288A20);

INCLUDE_ASM("sound/ssxAudio", func_00288AC0);

INCLUDE_ASM("sound/ssxAudio", func_00288AE0);

INCLUDE_ASM("sound/ssxAudio", func_00288B40);

INCLUDE_ASM("sound/ssxAudio", func_00288C08);

INCLUDE_ASM("sound/ssxAudio", func_00288CE8);

INCLUDE_ASM("sound/ssxAudio", func_00288D18);

INCLUDE_ASM("sound/ssxAudio", func_00288F60);

INCLUDE_ASM("sound/ssxAudio", func_00289398);

INCLUDE_ASM("sound/ssxAudio", func_002893C8);

INCLUDE_ASM("sound/ssxAudio", func_00289400);

INCLUDE_ASM("sound/ssxAudio", func_00289448);

INCLUDE_ASM("sound/ssxAudio", func_00289470);

INCLUDE_ASM("sound/ssxAudio", func_00289520);

INCLUDE_ASM("sound/ssxAudio", func_00289650);

INCLUDE_ASM("sound/ssxAudio", func_00289680__Fv);

INCLUDE_ASM("sound/ssxAudio", func_00289688);

INCLUDE_ASM("sound/ssxAudio", func_00289830);

INCLUDE_ASM("sound/ssxAudio", func_00289880);

INCLUDE_ASM("sound/ssxAudio", func_002898A8);

INCLUDE_ASM("sound/ssxAudio", func_002899E8);

INCLUDE_ASM("sound/ssxAudio", func_002899F8);

INCLUDE_ASM("sound/ssxAudio", RiderCreated__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::RiderCreated(cRider* rider)
{
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00289AF8);

INCLUDE_ASM("sound/ssxAudio", func_00289B18);

INCLUDE_ASM("sound/ssxAudio", PauseAudio__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", func_00289BB8);

INCLUDE_ASM("sound/ssxAudio", func_00289C18);

INCLUDE_ASM("sound/ssxAudio", func_00289C98);

INCLUDE_ASM("sound/ssxAudio", BEAudioModeToAudioMode__9cSSXAudioUc);
#ifdef SKIP_ASM
// Maps the back end's audio option to the sound library's speaker mode.
int cSSXAudio::BEAudioModeToAudioMode(unsigned char mode)
{
    int audioMode = 1;
    switch (mode)
    {
    case 0:
        break;
    case 1:
        audioMode = 2;
        break;
    case 2:
        audioMode = 0;
        break;
    case 3:
        audioMode = 3;
        break;
    }
    return audioMode;
}
#endif

