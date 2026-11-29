#include "common.h"
#include "bx/bxutil.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/soundsys", __9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSoundSys::cSoundSys(eSOUNDDEF_MODE mode)
{
    D_004A377C = this;
    pManager = cSoundManager::Construct();
    pManager->Init(mode);
}
#endif

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
cSoundSys::~cSoundSys()
{
    pManager->Shutdown();
    delete pManager;
    D_004A377C = 0;
}
#endif

INCLUDE_RODATA("sound/soundsys", _vt$9cSoundSys);

INCLUDE_ASM("sound/soundsys", func_002ADF58__Fv);
#ifdef SKIP_ASM
void func_002ADF58() {}
#endif

INCLUDE_ASM("sound/soundsys", SndRand__9cSoundSys);
#ifdef SKIP_ASM
int cSoundSys::SndRand()
{
    return BXrand();
}
#endif

INCLUDE_ASM("sound/soundsys", SetMode__9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cSoundSys::SetMode(eSOUNDDEF_MODE mode)
{
    return pManager->SetMode(mode);
}
#endif

