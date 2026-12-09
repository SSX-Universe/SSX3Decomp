// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bxvector_1DB918.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#endif
#include "fe/debugfe.h"

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallengeP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallengeP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge,
                                    cDebugLobbyScreen::OnDeclineChallenge>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessageP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR ChatMenu<cDebugLobbyScreen::OnMessage>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::onCommand(cMenuItem* item,
                                                                                             int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                          cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t17CreatePersonaMenu1ZQ217cDebugLobbyScreen15OnCreatePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreateP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnCreate>::onCommand(cMenuItem* item, int command);
#endif

INCLUDE_ASM("inline/debugfe_1DBAB8", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLoginP9cMenuItemi);
#ifdef SKIP_ASM
template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnLogin>::onCommand(cMenuItem* item, int command);
#endif
