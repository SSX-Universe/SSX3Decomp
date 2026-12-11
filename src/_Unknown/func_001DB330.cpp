#include "common.h"
#include "fe/debugfe.h"
#include "online/lobbyman.h"

INCLUDE_ASM("_Unknown/func_001DB330", fillPersonaItems__t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaP8LobbyMan);
#ifdef SKIP_ASM
// A separate inline for the caption keeps its own item address (the original did not share it with the call).
static inline void SetCaption(cCommandMenuItem* item, const char* caption)
{
    item->Caption = caption;
}

// Fills the delete menu from the lobby personas: every persona but the first (which is never offered) gets an item
// with its name as caption and its index as ID; the remaining items are switched off.
template <class TCallback>
void DeletePersonaMenu<TCallback>::fillPersonaItems(LobbyMan* lobby)
{
    int i = 0;
    while (i < lobby->Unknown6C - 1) {
        int next = i + 1;
        SetCaption(&PersonaItems[i], (lobby->Unknown70 + next)->Str);
        PersonaItems[i].activate(1);
        (PersonaItems + i)->ID = next;
        i = next;
    }
    while (i < 4) {
        PersonaItems[i].activate(0);
        i++;
    }
}

template void DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::fillPersonaItems(LobbyMan* lobby);
#endif
