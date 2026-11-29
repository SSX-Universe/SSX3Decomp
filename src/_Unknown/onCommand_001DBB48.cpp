#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBB48", onCommand__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP9cMenuItemi);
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
