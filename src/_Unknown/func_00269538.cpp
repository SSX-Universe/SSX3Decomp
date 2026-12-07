#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269538", func_00269538__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269538(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value, 1));
}
#endif
