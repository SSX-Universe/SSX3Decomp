#include "common.h"
#include "ai/player.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001278E8", vibrationUpdate__7cPlayer);
#ifdef SKIP_ASM
// cRider slot 19 (0x4583A8): passes the rumble to the pad. It stays off while a replay plays back.
void cPlayer::vibrationUpdate()
{
    if (Pad) {
        bool on = false;
        cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        if (players->func_001474E8(getAIIndex())) {
            on = !SSXApp->getGame()->getReplay()->isPlayback();
        }
        func_00125B18(&UnknownDFC, Pad, on);
    }
}
#endif
