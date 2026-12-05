#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/func_001DB148", __t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallengeRCQ217cDebugLobbyScreen17OnAcceptChallengeRCQ217cDebugLobbyScreen18OnDeclineChallenge);
#ifdef SKIP_ASM
// The name item starts empty; the lobby sets it to the challenging player's name.
template <class TAccept, class TDecline>
ChallengeResponseMenu<TAccept, TDecline>::ChallengeResponseMenu(const TAccept& accept, const TDecline& decline)
    : AcceptCallback(accept), DeclineCallback(decline), TitleItem("You've been Challenged!"), ByItem("by"),
      NameItem(""), SpaceItem(14), AcceptItem(0, "Accept", 0), DeclineItem(1, "Decline", 0)
{
    addItem(&TitleItem, -1);
    addItem(&ByItem, -1);
    addItem(&NameItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&AcceptItem, -1);
    addItem(&DeclineItem, -1);
}

template ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge, cDebugLobbyScreen::OnDeclineChallenge>::
    ChallengeResponseMenu(const cDebugLobbyScreen::OnAcceptChallenge& accept,
                          const cDebugLobbyScreen::OnDeclineChallenge& decline);
#endif
