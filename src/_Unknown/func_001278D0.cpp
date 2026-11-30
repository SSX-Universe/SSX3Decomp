#include "common.h"
#include "ai/player.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_001278D0", func_00140C70__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 17 (0x4583A8): a wipeout hit the ground at this speed; keeps the largest.
void cPlayer::func_00140C70(float speed)
{
    UnknownDFC = EA::Math::fMax(speed, UnknownDFC);
}
#endif
