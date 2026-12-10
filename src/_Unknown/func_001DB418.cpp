#include "common.h"
#include "fe/debugfe.h"
#include "online/lobbyman.h"

INCLUDE_ASM("_Unknown/func_001DB418", func_001DB418__t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaP8LobbyMan);
#ifdef SKIP_ASM
// Fills the persona items from the lobby personas: each gets its name as caption and its index as ID, the rest are
// switched off. Then refreshes the delete menu, enables the delete item from 2 personas up and the create item while
// there are fewer than 4.
template <class TSelect, class TCreate, class TDelete>
void PersonaMenu<TSelect, TCreate, TDelete>::func_001DB418(LobbyMan* lobby)
{
    int i = 0;
    cCommandMenuItem* item = PersonaItems;
    cBXString* name = lobby->Unknown70;
    for (; i < lobby->Unknown6C; i++, item++, name++) {
        item->Caption = name->Str;
        item->activate(1);
        item->ID = i;
    }
    for (; i < 4; i++) {
        PersonaItems[i].activate(0);
    }
    DeleteMenu.func_001DB330(lobby);
    DeleteItem.activate(lobby->Unknown6C >= 2);
    CreateItem.activate(lobby->Unknown6C < 4);
}

template void PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                          cDebugLobbyScreen::OnDeletePersona>::func_001DB418(LobbyMan* lobby);
#endif
