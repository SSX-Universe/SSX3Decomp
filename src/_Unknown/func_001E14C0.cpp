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

INCLUDE_ASM("_Unknown/func_001E14C0", postDueCategoryMessages__Fi);
#ifdef SKIP_ASM
// Calls postCategoryMessage for each category of the given type (and every type-5 one) whose flag isn't set.
void postDueCategoryMessages(int type)
{
    for (int i = 0; i < 61; i++) {
        if (!getMessageFlag(i)) {
            int categoryType = kCareerMessageCategories[i].Type;
            if (categoryType == type || categoryType == 5) {
                postCategoryMessage(i);
            }
        }
    }
}
#endif
