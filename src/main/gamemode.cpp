#include "common.h"
#include "main/gamemode.h"
#include "main/gamemodeman.h"
#include "bx/bxutil.h"

INCLUDE_ASM("main/gamemode", GMsrand__FUi);
#ifdef SKIP_ASM
void GMsrand(unsigned int seed)
{
    GMrandom.seed(seed);
}
#endif

INCLUDE_ASM("main/gamemode", GMrand__Fv);
#ifdef SKIP_ASM
unsigned int GMrand()
{
    return GMrandom.random();
}
#endif

INCLUDE_ASM("main/gamemode", getGM__12cGameModeMan);

INCLUDE_ASM("main/gamemode", purgeGM__12cGameModeMan);
#ifdef SKIP_ASM
void cGameModeMan::purgeGM()
{
    for (int i = 0; i < 10; i++) {
        delete aHandler[i];
    }
    delete instance;
    instance = 0;
}
#endif

INCLUDE_RODATA("main/gamemode", D_0047C0A8);

INCLUDE_RODATA("main/gamemode", D_0047C0B8);

INCLUDE_ASM("main/gamemode", initGameMode__12cGameModeMani);

INCLUDE_ASM("main/gamemode", func_002382B8);

INCLUDE_ASM("main/gamemode", restartHeat__12cGameModeMan);
#ifdef SKIP_ASM
// Starts the current mode's heat over: nobody has given up yet.
void cGameModeMan::restartHeat()
{
    aHandler[iCurrModeHandler]->init();
    for (int i = 0; i < 6; i++) {
        bGiveUp[i] = false;
    }
}
#endif

INCLUDE_RODATA("main/gamemode", D_0047C128);

INCLUDE_RODATA("main/gamemode", D_0047C138);

INCLUDE_RODATA("main/gamemode", D_0047C150);

INCLUDE_RODATA("main/gamemode", D_0047C160);

INCLUDE_RODATA("main/gamemode", D_0047C178);

INCLUDE_RODATA("main/gamemode", D_0047C188);

INCLUDE_RODATA("main/gamemode", jtbl_0047C1A0);

INCLUDE_RODATA("main/gamemode", jtbl_0047C280);

INCLUDE_RODATA("main/gamemode", D_0047C360);

INCLUDE_RODATA("main/gamemode", D_0047C378);

INCLUDE_RODATA("main/gamemode", D_0047C390);

INCLUDE_RODATA("main/gamemode", D_0047C3A8);

INCLUDE_RODATA("main/gamemode", D_0047C3B8);

INCLUDE_RODATA("main/gamemode", D_0047C3D0);

INCLUDE_RODATA("main/gamemode", D_0047C3E8);

INCLUDE_RODATA("main/gamemode", D_0047C408);

INCLUDE_RODATA("main/gamemode", D_0047C420);

INCLUDE_RODATA("main/gamemode", jtbl_0047C440);

INCLUDE_RODATA("main/gamemode", D_0047C520);

INCLUDE_RODATA("main/gamemode", D_0047C538);

INCLUDE_RODATA("main/gamemode", D_0047C608);

INCLUDE_RODATA("main/gamemode", D_0047C6D8);

INCLUDE_RODATA("main/gamemode", D_0047C7A8);

INCLUDE_RODATA("main/gamemode", D_0047C878);

INCLUDE_RODATA("main/gamemode", D_0047C948);

#ifdef VERSION_US // vtable of the progressive-scan front-end state, which PAL removed
INCLUDE_RODATA("main/gamemode", D_0047CA18);
#endif

INCLUDE_RODATA("main/gamemode", D_0047CAE8);

INCLUDE_RODATA("main/gamemode", D_0047CB60);

INCLUDE_RODATA("main/gamemode", D_0047CBD8);

INCLUDE_RODATA("main/gamemode", D_0047CC60);

INCLUDE_RODATA("main/gamemode", D_0047CCC8);

INCLUDE_RODATA("main/gamemode", D_0047CD30);

INCLUDE_RODATA("main/gamemode", D_0047CD98);

INCLUDE_RODATA("main/gamemode", D_0047CE00);

INCLUDE_RODATA("main/gamemode", D_0047CE68);

INCLUDE_RODATA("main/gamemode", D_0047CED0);

INCLUDE_RODATA("main/gamemode", D_0047CF38);

INCLUDE_RODATA("main/gamemode", D_0047CFA0);

INCLUDE_ASM("main/gamemode", restorePreviousHeat__12cGameModeMan);
#ifdef SKIP_ASM
void cGameModeMan::restorePreviousHeat()
{
    iNextHeat = iRestoreHeat;
}
#endif

INCLUDE_ASM("main/gamemode", raceFinish__12cGameModeManiPC11tRiderStats);

INCLUDE_ASM("main/gamemode", riderCheckpointHit__12cGameModeManii);

