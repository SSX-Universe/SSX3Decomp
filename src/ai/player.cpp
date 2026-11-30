#include "common.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "ai/player.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("ai/player", func_00125B18__FPfP10cPadDeviceb);

INCLUDE_ASM("ai/player", __7cPlayeri);
#ifdef SKIP_ASM
cPlayer::cPlayer()
{
    Pad = 0;
    UnknownDFC = 0.0f;
    UnknownE00 = 0.0f;
    Human = true;
    ReplayCache = SSXApp->getGame()->getReplay()->addCache();
}
#endif

INCLUDE_ASM("ai/player", _$_7cPlayer);

INCLUDE_RODATA("ai/player", D_00458360);

INCLUDE_RODATA("ai/player", D_004583A8);

INCLUDE_ASM("ai/player", func_001276F0);

INCLUDE_ASM("ai/player", func_00127848);

INCLUDE_ASM("ai/player", vibrationReset__7cPlayer);
#ifdef SKIP_ASM
// cRider slot 16 (0x4583A8): stops the pad rumble.
void cPlayer::vibrationReset()
{
    UnknownE00 = 0.0f;
    UnknownDFC = 0.0f;
}
#endif

INCLUDE_ASM("ai/player", vibrationBump__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 17 (0x4583A8): a wipeout hit the ground at this speed; keeps the largest.
void cPlayer::vibrationBump(float speed)
{
    UnknownDFC = EA::Math::fMax(speed, UnknownDFC);
}
#endif

INCLUDE_ASM("ai/player", vibrationRumble__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 18 (0x4583A8): the get-up rumble.
void cPlayer::vibrationRumble(float amount)
{
    UnknownE00 = amount;
}
#endif

INCLUDE_ASM("ai/player", vibrationUpdate__7cPlayer);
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

INCLUDE_ASM("ai/player", getControlCmd__7cPlayerR11tControlCmd);

