#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269240", func_00269240__9cSetupManiiPCUc);
#ifdef SKIP_ASM
void cSetupMan::func_00269240(int charID, int state, const unsigned char* attributes)
{
    int type = 0xF3;
    mState = state;
    func_00264D80(charID, attributes);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif
