#include "common.h"
#include "be/beintscore.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E25D8", postRankMessage__Fiii);
#ifdef SKIP_ASM
void postRankMessage(int gameEvent, int location, int rank)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (gameEvent) {
    case 4:
        postRaceRankMessage(location, rank);
        break;
    case 5:
        postFreestyleRankMessage(location, rank);
        break;
    }
}
#endif
