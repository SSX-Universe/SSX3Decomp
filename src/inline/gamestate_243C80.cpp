// Out-of-line copies of the inlines in gamestate.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00243C70.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "gamestate.h"
#endif
#include "main/gamestate.h"

INCLUDE_ASM("inline/gamestate_243C80", _$_10cGameState);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("inline/gamestate_243C80", preloadInit__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadInit() {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", preloadUpdate__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadUpdate() {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", preloadCancel__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadCancel() {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", gainFocus__10cGameStatei);
#ifdef SKIP_ASM
void cGameState::gainFocus(int) {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", update__10cGameState);
#ifdef SKIP_ASM
void cGameState::update() {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", loseFocus__10cGameState);
#ifdef SKIP_ASM
void cGameState::loseFocus() {}
#endif

INCLUDE_ASM("inline/gamestate_243C80", isPreloadComplete__10cGameState);
#ifdef SKIP_ASM
bool cGameState::isPreloadComplete()
{
    return true;
}
#endif

INCLUDE_ASM("inline/gamestate_243C80", onWidgetEvent__10cGameStateP8cUIThingUi);
#ifdef SKIP_ASM
void cGameState::onWidgetEvent(cUIThing *, unsigned int) {}
#endif
