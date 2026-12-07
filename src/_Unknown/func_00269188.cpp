#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269188", func_00269188__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269188(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif
