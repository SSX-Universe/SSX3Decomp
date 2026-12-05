#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/func_001DAF08", __t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatRCQ217cDebugLobbyScreen12OnSelectUserRCQ217cDebugLobbyScreen6OnChat);
#ifdef SKIP_ASM
// The user items start empty; updateusers fills them in. The chat item's ID is -2.
template <class TSelect, class TChat>
RoomMenu<TSelect, TChat>::RoomMenu(const TSelect& select, const TChat& chat)
    : SelectCallback(select), ChatCallback(chat), TitleItem("Room Occupants"), SpaceItem(14), ChatItem(-2, "Chat", 0)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 24; i++) {
        addItem(&UserItems[i], -1);
    }
    addItem(&ChatItem, -1);
}

template RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::RoomMenu(
    const cDebugLobbyScreen::OnSelectUser& select, const cDebugLobbyScreen::OnChat& chat);
#endif
