#include "common.h"
#include "world/worldinterface.h"
#include "visualfx/lensfx.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"
#include "ai/rider.h"

#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("world/worldinterface", getGame__Fv);
#ifdef SKIP_ASM
// Returns the game object (SSXApp->Game).
cGame* getGame()
{
    return SSXApp->Game;
}
#endif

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

INCLUDE_ASM("world/worldinterface", func_003AD250__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_003AD250(const char* format, ...)
{
    return format;
}
#endif

#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
// VU1 microprogram entry points (VU memory addresses).
extern char D_2400[];
extern char D_2270[];
extern char D_22C8[];

// A shared one-quadword DMA packet: a zero doubleword, then a VIF MSCAL of a VU1 microprogram (no source name).
// world/ps2chunkresolve chains them by reference.
struct tMscalPacket {
    tMscalPacket(const char* program)
    {
        Dword[0] = 0;
        Dword[1] = static_cast<unsigned long>((reinterpret_cast<unsigned int>(program) >> 3) | 0x14000000) << 32;
    }

    unsigned long Dword[2];
} __attribute__((aligned(16)));

// Defined after cfm_sav.h colours and worldpainterquery.h statics, as in retail (DevvyDont: world/wscriptcache).
tMscalPacket gChunkResolveTagA(D_2400);
tMscalPacket gChunkResolveTagB(D_2270);
tMscalPacket gChunkResolveTagC(D_22C8);
#endif

INCLUDE_ASM("world/worldinterface", func_003AD290__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours, the world painter statics and the packets above.
// Its symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py); its stub
// func_003ADDA0 is another _Unknown file.
#endif
