#include "common.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_001278E0", func_00140C78__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 18 (0x4583A8): the get-up rumble.
void cPlayer::func_00140C78(float amount)
{
    UnknownE00 = amount;
}
#endif
