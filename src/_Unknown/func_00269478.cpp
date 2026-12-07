#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269478", func_00269478__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269478(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif
