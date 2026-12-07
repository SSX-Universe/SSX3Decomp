#include "common.h"
#include "main/game.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00245118", preUpdateOnline__5cGame);
#ifdef SKIP_ASM
void cGame::preUpdateOnline()
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->update();
    }
}
#endif
