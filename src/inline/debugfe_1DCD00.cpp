// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uiinput_1DCCF8.
// The implicit destructor's out-of-line copy (#pragma implementation of fe/debugfe.h).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#endif
#include "fe/debugfe.h"

INCLUDE_ASM("inline/debugfe_1DCD00", _$_16cDebugMenuScreen);

INCLUDE_ASM("inline/debugfe_1DCD00", _$_12ContinueMenu);

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLogin);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store, so not a user-declared one), emitted with the class.
template class AccountDetailsMenu<cDebugLobbyScreen::OnLogin>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreate);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store, so not a user-declared one), emitted with the class.
template class AccountDetailsMenu<cDebugLobbyScreen::OnCreate>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t11AccountMenu2ZQ217cDebugLobbyScreen8OnCreateZQ217cDebugLobbyScreen7OnLogin);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class AccountMenu<cDebugLobbyScreen::OnCreate, cDebugLobbyScreen::OnLogin>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersona);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t17CreatePersonaMenu1ZQ217cDebugLobbyScreen15OnCreatePersona);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersona);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                           cDebugLobbyScreen::OnDeletePersona>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoom);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class LobbyMenu<cDebugLobbyScreen::OnSelectRoom>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChat);
#ifdef SKIP_ASM
// The implicit destructor, emitted with the class's vtable by the explicit instantiation.
template class RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessage);
#ifdef SKIP_ASM
// The implicit destructor, emitted with the class's vtable by the explicit instantiation.
template class ChatMenu<cDebugLobbyScreen::OnMessage>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallenge);
#ifdef SKIP_ASM
// The implicit destructor, emitted with the class's vtable by the explicit instantiation.
template class ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge, cDebugLobbyScreen::OnDeclineChallenge>;
#endif

INCLUDE_ASM("inline/debugfe_1DCD00", _$_t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallenge);
#ifdef SKIP_ASM
// The compiler-generated destructor (no vtable store), emitted with the class.
template class AbortMenu<cDebugLobbyScreen::OnAbortChallenge>;
#endif
