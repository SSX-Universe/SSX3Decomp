#include "common.h"
#include "sound/audiointerface.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("_Unknown/func_0028B230", getWorld__15cAudioInterface);
#ifdef SKIP_ASM
cWorld* cAudioInterface::getWorld()
{
    return SSXApp->getGame()->getWorld();
}
#endif
