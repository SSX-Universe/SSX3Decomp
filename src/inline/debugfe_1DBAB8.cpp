// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bxvector_1DB918.
#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallengeP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR AbortMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E558();
    return MIR_Null;
}

template tMIR AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallengeP9cMenuItemi);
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

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessageP9cMenuItemi);
#ifdef SKIP_ASM
// Each message item sends its caption.
template <class TCallback>
tMIR ChatMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E418(static_cast<cCommandMenuItem*>(item)->getCaption());
    return MIR_Null;
}

template tMIR ChatMenu<cDebugLobbyScreen::OnMessage>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP9cMenuItemi);
#ifdef SKIP_ASM
template <class TSelect, class TChat>
tMIR RoomMenu<TSelect, TChat>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id == -2) {
        ChatCallback.Screen->func_0017E3B8();
    } else if (id != -1) {
        SelectCallback.Screen->func_0017E368();
    }
    return MIR_Null;
}

template tMIR RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::onCommand(cMenuItem* item,
                                                                                             int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP9cMenuItemi);
#ifdef SKIP_ASM
// A room item's ID is the room's index; func_0017E2F8 still takes it as a const char* (see the LobbyMan room-index
// follow-up).
template <class TCallback>
tMIR LobbyMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id >= 0) {
        Callback.Screen->func_0017E2F8(reinterpret_cast<const char*>(id));
    }
    return MIR_Null;
}

template tMIR LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TSelect, class TCreate, class TDelete>
tMIR PersonaMenu<TSelect, TCreate, TDelete>::onCommand(cMenuItem* item, int command)
{
    SelectCallback.Screen->func_0017E290(item->getID());
    return MIR_Null;
}

template tMIR PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                          cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t17CreatePersonaMenu1ZQ217cDebugLobbyScreen15OnCreatePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR CreatePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E1C0(NameItem.Text);
    return MIR_Null;
}

template tMIR CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR DeletePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E228(item->getID());
    return MIR_Null;
}

template tMIR DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreateP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR AccountDetailsMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback(FirstItem.Text, SecondItem.Text);
    return MIR_Null;
}

template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnCreate>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLoginP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnLogin>::onCommand(cMenuItem* item, int command);
#endif
