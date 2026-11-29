#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/func_001DB2B0", __t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallengeRCQ217cDebugLobbyScreen16OnAbortChallenge);
#ifdef SKIP_ASM
template <class TCallback>
AbortMenu<TCallback>::AbortMenu(const TCallback& callback) : Callback(callback), AbortItem(0, "Abort", 0)
{
    addItem(&AbortItem, -1);
}

template AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::AbortMenu(const cDebugLobbyScreen::OnAbortChallenge& callback);
#endif
