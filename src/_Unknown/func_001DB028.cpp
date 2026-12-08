#include "common.h"
#include "fe/debugfe.h"

// The empty string (defined in fe/festatecharsetup).
extern const char D_004A1408[];
// The 14 canned chat messages ("Don't be so humble - you're not that great.", "Assassins!", ...), in the unsplit
// .data.
extern const char* const D_00467D70[14];

INCLUDE_ASM("_Unknown/func_001DB028", __t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessageRCQ217cDebugLobbyScreen9OnMessage);
#ifdef SKIP_ASM
// Each message item's ID is its index and its caption the canned message; the text item is never added.
template <class TCallback>
ChatMenu<TCallback>::ChatMenu(const TCallback& callback)
    : Callback(callback), TitleItem("Chat Menu"), SpaceItem(14), TextItem("Enter Chat:", D_004A1408)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 14; i++) {
        MessageItems[i].ID = i;
        MessageItems[i].setCaption(D_00467D70[i]);
        addItem(&MessageItems[i], -1);
    }
}

template ChatMenu<cDebugLobbyScreen::OnMessage>::ChatMenu(const cDebugLobbyScreen::OnMessage& callback);
#endif
