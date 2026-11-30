#include "common.h"
#include "main/gamestate.h"

INCLUDE_ASM("main/gamestate", _$_10cGameState);

INCLUDE_ASM("main/gamestate", preloadInit__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadInit() {}
#endif

INCLUDE_ASM("main/gamestate", preloadUpdate__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadUpdate() {}
#endif

INCLUDE_ASM("main/gamestate", preloadCancel__10cGameState);
#ifdef SKIP_ASM
void cGameState::preloadCancel() {}
#endif

INCLUDE_ASM("main/gamestate", func_00243CC8__Fv);
#ifdef SKIP_ASM
void func_00243CC8() {}
#endif

INCLUDE_ASM("main/gamestate", func_00243CD0__Fv);
#ifdef SKIP_ASM
void func_00243CD0() {}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__10cGameState);
#ifdef SKIP_ASM
void cGameState::loseFocus() {}
#endif

INCLUDE_ASM("main/gamestate", isPreloadComplete__10cGameState);
#ifdef SKIP_ASM
bool cGameState::isPreloadComplete()
{
    return true;
}
#endif

INCLUDE_ASM("main/gamestate", onWidgetEvent__10cGameStateP8cUIThingUi);
#ifdef SKIP_ASM
void cGameState::onWidgetEvent(cUIThing *, unsigned int) {}
#endif

INCLUDE_ASM("main/gamestate", _$_11cGFEndState);
#ifdef SKIP_ASM
cGFEndState::~cGFEndState() {}
#endif

INCLUDE_ASM("main/gamestate", __11cGFEndState);
#ifdef SKIP_ASM
cGFEndState::cGFEndState()
{
    mNextState = 8;
}
#endif

INCLUDE_ASM("main/gamestate", _$_15cGFEndWaitState);
#ifdef SKIP_ASM
cGFEndWaitState::~cGFEndWaitState() {}
#endif

INCLUDE_ASM("main/gamestate", _$_18cGFFinishlineState);
#ifdef SKIP_ASM
cGFFinishlineState::~cGFFinishlineState() {}
#endif

INCLUDE_ASM("main/gamestate", _$_21cGFTransportWaitState);
#ifdef SKIP_ASM
cGFTransportWaitState::~cGFTransportWaitState() {}
#endif

INCLUDE_ASM("main/gamestate", __21cGFTransportWaitState);
#ifdef SKIP_ASM
cGFTransportWaitState::cGFTransportWaitState()
{
    mNextState = 10;
}
#endif

INCLUDE_ASM("main/gamestate", _$_18cGFEventStartState);
#ifdef SKIP_ASM
cGFEventStartState::~cGFEventStartState() {}
#endif

INCLUDE_ASM("main/gamestate", _$_12cGFGateState);
#ifdef SKIP_ASM
cGFGateState::~cGFGateState()
{
}
#endif

INCLUDE_ASM("main/gamestate", __12cGFGateState);
#ifdef SKIP_ASM
cGFGateState::cGFGateState()
{
    mNextState = 4;
}
#endif

INCLUDE_ASM("main/gamestate", _$_14cGFRidingState);
#ifdef SKIP_ASM
cGFRidingState::~cGFRidingState() {}
#endif

INCLUDE_ASM("main/gamestate", __14cGFRidingState);
#ifdef SKIP_ASM
cGFRidingState::cGFRidingState()
{
    mNextState = 5;
}
#endif

INCLUDE_ASM("main/gamestate", _$_18cGFTrackStartState);
#ifdef SKIP_ASM
cGFTrackStartState::~cGFTrackStartState() {}
#endif

