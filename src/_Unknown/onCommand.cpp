#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand", onCommand__t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallengeP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR AbortMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E558();
    return MIR_Null;
}

template tMIR AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::onCommand(cMenuItem* item, int command);
#endif
