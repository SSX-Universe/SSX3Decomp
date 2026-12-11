#include "common.h"
#include "sound/audiointerface.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "sound/streamsys.h"

INCLUDE_ASM("sound/audiointerface", bxAudio__15cAudioInterface);
#ifdef SKIP_ASM
cSSXAudio* cAudioInterface::bxAudio()
{
    return gSSXAudio;
}
#endif

INCLUDE_ASM("sound/audiointerface", isInFE__15cAudioInterface);
#ifdef SKIP_ASM
bool cAudioInterface::isInFE()
{
    return SSXApp->InFE();
}
#endif

INCLUDE_ASM("sound/audiointerface", isInGame__15cAudioInterface);
#ifdef SKIP_ASM
bool cAudioInterface::isInGame()
{
    return SSXApp->InGame();
}
#endif

INCLUDE_ASM("sound/audiointerface", getApp__15cAudioInterface);
#ifdef SKIP_ASM
cSSXApp* cAudioInterface::getApp()
{
    return SSXApp;
}
#endif

INCLUDE_ASM("sound/audiointerface", getGame__15cAudioInterface);
#ifdef SKIP_ASM
cGame* cAudioInterface::getGame()
{
    return SSXApp->getGame();
}
#endif

INCLUDE_ASM("sound/audiointerface", getAI__15cAudioInterface);
#ifdef SKIP_ASM
cAI* cAudioInterface::getAI()
{
    return SSXApp->getGame()->getAI();
}
#endif

INCLUDE_ASM("sound/audiointerface", getBE__15cAudioInterface);
#ifdef SKIP_ASM
cBE* cAudioInterface::getBE()
{
    return SSXApp->getBE();
}
#endif

INCLUDE_ASM("sound/audiointerface", getNumGameView__15cAudioInterface);
#ifdef SKIP_ASM
int cAudioInterface::getNumGameView()
{
    return SSXApp->getGame()->getNumGameView();
}
#endif

INCLUDE_ASM("sound/audiointerface", getGameView__15cAudioInterfaceUi);
#ifdef SKIP_ASM
cCamera* cAudioInterface::getGameView(unsigned int view)
{
    return SSXApp->getGame()->getGameView(view);
}
#endif

INCLUDE_ASM("sound/audiointerface", getWorld__15cAudioInterface);
#ifdef SKIP_ASM
cWorld* cAudioInterface::getWorld()
{
    return SSXApp->getGame()->getWorld();
}
#endif

INCLUDE_ASM("sound/audiointerface", getStreamUpdateRate__Fv);
#ifdef SKIP_ASM
int getStreamUpdateRate()
{
    return 60;
}
#endif
