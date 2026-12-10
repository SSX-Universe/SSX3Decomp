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

INCLUDE_ASM("_Unknown/func_001E1A30", isMessageFromChar__Fii);
#ifdef SKIP_ASM
// Whether a message's sender is the given character (senders 0-9 are the riders).
bool isMessageFromChar(int sender, int character)
{
    switch (sender) {
    case 0:
        return character == 0;
    case 1:
        return character == 1;
    case 2:
        return character == 2;
    case 3:
        return character == 3;
    case 4:
        return character == 4;
    case 5:
        return character == 5;
    case 6:
        return character == 6;
    case 7:
        return character == 7;
    case 8:
        return character == 8;
    case 9:
        return character == 9;
    }
    return false;
}
#endif
