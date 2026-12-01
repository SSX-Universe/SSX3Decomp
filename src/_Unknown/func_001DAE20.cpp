#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/func_001DAE20", __t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomRCQ217cDebugLobbyScreen12OnSelectRoom);
#ifdef SKIP_ASM
// The room items start empty; updaterooms fills them in.
template <class TCallback>
LobbyMenu<TCallback>::LobbyMenu(const TCallback& callback) : Callback(callback), TitleItem("Select Room"), SpaceItem(14)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 12; i++) {
        addItem(&RoomItems[i], -1);
    }
}

template LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::LobbyMenu(const cDebugLobbyScreen::OnSelectRoom& callback);
#endif
