#include "common.h"
#include "world/worldinterface.h"
#include "visualfx/lensfx.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("world/worldinterface", getOcclusionMan__Fv);
#ifdef SKIP_ASM
// Returns the game's occlusion manager.
cOcclusionMan* getOcclusionMan()
{
    return SSXApp->Game->OcclusionMan;
}
#endif

INCLUDE_ASM("world/worldinterface", flushWorldLightCache__15cWorldInterface);
#ifdef SKIP_ASM
void cWorldInterface::flushWorldLightCache()
{
    cAI* ai;
    int i;

    SSXApp->getGame()->getWorldLightMan()->flushOverlapCache();
    ai = SSXApp->getGame()->getAI();
    if (ai != 0) {
        for (i = 0; i < ai->getNumRiders(); i++) {
            ai->getRider(i)->flushActiveLights();
        }
    }
}
#endif

INCLUDE_ASM("world/worldinterface", getHaloRadius__15cWorldInterfacei);
#ifdef SKIP_ASM
float cWorldInterface::getHaloRadius(int type)
{
    return cLensFxMan::getHaloRadius(type);
}
#endif

