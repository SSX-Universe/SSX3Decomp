// Out-of-line copies of the inlines of the load screens' states (main/loadscreens.h, _Unknown/cGameLoadState.h,
// fe/feloadhintstate.h, fe/festateload.h, fe/feloadstateinlodge.h), with the cGameModeMan comparators and
// ~cStreamPause between them, as one run of #pragma implementation copies. July 17 has the same functions as one
// group of .gnu.linkonce.t sections, in the same order.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "cGameLoadState.h"
#pragma implementation "loadscreens.h"
#pragma implementation "feloadhintstate.h"
#pragma implementation "festateload.h"
#pragma implementation "feloadstateinlodge.h"
#pragma implementation "gamemodeman.h"
#pragma implementation "streampause.h"
#endif
#include "_Unknown/cGameLoadState.h"
#include "main/loadscreens.h"
#include "fe/feloadhintstate.h"
#include "fe/festateload.h"
#include "fe/feloadstateinlodge.h"
#include "main/gamemodeman.h"
#include "main/streampause.h"

INCLUDE_ASM("inline/loadscreens_2453F0", _$_14cGameLoadState);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__14cGameLoadState);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__14cGameLoadStateb);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_22cGameLoadStateOutLodge);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__22cGameLoadStateOutLodge);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__22cGameLoadStateOutLodgeP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__22cGameLoadStateOutLodgeb);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_21cGameLoadStateConquer);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__21cGameLoadStateConquer);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__21cGameLoadStateConquerP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__21cGameLoadStateConquerb);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_16cFELoadHintState);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__16cFELoadHintState);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__16cFELoadHintStateb);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__16cFELoadHintStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_12cFELoadState);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__12cFELoadState);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__12cFELoadStateb);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__12cFELoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_19cFELoadStateInLodge);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__19cFELoadStateInLodge);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetCreate__19cFELoadStateInLodgeP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", onGainTransition__19cFELoadStateInLodgeb);

INCLUDE_ASM("inline/loadscreens_2453F0", cmpScores__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_2453F0", cmpTimes__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_2453F0", cmpRanks__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_12cStreamPause);

INCLUDE_ASM("inline/loadscreens_2453F0", _$_28cFEStateProgressiveVerifyPS2);

INCLUDE_ASM("inline/loadscreens_2453F0", onCreateScreen__28cFEStateProgressiveVerifyPS2);

INCLUDE_ASM("inline/loadscreens_2453F0", onUpdate__28cFEStateProgressiveVerifyPS2);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetEvent__28cFEStateProgressiveVerifyPS2P8cUIThingUi);

INCLUDE_ASM("inline/loadscreens_2453F0", onWidgetMenu__28cFEStateProgressiveVerifyPS2P7cUIMenuUiUi);

INCLUDE_ASM("inline/loadscreens_2453F0", widgetCreateMultiP__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", widgetCreateQP__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_2453F0", updateWidget__14cGameLoadStatec);

INCLUDE_ASM("inline/loadscreens_2453F0", InitwidgetMultiP__12cFELoadStatec);

INCLUDE_ASM("inline/loadscreens_2453F0", widgetCreateQP__12cFELoadStateP8cUIThing);
