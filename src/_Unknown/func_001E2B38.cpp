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

INCLUDE_ASM("_Unknown/func_001E2B38", getCharMessageCategory__Fi);
#ifdef SKIP_ASM
// The message category for an index 0-9 (categories 12-21); 61 (none) otherwise.
int getCharMessageCategory(int index)
{
    switch (index) {
    case 0:
        return 0xC;
    case 1:
        return 0xD;
    case 2:
        return 0xE;
    case 3:
        return 0xF;
    case 4:
        return 0x10;
    case 5:
        return 0x11;
    case 6:
        return 0x12;
    case 7:
        return 0x13;
    case 8:
        return 0x14;
    case 9:
        return 0x15;
    case 10:
    default:
        return 0x3D;
    }
}
#endif
