#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002697D0", func_002697D0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_002697D0(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif
