// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DB418.
#include "common.h"
#include "fe/debugfe.h"
#include "online/lobbyman.h"
// "No users in room" (in the unsplit .rodata).
extern const char D_00467E00[];

INCLUDE_ASM("inline/debugfe_1DB528", updaterooms__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP8LobbyMan);

INCLUDE_ASM("inline/debugfe_1DB528", updateusers__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP8LobbyMan);
#ifdef SKIP_ASM
// One active item per player in the room (the item ID is the player's index), or an inactive-ID "No users in
// room" line; the rest are switched off.
template <class TSelect, class TChat>
void RoomMenu<TSelect, TChat>::updateusers(LobbyMan* lobby)
{
    int i = 0;
    int count = lobby->func_0025F1B0();

    for (; i < count; i++) {
        UserItems[i].setCaption(lobby->func_0025F1E0(i, 0));
        UserItems[i].activate(1);
        UserItems[i].ID = i;
    }
    if (i == 0) {
        UserItems[0].setCaption(D_00467E00);
        UserItems[0].activate(1);
        i = 1;
        UserItems[0].ID = -1;
    }
    for (; i < 24; i++) {
        UserItems[i].activate(0);
    }
}

template void RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::updateusers(LobbyMan* lobby);
#endif

INCLUDE_RODATA("inline/debugfe_1DB528", D_00467DE8);

INCLUDE_RODATA("inline/debugfe_1DB528", D_00467E00);

