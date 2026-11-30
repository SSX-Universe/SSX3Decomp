#include "common.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_001446E8", scorePath__7cPlayerP7cAIPath);
#ifdef SKIP_ASM
// Slot 20 of cPlayer's cRider vtable (0x4583A8): a human rider doesn't score AI paths.
float cPlayer::scorePath(cAIPath* path)
{
    return 0.0f;
}
#endif
