#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBC10", onCommand__t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR DeletePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E228(item->getID());
    return MIR_Null;
}

template tMIR DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif
