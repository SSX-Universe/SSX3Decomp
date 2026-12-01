#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBB90", onCommand__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP9cMenuItemi);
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
