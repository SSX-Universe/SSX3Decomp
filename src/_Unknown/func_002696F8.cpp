#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002696F8", func_002696F8__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_002696F8()
{
    if (mState == 8) {
        mState = 7;
    }
    func_00264E50(12, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(1));
}
#endif
