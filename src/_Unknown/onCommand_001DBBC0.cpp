#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBBC0", onCommand__t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaP9cMenuItemi);
#ifdef SKIP_ASM
template <class TSelect, class TCreate, class TDelete>
tMIR PersonaMenu<TSelect, TCreate, TDelete>::onCommand(cMenuItem* item, int command)
{
    SelectCallback.Screen->func_0017E290(item->getID());
    return MIR_Null;
}

template tMIR PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                          cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem* item, int command);
#endif
