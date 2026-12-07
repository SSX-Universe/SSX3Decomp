#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269008", func_00269008__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269008(int charID, int state)
{
    int type = 0xF3;
    mState = state;
    func_00264CF0(charID);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif
