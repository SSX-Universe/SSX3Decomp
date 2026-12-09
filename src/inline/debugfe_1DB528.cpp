// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DB418.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#endif
#include "fe/debugfe.h"
#include "online/lobbyman.h"

INCLUDE_ASM("inline/debugfe_1DB528", updaterooms__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP8LobbyMan);
#ifdef SKIP_ASM
template void LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::updaterooms(LobbyMan* lobby);
#endif

INCLUDE_ASM("inline/debugfe_1DB528", updateusers__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP8LobbyMan);
#ifdef SKIP_ASM
template void RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::updateusers(LobbyMan* lobby);
#endif

INCLUDE_RODATA("inline/debugfe_1DB528", D_00467DE8);

INCLUDE_RODATA("inline/debugfe_1DB528", D_00467E00);

