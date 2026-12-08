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

INCLUDE_ASM("_Unknown/func_001E1548", func_001E1548__Fi);
#ifdef SKIP_ASM
// Empty in retail; func_001E14C0 passes it a category.
void func_001E1548(int category)
{
}
#endif
