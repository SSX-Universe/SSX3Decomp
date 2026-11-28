#include "common.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/soundsys", __9cSoundSys14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
cSoundSys::~cSoundSys()
{
    pManager->Shutdown();
    delete pManager;
    D_004A377C = 0;
}
#endif

INCLUDE_RODATA("sound/soundsys", D_00483C00);

