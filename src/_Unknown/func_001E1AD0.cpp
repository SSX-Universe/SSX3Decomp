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

INCLUDE_ASM("_Unknown/func_001E1AD0", pickRandomMessage__FP23tUnknownMessageCategoryi);
#ifdef SKIP_ASM
// Picks a random record of the category that the character didn't send and that isn't posted yet; 0x100 if
// there is none.
int pickRandomMessage(tUnknownMessageCategory* category, int character)
{
    int* picks = new ("AddForeshadowMessage", 0x100, 0) int[category->Count];
    int count = 0;
    int i;
    for (i = category->FirstItem; i < category->Count + category->FirstItem; i++) {
        if (isMessageFromChar(gCareerMessageRecords[i].Sender, character) == 0 && findMessage(i) == -1) {
            picks[count++] = i;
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
