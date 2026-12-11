#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "bx/bxutil.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E2A08", postAggressionMessage__Fii);
#ifdef SKIP_ASM
// For another rider's character: once tick passes a random 15-22, posts a random message of the character's
// category and sets its flag; if the flag is set already, clears it again while tick is below 5.
void postAggressionMessage(int character, int tick)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    if (players->getRiderCharID(players->getHumanRider(false)) == character) {
        return;
    }
    int index = getCharMessageCategory(character);
    tUnknownMessageCategory* category = &kCareerMessageCategories[index];
    if (getMessageFlag(index)) {
        if (tick < 5) {
            setMessageFlag(index, false);
        }
        return;
    }
    if ((int)(BXrand() & 7) + 15 < tick) {
        postMessage(category->FirstItem + BXrand() % category->Count, 0);
        setMessageFlag(index, true);
    }
}
#endif
