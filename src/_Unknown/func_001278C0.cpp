#include "common.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_001278C0", func_00140C68__7cPlayer);
#ifdef SKIP_ASM
// cRider slot 16 (0x4583A8): stops the pad rumble.
void cPlayer::func_00140C68()
{
    UnknownE00 = 0.0f;
    UnknownDFC = 0.0f;
}
#endif
