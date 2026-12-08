#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "gamestate.h"
#endif
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/cGameState", _$_10cGameState);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("_Unknown/cGameState", preloadInit__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadInit() {}
#endif

INCLUDE_ASM("_Unknown/cGameState", preloadUpdate__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadUpdate() {}
#endif

INCLUDE_ASM("_Unknown/cGameState", preloadCancel__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadCancel() {}
#endif

INCLUDE_ASM("_Unknown/cGameState", gainFocus__10cGameStatei);
#ifdef SKIP_ASM
void cGameState::gainFocus(int) {}
#endif

INCLUDE_ASM("_Unknown/cGameState", update__10cGameState);
#ifdef SKIP_ASM
void cGameState::update() {}
#endif

INCLUDE_ASM("_Unknown/cGameState", loseFocus__10cGameState);
#ifdef SKIP_ASM
void cGameState::loseFocus() {}
#endif

INCLUDE_ASM("_Unknown/cGameState", isPreloadComplete__10cGameState);
#ifdef SKIP_ASM
bool cGameState::isPreloadComplete()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cGameState", onWidgetEvent__10cGameStateP8cUIThingUi);
#ifdef SKIP_ASM
void cGameState::onWidgetEvent(cUIThing *, unsigned int) {}
#endif
