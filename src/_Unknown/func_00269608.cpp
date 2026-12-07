#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00269608", func_00269608__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00269608()
{
    switch (mState) {
    case 6:
    case 7:
        mState = 8;
        break;
    case 9:
        mState = 10;
        break;
    }
    func_00264E50(11, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(1));
}
#endif
