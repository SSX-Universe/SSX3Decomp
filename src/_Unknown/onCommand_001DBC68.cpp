#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBC68", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLoginP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR AccountDetailsMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback(FirstItem.Text, SecondItem.Text);
    return MIR_Null;
}

template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnLogin>::onCommand(cMenuItem* item, int command);
#endif
