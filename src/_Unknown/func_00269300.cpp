#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269300", func_00269300__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269300(int charID, int state)
{
    int type = 0xF5;
    mState = state;
    func_00264D80(charID, 0);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif
