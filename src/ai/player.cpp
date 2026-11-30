#include "common.h"
#include "ai/player.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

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

