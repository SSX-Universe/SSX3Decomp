#include "common.h"
#include "fe/debugfe.h"

INCLUDE_ASM("_Unknown/onCommand_001DBC38", onCommand__t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreateP9cMenuItemi);
#ifdef SKIP_ASM
template <class TCallback>
tMIR AccountDetailsMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->func_0017E030(FirstItem.Text, SecondItem.Text);
    return MIR_Null;
}

template tMIR AccountDetailsMenu<cDebugLobbyScreen::OnCreate>::onCommand(cMenuItem* item, int command);
#endif
