#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "bx/bxutil.h"
#include "bx/memman.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E1AD0", func_001E1AD0__FP23tUnknownMessageCategoryi);
#ifdef SKIP_ASM
// 90.20%: see docs/problematic_functions.md (_Unknown/func_001E1AD0).
// Picks a random record of the category that the character didn't send and that isn't posted yet; 0x100 if
// there is none.
int func_001E1AD0(tUnknownMessageCategory* category, int character)
{
    int* picks = new ("AddForeshadowMessage", 0x100, 0) int[category->Count];
    int count = 0;
    int* pick = picks;
    for (int i = category->FirstItem; i < category->Count + category->FirstItem; i++) {
        if (!func_001E1A30(gCareerMessageRecords[i].Sender, character) && func_001E3388(i) == -1) {
            *pick++ = i;
            count++;
        }
    }
    if (count == 0) {
        return 0x100;
    }
    int item = picks[BXrand() % count];
    delete[] picks;
    return item;
}
#endif
