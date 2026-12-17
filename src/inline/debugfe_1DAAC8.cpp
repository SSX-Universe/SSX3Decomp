// Out-of-line copies of the inlines in debugfe.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow main/sectionman.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#endif
#include "fe/debugfe.h"
#include "online/lobbyman.h"

INCLUDE_ASM("inline/debugfe_1DAAC8", __t17CreatePersonaMenu1ZQ217cDebugLobbyScreen15OnCreatePersonaRCQ217cDebugLobbyScreen15OnCreatePersona);
#ifdef SKIP_ASM
template CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::CreatePersonaMenu(
    const cDebugLobbyScreen::OnCreatePersona&);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaRCQ217cDebugLobbyScreen15OnDeletePersona);
#ifdef SKIP_ASM
template DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::DeletePersonaMenu(
    const cDebugLobbyScreen::OnDeletePersona&);
#endif

// The symbol is too long for a file name, so splat writes its asm as func_001DACB8.s (INCLUDE_ASM_FILE).
INCLUDE_ASM_FILE("inline/debugfe_1DAAC8", func_001DACB8, __t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaRCQ217cDebugLobbyScreen15OnSelectPersonaRCQ217cDebugLobbyScreen15OnCreatePersonaRCQ217cDebugLobbyScreen15OnDeletePersona);
#ifdef SKIP_ASM
template PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                     cDebugLobbyScreen::OnDeletePersona>::PersonaMenu(const cDebugLobbyScreen::OnSelectPersona&,
                                                                      const cDebugLobbyScreen::OnCreatePersona&,
                                                                      const cDebugLobbyScreen::OnDeletePersona&);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomRCQ217cDebugLobbyScreen12OnSelectRoom);
#ifdef SKIP_ASM
template LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::LobbyMenu(const cDebugLobbyScreen::OnSelectRoom& callback);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatRCQ217cDebugLobbyScreen12OnSelectUserRCQ217cDebugLobbyScreen6OnChat);
#ifdef SKIP_ASM
template RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::RoomMenu(
    const cDebugLobbyScreen::OnSelectUser& select, const cDebugLobbyScreen::OnChat& chat);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessageRCQ217cDebugLobbyScreen9OnMessage);
#ifdef SKIP_ASM
template ChatMenu<cDebugLobbyScreen::OnMessage>::ChatMenu(const cDebugLobbyScreen::OnMessage& callback);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t21ChallengeResponseMenu2ZQ217cDebugLobbyScreen17OnAcceptChallengeZQ217cDebugLobbyScreen18OnDeclineChallengeRCQ217cDebugLobbyScreen17OnAcceptChallengeRCQ217cDebugLobbyScreen18OnDeclineChallenge);
#ifdef SKIP_ASM
template ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge, cDebugLobbyScreen::OnDeclineChallenge>::
    ChallengeResponseMenu(const cDebugLobbyScreen::OnAcceptChallenge& accept,
                          const cDebugLobbyScreen::OnDeclineChallenge& decline);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", __t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallengeRCQ217cDebugLobbyScreen16OnAbortChallenge);
#ifdef SKIP_ASM
template AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::AbortMenu(const cDebugLobbyScreen::OnAbortChallenge& callback);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", setpersonas__t17DeletePersonaMenu1ZQ217cDebugLobbyScreen15OnDeletePersonaP8LobbyMan);
#ifdef SKIP_ASM
// A separate inline for the caption keeps its own item address (the original did not share it with the call).
static inline void SetCaption(cCommandMenuItem* item, const char* caption)
{
    item->Caption = caption;
}

// Fills the delete menu from the lobby personas: every persona but the first (which is never offered) gets an item
// with its name as caption and its index as ID; the remaining items are switched off.
template <class TCallback>
void DeletePersonaMenu<TCallback>::setpersonas(LobbyMan* lobby)
{
    int i = 0;
    while (i < lobby->numpersonas - 1) {
        int next = i + 1;
        SetCaption(&PersonaItems[i], (lobby->personas + next)->Str);
        PersonaItems[i].activate(1);
        (PersonaItems + i)->ID = next;
        i = next;
    }
    while (i < 4) {
        PersonaItems[i].activate(0);
        i++;
    }
}

template void DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::setpersonas(LobbyMan* lobby);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", setpersonas__t11PersonaMenu3ZQ217cDebugLobbyScreen15OnSelectPersonaZQ217cDebugLobbyScreen15OnCreatePersonaZQ217cDebugLobbyScreen15OnDeletePersonaP8LobbyMan);
#ifdef SKIP_ASM
// Fills the persona items from the lobby personas: each gets its name as caption and its index as ID, the rest are
// switched off. Then refreshes the delete menu, enables the delete item from 2 personas up and the create item while
// there are fewer than 4.
template <class TSelect, class TCreate, class TDelete>
void PersonaMenu<TSelect, TCreate, TDelete>::setpersonas(LobbyMan* lobby)
{
    int i = 0;
    cCommandMenuItem* item = PersonaItems;
    cBXString* name = lobby->personas;
    for (; i < lobby->numpersonas; i++, item++, name++) {
        item->Caption = name->Str;
        item->activate(1);
        item->ID = i;
    }
    for (; i < 4; i++) {
        PersonaItems[i].activate(0);
    }
    DeleteMenu.setpersonas(lobby);
    DeleteItem.activate(lobby->numpersonas >= 2);
    CreateItem.activate(lobby->numpersonas < 4);
}

template void PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona,
                          cDebugLobbyScreen::OnDeletePersona>::setpersonas(LobbyMan* lobby);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", updaterooms__t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoomP8LobbyMan);
#ifdef SKIP_ASM
template void LobbyMenu<cDebugLobbyScreen::OnSelectRoom>::updaterooms(LobbyMan* lobby);
#endif

INCLUDE_ASM("inline/debugfe_1DAAC8", updateusers__t8RoomMenu2ZQ217cDebugLobbyScreen12OnSelectUserZQ217cDebugLobbyScreen6OnChatP8LobbyMan);
#ifdef SKIP_ASM
template void RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::updateusers(LobbyMan* lobby);
#endif

INCLUDE_RODATA("inline/debugfe_1DAAC8", D_00467DE8);

INCLUDE_RODATA("inline/debugfe_1DAAC8", D_00467E00);

