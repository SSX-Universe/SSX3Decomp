#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBAD8", onCommand__t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallengeP9cMenuItemi);
#ifdef SKIP_ASM
template <class TAccept, class TDecline>
tMIR ChallengeResponseMenu<TAccept, TDecline>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id == 0) {
        AcceptCallback.Screen->func_0017E490();
    } else if (id == 1) {
        DeclineCallback.Screen->func_0017E4F0();
    }
    return MIR_Null;
}

template tMIR ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge,
                                    cDebugLobbyScreen::OnDeclineChallenge>::onCommand(cMenuItem* item, int command);
#endif
