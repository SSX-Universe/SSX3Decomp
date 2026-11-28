#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBBE8", onCommand__t17CreatePersonaMenu1ZQ217cDebugLobbyScreen15OnCreatePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR CreatePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E1C0(NameItem.Text);
    return MIR_Null;
}

template tMIR CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::onCommand(cMenuItem* item, int command);
#endif
