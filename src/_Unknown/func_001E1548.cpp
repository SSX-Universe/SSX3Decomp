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

INCLUDE_ASM("_Unknown/func_001E1548", postCategoryMessage__Fi);
#ifdef SKIP_ASM
// Empty in retail; postDueCategoryMessages passes it a category.
void postCategoryMessage(int category)
{
}
#endif
